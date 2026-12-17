import hashlib
import json
import os
from pathlib import Path
import socket
import subprocess
import sys
import tempfile
import time

root = Path(__file__).resolve().parent
saved = Path(sys.argv[2]).resolve()
expected_helper = "7673fa5cd12a231ab93a8ecad03933206f771cfa12e072aa40ec8280a39e332c"
side = sys.argv[1]
cli = root / side / "contrib/modelnet/btx-model"
assert hashlib.sha256(saved.read_bytes()).hexdigest() == expected_helper

with tempfile.TemporaryDirectory(prefix="btxpreview-", dir="/tmp") as tmp:
    scratch = Path(tmp)
    caller = scratch / "caller"
    helper = scratch / "helper"
    home = scratch / "home"
    for directory in (caller, helper, home):
        (directory / "cards").mkdir(parents=True)
    rpc_socket = scratch / "sock"
    daemon = saved
    real_helper = saved.parent.parent / "libexec/btx-modeld.real"
    assert hashlib.sha256(real_helper.read_bytes()).hexdigest() == "57b8e84caf607dd50a475809cb8e26d8279519f5d0d1251f6d11bbe350cc615a"
    env = {"HOME": str(home), "PATH": "/usr/bin:/bin:/usr/sbin:/sbin", "LC_ALL": "C"}

    def rpc(method, params):
        payload = {"jsonrpc": "1.0", "id": 1, "method": method, "params": params}
        with socket.socket(socket.AF_UNIX, socket.SOCK_STREAM) as client:
            client.settimeout(3)
            client.connect(str(rpc_socket))
            client.sendall((json.dumps(payload) + "\n").encode())
            client.shutdown(socket.SHUT_WR)
            with client.makefile("r") as stream:
                reply = json.loads(stream.readline())
        assert reply.get("error") is None, reply
        return reply["result"]

    def preview(value, *, stdin=""):
        proc = subprocess.run(
            [sys.executable, str(cli), "--json", "--socket", str(rpc_socket), "open", value],
            cwd=caller, env=env, capture_output=True, text=True, input=stdin, timeout=8,
        )
        assert proc.returncode == 0, (proc.returncode, proc.stdout, proc.stderr)
        return json.loads(proc.stdout)

    args = [
        str(daemon), f"-modeldir={scratch}/store", f"-modelrpcsocket={rpc_socket}",
        "-modelhost=0", "-modelseed=off", "-modelfollowpeers=0", "-modellandiscovery=0",
        "-modelnatpmp=0", "-pwcchain=regtest", "-modelstorage=16MiB",
    ]
    with (root / f"{side}-helper.log").open("wb") as helper_log:
        with subprocess.Popen(args, cwd=helper, env=env, stdout=helper_log, stderr=subprocess.STDOUT) as process:
            try:
                for _ in range(50):
                    if rpc_socket.exists() or process.poll() is not None:
                        break
                    time.sleep(0.1)
                assert rpc_socket.exists(), process.poll()
                caller_digest, helper_digest = "11" * 48, "22" * 48
                caller_uri = rpc("encoderesource", ["MODEL", caller_digest])
                helper_uri = rpc("encoderesource", ["MODEL", helper_digest])
                card = Path("cards/fixture.btx")
                (caller / card).write_text(json.dumps({"uri": caller_uri}), encoding="utf-8")
                (helper / card).write_text(json.dumps({"uri": helper_uri}), encoding="utf-8")
                checks = [
                    ("matching relative card", f"./{card}", ""),
                    ("absolute card", str(caller / card), ""),
                    ("direct URI", caller_uri, ""),
                    ("pasted copy text", f"copy_text: {caller_uri}", ""),
                    ("stdin", "-", f"copy_text: {caller_uri}\n"),
                ]
                (caller / "cards/unique.btx").write_text(json.dumps({"uri": caller_uri}), encoding="utf-8")
                checks.append(("relative card absent from helper cwd", "cards/unique.btx", ""))
                passed = 0
                print(f"helper sha256={expected_helper}; frontend={side}")
                for label, operand, stdin in checks:
                    result = preview(operand, stdin=stdin)
                    assert result["preview_only"] and not result["network"]
                    assert result["automatic_spend_atoms"] == 0
                    assert f"getmodel {caller_uri} FREE_ONLY" in result["next_actions"], result
                    assert result["uri"] in (caller_uri, helper_uri), result
                    consistent = (result["uri"], result["digest"], result["share"]["uri"]) == (
                        caller_uri, caller_digest, caller_uri,
                    )
                    passed += consistent
                    identity = "caller" if consistent else "helper"
                    print(f"{label}: {'PASS' if consistent else 'FAIL'} preview={identity} "
                          f"uri={result['uri']} digest={result['digest']} next_action={caller_uri}",
                          flush=True)
                print(f"{passed}/{len(checks)} correct preview identities", flush=True)
                sys.exit(0 if passed == len(checks) else 1)
            finally:
                if process.poll() is None:
                    process.terminate()
                    try:
                        process.wait(timeout=5)
                    except subprocess.TimeoutExpired:
                        process.kill()
                        process.wait(timeout=5)
