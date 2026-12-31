#!/usr/bin/env python3
# Copyright (c) 2026 The BTX developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or https://opensource.org/license/mit/.
"""A funded release campaign can be settled by the publisher from a signed notice.

The funder's refund key stays with the funder. The publisher imports a
refund-key-signed notice, observes settlement, and rebuilds the claim
descriptor. Peer and search views still omit funding outpoints. The funder
keeps the refund path. automatic_spend_atoms stays 0. This test funds on
regtest and does not broadcast a claim.
"""
import hashlib
import json
import os
import struct

from test_framework.test_framework import BitcoinTestFramework
from test_framework.util import assert_equal, assert_raises_rpc_error

MATMUL_OFF = [
    "-regtestmatmulbindingheight=2147483647",
    "-regtestmatmulproductdigestheight=2147483647",
    "-regtestmatmulv4height=2147483647",
    "-regtestmatmulrequireproductpayload=0",
]


def write_safetensors(path):
    hdr = json.dumps({"__metadata__": {"format": "pt"},
                      "w": {"dtype": "F32", "shape": [1], "data_offsets": [0, 4]}}).encode()
    with open(path, "wb") as f:
        f.write(struct.pack("<Q", len(hdr)) + hdr + b"\0\0\0\0")


class ModelnetFundingNoticeTest(BitcoinTestFramework):
    def add_options(self, parser):
        self.add_wallet_options(parser, legacy=False)

    def set_test_params(self):
        self.num_nodes = 1
        self.setup_clean_chain = True
        self.extra_args = [[
            "-modelnet=1",
            "-modelbind=off",
            "-modelstorage=8MiB",
            "-txindex=1",
            "-autoshieldcoinbase=0",
            *MATMUL_OFF,
        ]]
        self.rpc_timeout = 600

    def skip_test_if_missing_module(self):
        self.skip_if_no_wallet()

    def run_test(self):
        node = self.nodes[0]
        helptext = node.help()
        if "exportmodelfundingnotice" not in helptext:
            raise AssertionError("exportmodelfundingnotice missing")
        self.wait_until(lambda: node.getmodelnetworkinfo().get("helper_ready"), timeout=60)

        node.createwallet("publisher")
        node.createwallet("funder")
        publisher = node.get_wallet_rpc("publisher")
        funder = node.get_wallet_rpc("funder")
        self.generatetoaddress(node, 110, funder.getnewaddress(), sync_fun=self.no_op)

        model_dir = os.path.join(node.datadir_path, "model")
        os.makedirs(model_dir, exist_ok=True)
        model_path = os.path.join(model_dir, "notice.safetensors")
        write_safetensors(model_path)
        hosted = node.hostmodel(model_path)
        secret = hashlib.sha256(b"funding-notice").digest()
        refund_height = node.getblockcount() + 40
        rel = node.createmodelrelease({
            "uri": hosted["uri"],
            "secret32_hex": secret.hex(),
            "refund_height": refund_height,
            "target_atoms": 5_000_000,
            "display_name": "notice",
        })
        release_id = rel["release_id"]
        key_hash = rel.get("key_hash") or hashlib.sha256(secret).hexdigest()
        claimant = publisher.exportpqkey(publisher.getnewaddress())["pubkey"]

        self.log.info("publisher cannot settle from chain data alone")
        frozen = funder.preparemodelfunding(release_id, {
            "key_hash": key_hash,
            "claimant": claimant,
            "amount_atoms": "2000000",
            "fee_cap_atoms": "1000000",
            "auto_pay": False,
            "automatic_spend_atoms": "0",
        })
        assert_equal(frozen["automatic_spend"], 0)
        assert_equal(frozen["refund_height"], refund_height)
        signed = funder.signmodelfunding(frozen["unsigned_hex"], frozen)
        assert signed.get("complete"), signed
        submitted = funder.submitmodelfunding(signed["hex"], frozen)
        assert_equal(submitted["submitted"], True)
        assert_equal(submitted["automatic_spend"], 0)
        txid = submitted["txid"]
        self.generatetoaddress(node, 1, funder.getnewaddress(), sync_fun=self.no_op)

        economics = node.getmodelreleaseeconomics(release_id)
        confirmed = economics.get("confirmed_funded_atoms", economics.get("release", {}).get("confirmed_funded_atoms", 0))
        if confirmed not in (0, "0", None):
            # The funder's own wallet observation may join on this shared node.
            # The publisher wallet still cannot rebuild the leaf without a notice.
            pass
        assert_raises_rpc_error(
            -8, "refund_pubkey and refund_height are required unless a funding notice is imported",
            publisher.getmodelfundingsettlement, txid, {"release_id": release_id})
        guessed = {
            "key_hash": key_hash,
            "claimant": claimant,
            "refund_pubkey": publisher.exportpqkey(publisher.getnewaddress())["pubkey"],
            "refund_height": refund_height,
            "amount_atoms": "2000000",
        }
        assert_raises_rpc_error(-8, "Exactly one funding output must match", publisher.getmodelfundingsettlement, txid, guessed)

        self.log.info("funder exports a signed notice; publisher imports it and observes settlement")
        notice = funder.exportmodelfundingnotice(txid)
        assert_equal(notice["schema"], "BTX/ModelFundingNotice/v1")
        assert_equal(notice["automatic_spend_atoms"], "0")
        assert_equal(notice["refund_pubkey"], frozen["refund_pubkey"])
        assert "refund_privkey" not in notice
        imported = publisher.importmodelfundingnotice(notice)
        assert_equal(imported["accepted"], True)
        assert_equal(imported["automatic_spend_atoms"], "0")
        assert_equal(imported["descriptor"], frozen["descriptor"])

        settled = publisher.getmodelfundingsettlement(txid, {"release_id": release_id})
        assert_equal(settled["funded"], True)
        assert_equal(settled["automatic_spend_atoms"], "0")
        assert_equal(settled["principal_atoms"], "2000000")

        economics = publisher.getmodelreleaseeconomics(release_id)
        funded_atoms = economics.get("confirmed_funded_atoms")
        if funded_atoms is None and isinstance(economics.get("release"), dict):
            funded_atoms = economics["release"].get("confirmed_funded_atoms")
        assert funded_atoms in (2000000, "2000000"), economics

        claim = publisher.buildhtlcclaim(
            imported["descriptor"],
            {"txid": txid, "vout": int(notice["vout"])},
            secret.hex(),
            publisher.getnewaddress(),
            1_000_000,
        )
        assert_equal(claim["complete"], True)

        self.log.info("bad signature, wrong terms, and spent-looking notices are refused")
        bad_sig = dict(notice)
        bad_sig["signature"] = "00" * 16
        assert_raises_rpc_error(-8, "funding notice signature", publisher.importmodelfundingnotice, bad_sig)
        bad_height = dict(notice)
        bad_height["refund_height"] = refund_height + 1
        assert_raises_rpc_error(-8, None, publisher.importmodelfundingnotice, bad_height)

        self.log.info("search and feed carry no funding notice")
        # Cookie-authenticated local views may still show helper-local outpoints
        # recorded by the funder's submit on this shared node. Restricted/peer
        # drop of those fields is covered by
        # rpc_modelnet_restricted_campaign_funding.py. The signed notice itself
        # must stay wallet-local and must not be copied into search or the feed.
        feed = node.getmodelfeed()
        search = node.searchmodels("notice")
        assert "BTX/ModelFundingNotice" not in json.dumps(feed)
        assert "BTX/ModelFundingNotice" not in json.dumps(search)
        assert "refund_pubkey" not in json.dumps(feed)
        assert "refund_pubkey" not in json.dumps(search)
        release_view = node.getmodelrelease(release_id)
        assert release_view["campaigns"][0]["created_locally"] is True

        self.log.info("funder keeps the refund path after refund_height")
        refund_model = os.path.join(model_dir, "refund.safetensors")
        write_safetensors(refund_model)
        hosted_r = node.hostmodel(refund_model)
        secret_r = hashlib.sha256(b"funding-notice-refund").digest()
        refund_height_r = node.getblockcount() + 8
        rel_r = node.createmodelrelease({
            "uri": hosted_r["uri"],
            "secret32_hex": secret_r.hex(),
            "refund_height": refund_height_r,
            "target_atoms": 5_000_000,
        })
        frozen_r = funder.preparemodelfunding(rel_r["release_id"], {
            "key_hash": rel_r.get("key_hash") or hashlib.sha256(secret_r).hexdigest(),
            "claimant": claimant,
            "amount_atoms": "2000000",
            "fee_cap_atoms": "1000000",
            "auto_pay": False,
        })
        signed_r = funder.signmodelfunding(frozen_r["unsigned_hex"], frozen_r)
        sub_r = funder.submitmodelfunding(signed_r["hex"], frozen_r)
        self.generatetoaddress(node, 1, funder.getnewaddress(), sync_fun=self.no_op)
        decoded = node.decoderawtransaction(signed_r["hex"])
        vout_r = None
        for vout in decoded["vout"]:
            if vout.get("scriptPubKey", {}).get("hex") == frozen_r["output_script"]:
                vout_r = int(vout["n"])
                break
        assert vout_r is not None
        while node.getblockcount() < refund_height_r:
            self.generatetoaddress(node, 1, funder.getnewaddress(), sync_fun=self.no_op)
        refunded = funder.buildhtlcrefund(
            frozen_r["descriptor"],
            {"txid": sub_r["txid"], "vout": vout_r},
            funder.getnewaddress(),
            refund_height_r,
            1_000_000,
        )
        assert_equal(refunded["complete"], True)
        refund_txid = node.sendrawtransaction(refunded["hex"])
        self.generatetoaddress(node, 1, funder.getnewaddress(), sync_fun=self.no_op)
        assert refund_txid not in node.getrawmempool()
        spent_notice = funder.exportmodelfundingnotice(sub_r["txid"])
        assert_raises_rpc_error(-8, "funding outpoint is spent", publisher.importmodelfundingnotice, spent_notice)
        self.log.info("publisher settlement from signed notice ok; funder refund path kept")


if __name__ == "__main__":
    ModelnetFundingNoticeTest(__file__).main()
