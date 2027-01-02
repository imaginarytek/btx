// Copyright (c) 2026 The BTX developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <crypto/sha256.h>
#include <matmul/matmul_v4_rc.h>
#include <matmul/matmul_v4_rc_transcript.h>
#include <primitives/block.h>
#include <span.h>
#include <test/util/setup_common.h>
#include <uint256.h>

#include <boost/test/unit_test.hpp>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace rc = matmul::v4::rc;

BOOST_FIXTURE_TEST_SUITE(matmul_v4_rc_transcript_tests, BasicTestingSetup)

namespace {

CBlockHeader MakeRCHeader(uint64_t nonce)
{
    CBlockHeader header;
    header.nVersion = 0x20000004;
    header.nTime = 1'770'000'000;
    header.nBits = 0x207fffff;
    header.nNonce64 = nonce;
    header.nNonce = static_cast<uint32_t>(nonce);
    for (int i = 0; i < 32; ++i) {
        header.hashPrevBlock.data()[i] = static_cast<unsigned char>(0x51);
        header.hashMerkleRoot.data()[i] = static_cast<unsigned char>(0xa3);
        header.seed_a.data()[i] = static_cast<unsigned char>(0x11);
        header.seed_b.data()[i] = static_cast<unsigned char>(0x22);
    }
    return header;
}

/** Drive both sinks with the same toy flat-stream bytes (V1). */
template <typename Sink>
uint256 FeedFlatV1(Sink& sink, const std::vector<int8_t>& bytes)
{
    sink.BeginRound(0);
    sink.BeginPhase(1);
    sink.SubmitExtractedTensor(rc::RCSegType::ZExtracted, /*layer=*/0,
                               Span<const int8_t>{bytes.data(), bytes.size()});
    sink.EndPhase();
    return sink.EndRound();
}

} // namespace

BOOST_AUTO_TEST_CASE(rc_transcript_version_defaults_v1)
{
    BOOST_CHECK_EQUAL(rc::kRCTranscriptVersion, static_cast<uint32_t>(rc::kRCTranscriptVersionV1));
    BOOST_CHECK(rc::kRCTranscriptVersionV1 != rc::kRCTranscriptVersionV2);
    // Silent golden replacement is forbidden: any consensus-digest change must
    // bump kRCTranscriptVersion / ENC_RC_V* and retain prior goldens in
    // contrib/matmul-v4/rc-golden-gate.py (WS-F / Stage H invariant).
    BOOST_CHECK_EQUAL(rc::kRCTranscriptVersion, 1u);
}

BOOST_AUTO_TEST_CASE(rc_streaming_vs_resident_identical_root_toy)
{
    constexpr uint32_t t_leaf = 64;
    std::vector<int8_t> toy(t_leaf * 3 + 17, 0);
    for (size_t i = 0; i < toy.size(); ++i) {
        toy[i] = static_cast<int8_t>(i * 3 + 1);
    }

    rc::RCStreamingSink streamed(t_leaf, rc::kRCTranscriptVersionV1);
    rc::RCResidentSink resident(t_leaf, rc::kRCTranscriptVersionV1, /*retain_pages=*/true);

    const uint256 r_stream = FeedFlatV1(streamed, toy);
    const uint256 r_resident = FeedFlatV1(resident, toy);
    BOOST_CHECK(r_stream == r_resident);
    BOOST_CHECK(!r_stream.IsNull());

    // Resident retained pow2-padded leaf count for openings.
    BOOST_CHECK(!resident.Leaves().empty());
    BOOST_CHECK((resident.Leaves().size() & (resident.Leaves().size() - 1)) == 0);
    BOOST_CHECK(rc::RCTranscriptFoldRoot(resident.Leaves()) == r_resident);
}

