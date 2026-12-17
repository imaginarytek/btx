#!/usr/bin/env python3
"""Observe actual e2e-all -> GUI URI -> OS smoke preview selection.

Shell fixtures satisfy earlier suite stages and the GUI source preconditions.
Preview executables leave a marker then allow the real OS smoke to report
success or refusal at its first assertion. No install or GUI launch occurs.
"""
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

src = Path(sys.argv[1]).resolve() / "contrib/modelnet"
real_scripts = {"e2e-all.sh", "e2e-gui-uri.sh", "e2e-os-handler.sh"}
cases = [
    ("chosen build without legacy preview", "only", "selected", "wallet"),
    ("chosen build with legacy preview", "legacy", "selected", "wallet"),
    ("chosen BIN with conflicting BIN_DIR", "conflict", "selected", "wallet"),
    ("standalone suite default", "default", "default", "wallet"),
    ("BIN_DIR-only suite", "bin-dir", "selected", "wallet"),
    ("selected preview refuses before canonical display", "refusal", "selected", "preview"),
]

def executable(path, body):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("#!/bin/sh\nset -eu\n" + body + "\n", encoding="utf-8")
    path.chmod(0o755)

correct = 0
for title, mode, wanted, wanted_diag in cases:
    with tempfile.TemporaryDirectory(prefix="btx-uri-", dir="/tmp") as scratch:
        root = Path(scratch)
        scripts = root / "contrib/modelnet"
        scripts.mkdir(parents=True)
        for filename in real_scripts:
            shutil.copy2(src / filename, scripts / filename)
        calls = re.findall(r'\$ROOT/contrib/modelnet/([^"/\s]+\.sh)', (scripts / "e2e-all.sh").read_text())
        for script in set(calls) - real_scripts:
            executable(scripts / script, "exit 0")
        (scripts / "reference").mkdir()
        (scripts / "reference/test_v11.py").write_text("# Stub precondition.\n")
        qt = root / "src/qt"
        qt.mkdir(parents=True)
        (qt / "paymentserver.cpp").write_text(
            'startsWith(QLatin1String("btx:")\nparseBitcoinURI\n', encoding="utf-8",
        )
        (qt / "paymentserver.h").write_text("receivedModelResource\n", encoding="utf-8")
        (qt / "bitcoingui.cpp").write_text("handleModelResource\n", encoding="utf-8")
        marker = root / "preview-marker"
        home = root / "home"
        home.mkdir()
        env = {
            "HOME": str(home), "PATH": "/usr/bin:/bin:/usr/sbin:/sbin", "LC_ALL": "C",
            "PREVIEW_MARKER": str(marker),
        }
        selected = root / "selected build/bin"
        legacy = root / "build-gcc13/bin"
        conflict = root / "conflicting build/bin"
        for label, target in (("selected", selected), ("default", legacy), ("conflicting", conflict)):
            for name in ("btxd", "btx-cli", "btx-modeld", "test_btx"):
                executable(target / name, "exit 0")
            if mode == "only" and label == "default":
                continue
            output = "action=unexpected" if mode == "refusal" and label == "selected" else "action=preview-only"
            executable(target / "btx-open", f"""printf '%s\\n' '{label}' >> "$PREVIEW_MARKER"
printf '%s\\n' '{output}'""")
        if mode in ("only", "legacy", "conflict", "refusal"):
            env["BIN"] = str(selected)
        if mode == "conflict":
            env["BIN_DIR"] = str(conflict)
        if mode == "bin-dir":
            env["BIN_DIR"] = str(selected)
        if mode == "refusal":
            env["BIN_DIR"] = str(conflict)
        result = subprocess.run(["/bin/bash", str(scripts / "e2e-all.sh")], cwd=root, env=env,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=15)
        output = result.stdout.replace(str(root), "<scratch>")
        assert result.returncode == 1, output
        assert "PaymentServer btx intercept precedes parseBitcoinURI" in output, output
        assert "E2E_ALL FAIL: e2e-gui-uri" in output, output
        assert not (root / "e2e-scratch/os-handler").exists(), output
        seen = marker.read_text().splitlines() if marker.exists() else []
        errors = [line for line in output.splitlines() if line.startswith("e2e-os-handler: ")]
        assert len(seen) <= 1 and len(errors) == 1, (seen, output)
        ok = seen == [wanted] and errors[0] == f"e2e-os-handler: {wanted_diag}"
        correct += ok
        print(f"{title}: {'PASS' if ok else 'FAIL'} preview={seen[0] if seen else 'none'} "
              f"expected={wanted}; {errors[0]}")
print(f"{correct}/{len(cases)} preview selections")
sys.exit(0 if correct == len(cases) else 1)
