#!/usr/bin/env bash
# NAT ModelNet host: host, search, and acquire through a reverse relay circuit.
# Loopback stand-in for a NAT host. The fetcher never dials the host.
# Missing relay fails closed with RELAY_REQUIRED.
# Loopback only. No live network.
export LC_ALL=C
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
BIN="${MODELD:-$ROOT/build-relwithdebinfo/bin/btx-modeld}"
SCRATCH="$ROOT/e2e-scratch/nat-relay"
PIDS=()
die() { printf 'e2e-nat-relay-host: %s\n' "$*" >&2; exit 1; }
dump_logs() {
  local f
  for f in "$SCRATCH"/h/modeld.log "$SCRATCH"/r/modeld.log "$SCRATCH"/f/modeld.log "$SCRATCH"/n/modeld.log; do
    if [[ -f "$f" ]]; then
      printf '\n----- %s -----\n' "$f" >&2
      tail -n 80 "$f" >&2 || true
    fi
  done
}
cleanup() {
  local rc=$?
  if [[ $rc -ne 0 ]]; then dump_logs; fi
  for p in "${PIDS[@]:-}"; do kill -TERM "$p" 2>/dev/null || true; done
  sleep 0.3
  for p in "${PIDS[@]:-}"; do kill -KILL "$p" 2>/dev/null || true; done
  wait 2>/dev/null || true
  rm -rf "$SCRATCH"
  exit "$rc"
}
trap cleanup EXIT
[[ -x "$BIN" ]] || die "missing $BIN"
rm -rf "$SCRATCH"
mkdir -p "$SCRATCH/src" "$SCRATCH/h" "$SCRATCH/r" "$SCRATCH/f" "$SCRATCH/n"

python3 - "$SCRATCH/src/weights.safetensors" <<'PY'
import json, struct, sys
from pathlib import Path
p = Path(sys.argv[1])
n = 16 * 1024
header = {"w": {"dtype": "F32", "shape": [n], "data_offsets": [0, n * 4]}}
hb = json.dumps(header, separators=(",", ":")).encode()
p.write_bytes(struct.pack("<Q", len(hb)) + hb + bytes(n * 4))
PY

pick() { python3 -c 'import socket; s=socket.socket(); s.bind(("127.0.0.1",0)); print(s.getsockname()[1]); s.close()'; }
HPORT="$(pick)"
RPORT="$(pick)"
NPORT="$(pick)"

# Fail closed: NAT host with no relay peer.
"$BIN" -modeldir="$SCRATCH/n" -modelstorage=16MiB -modelbind="127.0.0.1:${NPORT}" -modelhost \
  -modelnatpmp=0 -pwcchain=regtest -modelrpcsocket="$SCRATCH/n/modeld.sock" \
  >"$SCRATCH/n/modeld.log" 2>&1 &
PIDS+=($!)
NPID=$!

# Relay, NAT host, fetcher. Fetcher only knows the relay.
"$BIN" -modeldir="$SCRATCH/r" -modelstorage=16MiB -modelbind="127.0.0.1:${RPORT}" -modelrelay \
  -modelnatpmp=0 -pwcchain=regtest -modelrpcsocket="$SCRATCH/r/modeld.sock" \
  >"$SCRATCH/r/modeld.log" 2>&1 &
PIDS+=($!)
RPID=$!

"$BIN" -modeldir="$SCRATCH/h" -modelstorage=16MiB -modelbind="127.0.0.1:${HPORT}" -modelhost \
  -modelpeer="127.0.0.1:${RPORT}" -modelnatpmp=0 -pwcchain=regtest \
  -modelrpcsocket="$SCRATCH/h/modeld.sock" >"$SCRATCH/h/modeld.log" 2>&1 &
PIDS+=($!)
HPID=$!

"$BIN" -modeldir="$SCRATCH/f" -modelstorage=16MiB -modelpeer="127.0.0.1:${RPORT}" \
  -modelnatpmp=0 -pwcchain=regtest -modelrpcsocket="$SCRATCH/f/modeld.sock" \
  >"$SCRATCH/f/modeld.log" 2>&1 &
PIDS+=($!)
FPID=$!

python3 - "$SCRATCH" "$NPID" "$RPID" "$HPID" "$FPID" "$ROOT/contrib/modelnet" <<'PY'
from __future__ import annotations

import hashlib
import json
import socket
import sys
import time
from pathlib import Path

scratch = Path(sys.argv[1])
npid, rpid, hpid, fpid = map(int, sys.argv[2:6])
sys.path.insert(0, sys.argv[6])
from failfast import poll_job, wait_unix


def rpc(sock: Path, method: str, params, timeout: float = 30):
    payload = {"jsonrpc": "1.0", "id": 1, "method": method, "params": params}
    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    s.settimeout(timeout)
    s.connect(str(sock))
    s.sendall(json.dumps(payload, separators=(",", ":")).encode() + b"\n")
    s.shutdown(socket.SHUT_WR)
    data = b""
    while True:
        chunk = s.recv(65536)
        if not chunk:
            break
        data += chunk
        if b"\n" in data:
            break
    s.close()
    if not data:
        raise RuntimeError(f"{method}: empty reply from {sock}")
    reply = json.loads(data.decode())
    if reply.get("error"):
        raise RuntimeError(f"{method}: {reply['error']}")
    return reply["result"]


def wait_ready(sock: Path, pid: int, timeout: float = 25):
    def connect():
        info = rpc(sock, "getmodelnetworkinfo", [])
        if info.get("helper_ready") and info.get("enabled"):
            return info
        return None

    return wait_unix(connect, timeout=timeout, pid=pid, log=sock.parent / "modeld.log")