BOOST_AUTO_TEST_CASE(rc_incremental_vs_materialized_root_equivalence)
{
    constexpr uint32_t t_leaf = 64;
    auto check = [&](const std::vector<int8_t>& bytes) {
        const uint256 materialized = rc::BuildTileTreeRoot(bytes, t_leaf);
        const uint256 via_helper =
            rc::RCTranscriptMaterializedFlatRoot(Span<const int8_t>{bytes}, t_leaf);
        BOOST_CHECK(materialized == via_helper);

        rc::RCStreamingSink sink(t_leaf, rc::kRCTranscriptVersionV1);
        // Uneven chunk submits to exercise the partial window.
        sink.BeginRound(0);
        sink.BeginPhase(1);
        size_t off = 0;
        const size_t chunks[] = {1, 7, 13, 32, 64, 100, 3};
        size_t ci = 0;
        while (off < bytes.size()) {
            const size_t n = std::min(chunks[ci % 7], bytes.size() - off);
            sink.SubmitSegment(rc::RCSegType::ZPartial, 0, static_cast<uint32_t>(ci),
                               Span<const unsigned char>{
                                   reinterpret_cast<const unsigned char*>(bytes.data() + off), n});
            off += n;
            ++ci;
        }
        sink.EndPhase();
        const uint256 incremental = sink.EndRound();
        BOOST_CHECK(incremental == materialized);

        // Frontier leaf count stays O(log) in soft WS vs full materialization.
        BOOST_CHECK_LT(sink.SoftWorkingSetBytes(),
                       std::max<size_t>(bytes.size() + 1024, 4096));
    };

    check({});
    check(std::vector<int8_t>(t_leaf, 0x11));
    check(std::vector<int8_t>(t_leaf * 3, 0x22));
    check(std::vector<int8_t>(t_leaf * 2 + 17, 0x33));
    check(std::vector<int8_t>(t_leaf * 8 + 5, 0x44));
}

BOOST_AUTO_TEST_CASE(rc_frontier_matches_fold_on_explicit_leaves)
{
    const uint256 pad = rc::RCTranscriptPadLeafHash();
    std::vector<uint256> leaves;
    for (uint32_t i = 0; i < 5; ++i) {
        unsigned char buf[32]{};
        buf[0] = static_cast<unsigned char>(i + 1);
        leaves.emplace_back(Span<const unsigned char>{buf, 32});
    }
    // Pad to 8 like RoundMerkleStream.
    while (leaves.size() < 8) leaves.push_back(pad);
    const uint256 folded = rc::RCTranscriptFoldRoot(leaves);

    rc::RCMerkleFrontier fr;
    for (uint32_t i = 0; i < 5; ++i) {
        unsigned char buf[32]{};
        buf[0] = static_cast<unsigned char>(i + 1);
        fr.AppendLeaf(uint256{Span<const unsigned char>{buf, 32}});
    }
    BOOST_CHECK(fr.FinalizeRoot(pad) == folded);
    BOOST_CHECK_LE(fr.FrontierSlots(), 4u); // log2(8)=3 + slack
}

BOOST_AUTO_TEST_CASE(rc_v2_typed_subroots_streaming_equals_resident)
{
    constexpr uint32_t t_leaf = 64;
    rc::RCStreamingSink streamed(t_leaf, rc::kRCTranscriptVersionV2);
    rc::RCResidentSink resident(t_leaf, rc::kRCTranscriptVersionV2, /*retain_pages=*/false);

    auto drive = [&](rc::RCTranscriptSink& sink) {
        sink.BeginRound(0);
        sink.BeginPhase(1);
        std::vector<int8_t> z(96, 7);
        sink.SubmitExtractedTensor(rc::RCSegType::ZExtracted, 0, z);
        sink.EndPhase();
        for (uint32_t l = 0; l < 2; ++l) {
            sink.BeginLayer(l);
            std::vector<int8_t> x(80, static_cast<int8_t>(10 + l));
            std::vector<int8_t> g(80, static_cast<int8_t>(20 + l));
            std::vector<unsigned char> dseg(40, static_cast<unsigned char>(30 + l));
            std::vector<int8_t> d(64, static_cast<int8_t>(40 + l));
            sink.SubmitExtractedTensor(rc::RCSegType::XAct, l, x);
            sink.SubmitExtractedTensor(rc::RCSegType::GGrad, l, g);
            sink.SubmitSegment(rc::RCSegType::DPartial, l, /*seg_id=*/0, dseg);
            sink.SubmitExtractedTensor(rc::RCSegType::DExtracted, l, d);
            sink.EndLayer();
        }
        return sink.EndRound();
    };

    const uint256 a = drive(streamed);
    const uint256 b = drive(resident);
    BOOST_CHECK(a == b);
    BOOST_CHECK(!a.IsNull());
    // V2 root must differ from V1 flat over a naive concatenation.
    rc::RCStreamingSink v1(t_leaf, rc::kRCTranscriptVersionV1);
    v1.BeginRound(0);
    v1.BeginPhase(1);
    std::vector<int8_t> z(96, 7);
    v1.SubmitExtractedTensor(rc::RCSegType::ZExtracted, 0, z);
    v1.EndPhase();
    const uint256 flat = v1.EndRound();
    BOOST_CHECK(a != flat);
}

