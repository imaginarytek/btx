#!/usr/bin/env python3
"""Observe helper selection through the real shell launchers.

No ModelNet runtime is started. The marker helpers exit on invocation and the
real harness reports their intentional early exit. Earlier suite checks are
stubbed so each suite case stops at the actual local-helper stage.
"""
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile

side = Path(sys.argv[1]).resolve()
scripts = side / "contrib/modelnet"
case_defs = [
    ("suite with a stale default", True, "auto", True, "selected"),
    ("suite without a default", True, "auto", False, "selected"),
    ("suite explicit override", True, "override", True, "override"),
    ("standalone default", False, None, True, "default"),
    ("suite explicit missing helper", True, "missing", True, None),
]

def executable(path, script):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("#!/bin/sh\n" + script, encoding="utf-8")
    path.chmod(0o755)

passed = 0
for title, suite, mode, has_default, expected in case_defs:
    with tempfile.TemporaryDirectory(prefix="btx-qualifier-", dir="/tmp") as tmp:
        root = Path(tmp)
        modelnet = root / "contrib/modelnet"
        modelnet.mkdir(parents=True)
        for name in ("e2e-all.sh", "e2e-local-helper.sh", "failfast.py"):
            shutil.copy2(scripts / name, modelnet / name)
        selected = root / "selected build" / "bin"
        override = root / "override build" / "btx-modeld"
        missing = root / "unavailable build" / "btx-modeld"
        default = root / "build-gcc13/bin/btx-modeld"
        marker = root / "launched"
        stage_four = root / "stage-four-path"
        home = root / "home"
        home.mkdir()
        env = {
            "HOME": str(home),
            "PATH": "/usr/bin:/bin:/usr/sbin:/sbin",
            "LC_ALL": "C",
            "BIN": str(selected),
            "LAUNCH_MARKER": str(marker),
            "STAGE_FOUR_MARKER": str(stage_four),
        }
        for name in ("btxd", "btx-cli", "test_btx"):
            executable(selected / name, "exit 0\n")
        for helper, label in ((selected / "btx-modeld", "selected"), (override, "override"), (default, "default")):
            if helper == default and not has_default:
                continue
            executable(helper, f"printf '%s\\n' {shlex.quote(label)} >> \"$LAUNCH_MARKER\"\nexit 73\n")
        executable(modelnet / "validate-doc-examples.sh", "exit 0\n")
        executable(modelnet / "e2e-two-helper-pq1.sh", "printf '%s\\n' \"$MODELD\" > \"$STAGE_FOUR_MARKER\"\n")
        reference = modelnet / "reference"
        reference.mkdir()
        (reference / "test_v11.py").write_text("# Earlier suite stage is stubbed.\n", encoding="utf-8")
        if mode == "override":
            env["MODELD"] = str(override)
        elif mode == "missing":
            env["MODELD"] = str(missing)
        driver = modelnet / ("e2e-all.sh" if suite else "e2e-local-helper.sh")
        completed = subprocess.run(["/bin/bash", str(driver)], cwd=root, env=env, stdout=subprocess.PIPE,
                                   stderr=subprocess.STDOUT, text=True, timeout=12)
        output = completed.stdout.replace(str(root), "<scratch>")
        assert completed.returncode != 0, output
        if suite:
            forwarded = {"auto": selected / "btx-modeld", "override": override, "missing": missing}[mode]
            assert stage_four.read_text().strip() == str(forwarded), output
            assert "local helper" in output and "E2E_ALL FAIL: e2e-local-helper" in output, output
        actual = marker.read_text().splitlines() if marker.exists() else []
        assert len(actual) <= 1, (actual, output)
        assert not (root / "e2e-scratch/local-helper").exists(), output
        expected_output = (f"btx-modeld missing: {missing}" if expected is None else "")
        observed = actual[0] if actual else "none"
        correct = actual == ([] if expected is None else [expected])
        if expected_output:
            correct = correct and expected_output.replace(str(root), "<scratch>") in output
        passed += correct
        relevant = [line for line in output.splitlines() if "missing:" in line or "helper exited" in line]
        print(f"{title}: {'PASS' if correct else 'FAIL'} helper={observed} "
              f"expected={expected or 'missing override diagnostic'}")
        for line in relevant:
            print(f"  {line}")
print(f"{passed}/{len(case_defs)} helper selections")
sys.exit(0 if passed == len(case_defs) else 1)
