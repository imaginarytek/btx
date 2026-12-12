"""Validate operator recovery advice against exact release source and setup docs."""
from pathlib import Path
import re
import sys

scope = Path(__file__).resolve().parent
sources = scope / "sources"
base = "7bb07f2c99bdb4e1dd5dc125343bb1c4ab9ce06a"


def read(name):
    return (sources / name).read_text(encoding="utf-8")


init = read("init.cpp")
supervisor = read("supervisor.cpp")
rpc = read("modelnet_rpc.cpp")
current_setup = read("service-init.md")
config = read("modelnet.conf.example")
cli = read("btx-model")
assert 'if (args.GetBoolArg("-modelnet", true)) {' in init
assert 'hcfg.external_socket = args.IsArgSet("-modelrpcsocket");' in init
assert '!m_cfg.external_socket && !m_cfg.helper_exe.empty()' in supervisor
assert "++m_st.restart_count;" in supervisor
assert re.search(r"ClearChildLocked\(\);\s*m_st.state = HelperState::FAILED_RETRYING;", supervisor)
assert "spawned = SpawnLocked(err);" in supervisor
assert re.search(r"if \(m_cfg.external_socket\) \{[\s\S]+?m_st.managed_by_btxd = false;[\s\S]+?continue;", supervisor)
assert 'if (helper_ok) {\n                if (name == "getmodelnetworkinfo")' in rpc
assert 'result.pushKV("helper_ready", true);' in rpc
assert 'r.pushKV("helper_ready", false);' in rpc
assert "`btxd` starts and supervises `btx-modeld`" in current_setup
assert 'modelrpcsocket=<path>' in config and 'does not spawn or kill the helper' in config
assert "usage: btx-model [--socket PATH]" in cli
assert '"doctor": cmd_doctor' in cli and "refusing production helper socket" in cli
print("Pinned source and setup:", base)
print("Confirmed node-owned exit/retry, explicit socket without respawn, and actual RPC readiness readback.")

text = Path(sys.argv[1]).read_text(encoding="utf-8")
stock = (scope / "stock" / "recovery.md").read_text(encoding="utf-8")
title = "## 1. Helper process gone, monetary node still up"
second = "## 2. Campaign object without a spend"
intro, body = text.split(title, 1)
recovery, remainder = body.split(second, 1)
stock_intro, stock_remainder = stock.split(title, 1)
assert intro == stock_intro and remainder == stock_remainder.split(second, 1)[1]
assert "`btxd.real`" in recovery
flat = " ".join(recovery.split())
anchor = "native-model-network-helper-separate-process"
anchor_exists = any(
    re.sub(r"[^a-z0-9 \-]", "", line.lower()).replace(" ", "-") == anchor
    for line in current_setup.splitlines()
)
checks = {
    "managed recovery waits for the existing supervisor":
        "let that node restart its helper" in flat and "Restart **only**" not in recovery,
    "external recovery keeps its existing ownership":
        "explicit `modelrpcsocket`" in flat and "restart the existing helper service or process" in flat,
    "existing store and socket are reused":
        "same `-modeldir` and `-modelrpcsocket`" in flat and "modeldir/store/" in flat,
    "bridge readiness uses a live answer and setup link resolves":
        "`btx-cli getmodelnetworkinfo`" in flat and "`helper_ready` is `true`" in flat
        and "standalone scratch helper" in flat and "`btx-model --socket <path> doctor`" in flat
        and "](../init.md#" + anchor + ")" in recovery and anchor_exists,
}
for item, result in checks.items():
    print(("PASS" if result else "FAIL"), item)
print("PASS other recovery sections are byte-identical")
sys.exit(0 if all(checks.values()) else 1)