BOOST_AUTO_TEST_CASE(rc_exec_mode_maps_checkpoint_digest_invariant)
{
    const auto header = MakeRCHeader(42);
    auto params = rc::MakeToyRCEpisodeParams();
    params.L_lyr = 4; // enough layers for StoreEvery4 to differ from StoreAll
    BOOST_REQUIRE(rc::ValidateRCEpisodeParams(params));

    const auto o_res = rc::OptionsForExecMode(rc::RCExecMode::Resident);
    const auto o_ckpt = rc::OptionsForExecMode(rc::RCExecMode::Checkpointed);
    const auto o_stream = rc::OptionsForExecMode(rc::RCExecMode::Streamed);

    BOOST_CHECK(o_res.checkpoint == rc::RCEpisodeOptions::Checkpoint::StoreAll);
    BOOST_CHECK(o_ckpt.checkpoint == rc::RCEpisodeOptions::Checkpoint::StoreEvery4);
    BOOST_CHECK(o_stream.checkpoint == rc::RCEpisodeOptions::Checkpoint::StoreOnlyX0);

    const uint256 d0 = rc::RecomputeResidentCurriculumReference(header, params, 0, o_res);
    const uint256 d1 = rc::RecomputeResidentCurriculumReference(header, params, 0, o_ckpt);
    const uint256 d2 = rc::RecomputeResidentCurriculumReference(header, params, 0, o_stream);
    BOOST_CHECK(d0 == d1);
    BOOST_CHECK(d1 == d2);

    // Default toy dims still hit the frozen V1 golden (exec-mode invariant).
    const auto toy = rc::MakeToyRCEpisodeParams();
    const uint256 golden =
        rc::RecomputeResidentCurriculumReference(header, toy, 0, o_stream);
    BOOST_CHECK_EQUAL(golden.GetHex(),
                      "5b1bff3c835b1c8e7816a2cccb181eb2fc30a99d97a971d73108c52a8238acd4");
}

BOOST_AUTO_TEST_CASE(rc_v1_sink_matches_episode_collected_stream_root)
{
    // V1 StreamingSink over the collected toy episode stream must match the
    // consensus round_root (preserves the fused-FFN episode golden).
    const auto header = MakeRCHeader(42);
    const auto params = rc::MakeToyRCEpisodeParams();
    std::vector<rc::RCRoundTranscript> rounds;
    const uint256 digest =
        rc::RecomputeResidentCurriculumReference(header, params, 0, {}, &rounds);
    BOOST_REQUIRE(!rounds.empty());
    BOOST_CHECK_EQUAL(digest.GetHex(),
                      "5b1bff3c835b1c8e7816a2cccb181eb2fc30a99d97a971d73108c52a8238acd4");

    rc::RCStreamingSink sink(params.T_leaf, rc::kRCTranscriptVersionV1);
    sink.BeginRound(0);
    sink.BeginPhase(1);
    sink.SubmitExtractedTensor(
        rc::RCSegType::ZExtracted, 0,
        Span<const int8_t>{rounds[0].stream.data(), rounds[0].stream.size()});
    sink.EndPhase();
    const uint256 from_sink = sink.EndRound();
    BOOST_CHECK(from_sink == rounds[0].round_root);
    BOOST_CHECK(from_sink == rc::BuildTileTreeRoot(rounds[0].stream, params.T_leaf));
}

