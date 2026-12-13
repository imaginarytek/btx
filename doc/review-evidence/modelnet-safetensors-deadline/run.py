"""Matched native supervisor test with a disposable adapter and checkout."""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile


def gone(pid):
    try:
        os.kill(pid, 0)
    except ProcessLookupError:
        return True
    return False


def main():
    root = Path(__file__).resolve().parent
    driver = root / f"{sys.argv[1]}-runner"
    with tempfile.TemporaryDirectory(prefix="btx-native-deadline-") as scratch:
        work = Path(scratch)
        model = work / "checkout"
        model.mkdir()
        model_file = model / "model.safetensors"
        model_file.write_text("synthetic checkout\n")
        before = hashlib.sha256(model_file.read_bytes()).hexdigest()
        adapter = work / "adapter"
        adapter.write_text(f"#!{sys.executable}\n" + r'''import json, os, pathlib, sys, time
request = json.loads(sys.stdin.readline())
assert pathlib.Path(sys.argv[2]).resolve() == pathlib.Path(os.environ["BTX_FIXTURE_CHECKOUT"]).resolve()
with open(os.environ["BTX_FIXTURE_TRACE"], "w") as f:
    f.write(str(os.getpid()) + "\nstarted\n")
if request["prompt"] == "slow":
    time.sleep(3)
if request["prompt"] == "large output":
    sys.stdout.write("x" * (2 * 1024 * 1024))
    sys.stdout.flush()
with open(os.environ["BTX_FIXTURE_TRACE"], "a") as f:
    f.write("finished\n")
print(json.dumps({"ok": True, "generated": True, "text": "fixture completion"}))
''')
        adapter.chmod(0o700)
        cases = {}
        for name, prompt, setting, format_name in [
            ("fast", "quick", "1", "safetensors"),
            ("configured", "slow", "1", "safetensors"),
            ("retry", "quick", "1", "safetensors"),
            ("unset", "slow", None, "safetensors"),
            ("gguf_control", "slow", "1", "gguf"),
            ("invalid", "quick", "invalid", "safetensors"),
            ("output_limit", "large output", None, "safetensors"),
        ]:
            trace = work / (name + ".trace")
            env = dict(os.environ, BTX_FIXTURE_TRACE=str(trace), BTX_FIXTURE_CHECKOUT=str(model))
            if setting is None:
                env.pop("BTX_GENERATE_TIMEOUT_S", None)
            else:
                env["BTX_GENERATE_TIMEOUT_S"] = setting
            retry_trace = work / "same-process-retry.trace"
            arguments = [driver, adapter, model, prompt, format_name]
            if name == "configured":
                arguments.append(retry_trace)
            run = subprocess.run(arguments, env=env, capture_output=True, text=True, check=True, timeout=7)
            reply = json.loads(run.stdout)
            lines = trace.read_text().splitlines() if trace.exists() else []
            cases[name] = {"elapsed_s": reply.pop("elapsed_ms") / 1000,
                           "reply": reply,
                           "child_exited": gone(int(lines[0])) if lines else None,
                           "trace": lines[1:]}
            if name == "configured":
                retry = reply.pop("same_process_retry")
                retry_events = retry_trace.read_text().splitlines()
                assert retry["ok"] and retry_events[1:] == ["started", "finished"]
                assert gone(int(retry_events[0]))
                cases[name]["same_process_retry"] = retry
        assert before == hashlib.sha256(model_file.read_bytes()).hexdigest()
    for name in ("fast", "retry", "unset", "gguf_control"):
        assert cases[name]["reply"]["ok"] and cases[name]["trace"] == ["started", "finished"], cases
    assert cases["output_limit"]["reply"] == {"ok": False, "error": "generate adapter output limit"}
    assert all(case["child_exited"] is not False for case in cases.values()), cases
    print(json.dumps(cases, indent=2))
    timed = cases["configured"]
    assert timed["reply"] == {"ok": False, "error": "generate adapter timeout"} or sys.argv[1] == "stock"
    assert timed["trace"] == ["started"] or sys.argv[1] == "stock"
    if sys.argv[1] == "candidate":
        assert 0.8 <= timed["elapsed_s"] < 2.5
        assert cases["invalid"]["reply"] == {
            "ok": False, "error": "BTX_GENERATE_TIMEOUT_S must be a positive integer",
        }
        assert not cases["invalid"]["trace"]
    else:
        assert timed["reply"]["ok"] and timed["elapsed_s"] >= 3 and timed["trace"][-1] == "finished"
    return 0 if timed["reply"].get("error") == "generate adapter timeout" else 1


if __name__ == "__main__":
    raise SystemExit(main())