print("  1. wait helpers", flush=True)
info_n = wait_ready(scratch / "n" / "modeld.sock", npid)
info_r = wait_ready(scratch / "r" / "modeld.sock", rpid)
info_h = wait_ready(scratch / "h" / "modeld.sock", hpid)
info_f = wait_ready(scratch / "f" / "modeld.sock", fpid)
for name, info in (("none", info_n), ("relay", info_r), ("host", info_h), ("fetch", info_f)):
    if not info.get("pq1_ready"):
        raise SystemExit(f"{name} pq1 not ready: {info}")

print("  2. NAT host without relay fails closed", flush=True)
hosted_n = rpc(scratch / "n" / "modeld.sock", "hostmodel", [str(scratch / "src"), {"pin": True}])
deadline = time.time() + 8
info_n = rpc(scratch / "n" / "modeld.sock", "getmodelnetworkinfo", [])
while time.time() < deadline and "RELAY_REQUIRED" not in str(info_n.get("relay_error") or ""):
    time.sleep(0.3)
    info_n = rpc(scratch / "n" / "modeld.sock", "getmodelnetworkinfo", [])
err = str(info_n.get("relay_error") or hosted_n.get("relay_error") or "")
if "RELAY_REQUIRED" not in err:
    raise SystemExit(f"missing relay did not fail closed: host={hosted_n} info={info_n}")
if info_n.get("relay_required") is not True and hosted_n.get("relay_required") is not True:
    raise SystemExit(f"relay_required not set: host={hosted_n} info={info_n}")

print("  3. NAT host reserves reverse relay", flush=True)
deadline = time.time() + 20
info_h = rpc(scratch / "h" / "modeld.sock", "getmodelnetworkinfo", [])
while time.time() < deadline and not info_h.get("relay_healthy"):
    time.sleep(0.3)
    info_h = rpc(scratch / "h" / "modeld.sock", "getmodelnetworkinfo", [])
if not info_h.get("relay_healthy"):
    raise SystemExit(f"NAT host never reserved relay: {info_h}")

print("  4. hostmodel on NAT host", flush=True)
hosted = rpc(scratch / "h" / "modeld.sock", "hostmodel", [str(scratch / "src"), {"pin": True}])
uri = hosted.get("uri")
if not uri:
    raise SystemExit(f"hostmodel missing uri: {hosted}")
if hosted.get("seeded") is not True:
    raise SystemExit(f"hostmodel must demand-seed: {hosted}")
print("     uri", uri, flush=True)

print("  5. wait for relay search announce", flush=True)
deadline = time.time() + 20
found = None
while time.time() < deadline:
    hits = rpc(scratch / "f" / "modeld.sock", "searchmodels", [{"scope": "NETWORK", "text": ""}])
    models = hits.get("models") or hits.get("hits") or hits.get("results") or []
    blob = json.dumps(hits)
    if uri in blob or (hosted.get("model_id") and hosted["model_id"] in blob):
        found = hits
        break
    time.sleep(0.4)
if not found:
    raise SystemExit(f"fetcher NETWORK search missed NAT host: {hits}")

print("  6. lookupmodelproviders via relay", flush=True)
model_id = hosted.get("model_id")
if not model_id:
    man = rpc(scratch / "h" / "modeld.sock", "getmodelmanifest", [uri])
    model_id = man.get("model_id")
deadline = time.time() + 15
look = {}
while time.time() < deadline:
    look = rpc(scratch / "f" / "modeld.sock", "lookupmodelproviders", [model_id])
    recs = look.get("records") or []
    if any(r.get("reachability_kind") == "relay" and r.get("reservation_id") for r in recs):
        break
    time.sleep(0.4)
else:
    raise SystemExit(f"provider lookup missed relay record: {look}")

print("  7. fetcher getmodel FREE_ONLY through relay circuit", flush=True)
got = rpc(scratch / "f" / "modeld.sock", "getmodel", [uri, "FREE_ONLY"], timeout=60)
print("     getmodel", json.dumps(got), flush=True)
status = got.get("status")
job_id = got.get("job_id")
if status == "running" or got.get("async"):
    if not job_id:
        raise SystemExit(f"async getmodel missing job_id: {got}")
    job = poll_job(lambda: rpc(scratch / "f" / "modeld.sock", "getmodeljob", [job_id]), timeout=90)
    print("     job", json.dumps(job), flush=True)
    result = job.get("result") or {}
    if result.get("status") not in ("retrieved", "local"):
        raise SystemExit(f"job result not retrieved: {job}")
elif status not in ("retrieved", "local"):
    raise SystemExit(f"retrieve did not complete: {got}")

listed = rpc(scratch / "f" / "modeld.sock", "listmodels", [])
if int(listed.get("local_count") or 0) < 1:
    raise SystemExit(f"fetcher local_count < 1: {listed}")
man_h = rpc(scratch / "h" / "modeld.sock", "getmodelmanifest", [uri])
man_f = rpc(scratch / "f" / "modeld.sock", "getmodelmanifest", [uri])
sha_h = (man_h.get("files") or [{}])[0].get("sha384")
sha_f = (man_f.get("files") or [{}])[0].get("sha384")
src_sha = hashlib.sha384((scratch / "src" / "weights.safetensors").read_bytes()).hexdigest()
if not sha_h or sha_h.lower() != src_sha or not sha_f or sha_f.lower() != sha_h.lower():
    raise SystemExit(f"sha384 mismatch host={sha_h} fetch={sha_f} src={src_sha}")
print("E2E_NAT_RELAY_HOST PASS", flush=True)
PY