#if defined(__linux__)
BOOST_AUTO_TEST_CASE(rc_streamed_soft_memory_note)
{
    // Soft note: StreamingSink working-set stays far below retained page bytes
    // for a multi-leaf toy buffer (not a production-dim proof).
    constexpr uint32_t t_leaf = 64;
    constexpr size_t n_bytes = t_leaf * 256; // 16 KiB payload
    std::vector<int8_t> buf(n_bytes, 0x5a);

    rc::RCStreamingSink streamed(t_leaf, rc::kRCTranscriptVersionV1);
    rc::RCResidentSink resident(t_leaf, rc::kRCTranscriptVersionV1, /*retain_pages=*/true);
    const uint256 a = FeedFlatV1(streamed, buf);
    const uint256 b = FeedFlatV1(resident, buf);
    BOOST_CHECK(a == b);

    const size_t stream_ws = streamed.SoftWorkingSetBytes();
    size_t page_bytes = 0;
    for (const auto& p : resident.Pages()) page_bytes += p.size();
    BOOST_TEST_MESSAGE("Streamed soft_ws=" << stream_ws << " Resident page_bytes=" << page_bytes
                                           << " frontier_note=O(log leaf_count)");
    BOOST_CHECK_LT(stream_ws, page_bytes);
    // Partial window (T_leaf) + O(log n) hashes ≪ full page retention.
    BOOST_CHECK_LT(stream_ws, t_leaf + 64 * 32);
}
#endif

BOOST_AUTO_TEST_CASE(rc_merkle_stream_and_fold_matches_naive_reference)
{
    auto naive_sha256d = [](const unsigned char* data, size_t len) -> uint256 {
        uint8_t d1[CSHA256::OUTPUT_SIZE];
        CSHA256().Write(data, len).Finalize(d1);
        uint8_t d2[CSHA256::OUTPUT_SIZE];
        CSHA256().Write(d1, sizeof(d1)).Finalize(d2);
        return uint256{Span<const unsigned char>{d2, sizeof(d2)}};
    };
    auto naive_pad_leaf = [&]() -> uint256 {
        std::vector<unsigned char> pre;
        pre.push_back(rc::kRCPadLeafTag);
        pre.insert(pre.end(),
                   reinterpret_cast<const unsigned char*>(rc::kRCPadTag),
                   reinterpret_cast<const unsigned char*>(rc::kRCPadTag) +
                       sizeof(rc::kRCPadTag) - 1);
        return naive_sha256d(pre.data(), pre.size());
    };
    auto naive_leaf = [&](const unsigned char* bytes, size_t len) -> uint256 {
        std::vector<unsigned char> pre;
        pre.reserve(1 + len);
        pre.push_back(rc::kRCLeafTag);
        pre.insert(pre.end(), bytes, bytes + len);
        return naive_sha256d(pre.data(), pre.size());
    };
    auto next_pow2 = [](size_t n) -> size_t {
        size_t p = 1;
        while (p < n) p <<= 1;
        return p;
    };
    const uint256 pad_leaf = naive_pad_leaf();
    auto naive_fold = [&](std::vector<uint256> level) -> uint256 {
        const size_t target = next_pow2(level.empty() ? 1 : level.size());
        while (level.size() < target) level.push_back(pad_leaf);
        while (level.size() > 1) {
            std::vector<uint256> parent;
            parent.reserve(level.size() / 2);
            for (size_t i = 0; i < level.size(); i += 2) {
                unsigned char buf[1 + 64];
                buf[0] = rc::kRCNodeTag;
                std::memcpy(buf + 1, level[i].data(), 32);
                std::memcpy(buf + 1 + 32, level[i + 1].data(), 32);
                parent.push_back(naive_sha256d(buf, sizeof(buf)));
            }
            level.swap(parent);
        }
        return level.front();
    };

    // Declining device_root forces FinalizeRoot() through FinalizeLeaves()
    // (materializing pow2-padded leaves) and then falls back to CPU
    // FoldTileTreeRoot on the already-padded pow2 vector.
    auto declining_device_root = +[](const std::vector<uint256>& leaves, uint256&) -> bool {
        BOOST_CHECK(!leaves.empty());
        BOOST_CHECK((leaves.size() & (leaves.size() - 1)) == 0);
        return false;
    };

    constexpr uint32_t t_leaf = 64;

    // 0-byte empty stream edge case.
    {
        std::vector<unsigned char> zero_leaf(t_leaf, 0);
        const uint256 expected_empty = naive_leaf(zero_leaf.data(), zero_leaf.size());
        rc::RoundMerkleStream empty_stream(t_leaf);
        BOOST_CHECK(empty_stream.FinalizeRoot() == expected_empty);
        BOOST_CHECK(rc::BuildTileTreeRoot({}, t_leaf) == expected_empty);
        const auto empty_leaves = rc::BuildTileTreeLeaves({}, t_leaf);
        BOOST_REQUIRE_EQUAL(empty_leaves.size(), 1u);
        BOOST_CHECK(empty_leaves[0] == expected_empty);
    }

    // All-pad and trailing-pad canonical height preservation via device_leaves.
    {
        auto all_pad_leaves = +[](const unsigned char*, uint32_t, size_t count,
                                  std::vector<uint256>& out) -> bool {
            out.assign(count, rc::RCTranscriptPadLeafHash());
            return true;
        };
        auto one_real_rest_pad_leaves = +[](const unsigned char* payloads, uint32_t leaf_bytes,
                                            size_t count, std::vector<uint256>& out) -> bool {
            out.assign(count, rc::RCTranscriptPadLeafHash());
            if (count > 0) {
                uint8_t d1[CSHA256::OUTPUT_SIZE];
                CSHA256().Write(&rc::kRCLeafTag, 1).Write(payloads, leaf_bytes).Finalize(d1);
                CSHA256().Write(d1, sizeof(d1)).Finalize(out[0].data());
            }
            return true;
        };

        std::vector<int8_t> dummy4(4 * t_leaf, 0x7a);
        rc::RoundMerkleStream all_pad_stream(t_leaf, all_pad_leaves);
        all_pad_stream.Absorb(dummy4);
        BOOST_CHECK(all_pad_stream.FinalizeRoot() ==
                    naive_fold(std::vector<uint256>(4, pad_leaf)));

        std::vector<unsigned char> leaf0_bytes(t_leaf, 0x7a);
        const uint256 l0 = naive_leaf(leaf0_bytes.data(), leaf0_bytes.size());
        rc::RoundMerkleStream one_real_4_stream(t_leaf, one_real_rest_pad_leaves);
        one_real_4_stream.Absorb(dummy4);
        BOOST_CHECK(one_real_4_stream.FinalizeRoot() ==
                    naive_fold({l0, pad_leaf, pad_leaf, pad_leaf}));

        std::vector<int8_t> dummy8192(8192 * t_leaf, 0x7a);
        rc::RoundMerkleStream one_real_8192_stream(t_leaf, one_real_rest_pad_leaves);
        one_real_8192_stream.Absorb(dummy8192);
        std::vector<uint256> one_real_8192(8192, pad_leaf);
        one_real_8192[0] = l0;
        BOOST_CHECK(one_real_8192_stream.FinalizeRoot() == naive_fold(one_real_8192));
    }

    // Sweep leaf counts across edge cases, parallel Absorb (>=64), and parallel
    // FoldTileTreeRoot (active_next >= 2048 at 4097 and 8193 leaves).
    const size_t counts[] = {1, 2, 3, 5, 64, 65, 1024, 1025, 4097, 8193};
    for (size_t n : counts) {
        std::vector<int8_t> stream(n * t_leaf);
        for (size_t i = 0; i < stream.size(); ++i) {
            stream[i] = static_cast<int8_t>((i * 131u + (i >> 6) * 17u + n) & 0xffu);
        }

        std::vector<uint256> real_leaves;
        real_leaves.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            real_leaves.push_back(naive_leaf(
                reinterpret_cast<const unsigned char*>(stream.data() + i * t_leaf), t_leaf));
        }

        std::vector<uint256> padded_leaves = real_leaves;
        padded_leaves.resize(next_pow2(n), pad_leaf);
        const uint256 expected_root = naive_fold(real_leaves);

        // Single-shot BuildTileTreeRoot and RoundMerkleStream (unpadded CPU fold).
        BOOST_CHECK(rc::BuildTileTreeRoot(stream, t_leaf) == expected_root);
        {
            rc::RoundMerkleStream merkle(t_leaf);
            merkle.Absorb(stream);
            BOOST_CHECK(merkle.FinalizeRoot() == expected_root);
        }

        // Declining device_root path (already-padded pow2 CPU fold fallback).
        {
            rc::RoundMerkleStream merkle(t_leaf, nullptr, declining_device_root);
            merkle.Absorb(stream);
            BOOST_CHECK(merkle.FinalizeRoot() == expected_root);
            BOOST_CHECK(!merkle.FullyDeviceBacked());
        }

        // FinalizeLeaves and BuildTileTreeLeaves must return exact pow2-padded leaves.
        {
            rc::RoundMerkleStream merkle(t_leaf);
            merkle.Absorb(stream);
            BOOST_CHECK(merkle.FinalizeLeaves() == padded_leaves);
            BOOST_CHECK(rc::BuildTileTreeLeaves(stream, t_leaf) == padded_leaves);
        }

        // Multi-chunk RoundMerkleStream exercising odd base_offset (1 leaf) and
        // unaligned partial splits across leaf boundaries.
        {
            rc::RoundMerkleStream merkle(t_leaf);
            if (n >= 2) {
                // First absorb 1 leaf so base == 1 (odd) on subsequent Absorb.
                merkle.Absorb(stream.data(), t_leaf);
                // Absorb an unaligned prefix (17 bytes) then the rest in one shot.
                const size_t split = t_leaf + 17;
                if (split < stream.size()) {
                    merkle.Absorb(stream.data() + t_leaf, 17);
                    merkle.Absorb(stream.data() + split, stream.size() - split);
                } else {
                    merkle.Absorb(stream.data() + t_leaf, stream.size() - t_leaf);
                }
            } else {
                merkle.Absorb(stream.data(), 19);
                merkle.Absorb(stream.data() + 19, stream.size() - 19);
            }
            BOOST_CHECK(merkle.FinalizeRoot() == expected_root);
        }
    }

    // Non-multiple-of-T_leaf stream (final zero-padded partial leaf across parallel threshold).
    {
        std::vector<int8_t> unaligned(4096 * t_leaf + 19);
        for (size_t i = 0; i < unaligned.size(); ++i) {
            unaligned[i] = static_cast<int8_t>((i * 73u + 11u) & 0xffu);
        }
        std::vector<uint256> ref_leaves;
        ref_leaves.reserve(4097);
        for (size_t i = 0; i < 4096; ++i) {
            ref_leaves.push_back(naive_leaf(
                reinterpret_cast<const unsigned char*>(unaligned.data() + i * t_leaf), t_leaf));
        }
        std::vector<unsigned char> tail_leaf(t_leaf, 0);
        std::memcpy(tail_leaf.data(), unaligned.data() + 4096 * t_leaf, 19);
        ref_leaves.push_back(naive_leaf(tail_leaf.data(), t_leaf));
        const uint256 expected_root = naive_fold(ref_leaves);
        BOOST_CHECK(rc::BuildTileTreeRoot(unaligned, t_leaf) == expected_root);
    }
}

BOOST_AUTO_TEST_SUITE_END()
