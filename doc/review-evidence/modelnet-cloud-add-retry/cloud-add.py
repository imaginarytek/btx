"""Qualify the documented cloud add entry point on the shipped helper."""
import argparse
import json
import subprocess
import sys
import tempfile
from pathlib import Path

from helpers import Helper, digest, require

ENDPOINT = "https://modelnet-fixture.invalid"
BUCKET = "modelnet-fixture"
KEY = "cloud-fixture-cli-first"


def snapshot(path):
    stat = path.stat()
    return {"sha256": digest(path), "inode": stat.st_ino, "mtime_ns": stat.st_mtime_ns}


def run(package, cli, out):
    helper_exe = package / "libexec/btx-modeld.real"
    report = {"cases": {}, "cli_sha256": digest(cli), "helper_sha256": digest(helper_exe)}
    out.mkdir(parents=True, exist_ok=True)

    def record(name, facts):
        report["cases"][name] = facts
        print(name, json.dumps(facts), flush=True)

    def save():
        (out / "result.json").write_text(json.dumps(report, indent=2) + "\n")

    with tempfile.TemporaryDirectory(prefix="btx-add-") as directory:
        root = Path(directory)
        helper = Helper(package / "bin/btx-modeld", root, out, "helper", 64 << 20,
                        peer=[], expected_exe=helper_exe)
        credential = root / "fake-store.cred"
        credential.touch(mode=0o600)
        credential.write_text("local-fixture\ndisposable-fixture-value\n")
        opts = ["--endpoint", ENDPOINT, "--bucket", BUCKET, "--layout", "SOURCE_FILES",
                "--provider", "MINIO", "--transport", "fake", "--secret-file", str(credential)]

        def cli_add(*extra):
            completed = subprocess.run(
                [sys.executable, str(cli), "--json", "--socket", str(helper.sock), "cloud", "add", *opts, *extra],
                capture_output=True, text=True, timeout=20,
            )
            result = json.loads(completed.stdout)
            require(result["automatic_spend_atoms"] == 0, "unexpected spend")
            summary = {"exit": completed.returncode, "ok": result["ok"],
                       "error": result.get("error"), "applied": result.get("result", {}).get("applied"),
                       "prefix": result.get("result", {}).get("prefix"),
                       "fake": result.get("result", {}).get("fake")}
            return summary, result.get("result")

        def cloud_status():
            return helper.ok("getcloudstorageinfo")

        def config_path():
            paths = list(helper.store.rglob("cloud.json"))
            require(len(paths) == 1 and paths[0].is_file(), "missing unique helper config")
            return paths[0]

        try:
            helper.start()
            require(cloud_status()["configured"] is False, "store already configured")

            unkeyed = {
                "endpoint": ENDPOINT, "bucket": BUCKET, "prefix": None, "region": None,
                "layout": "SOURCE_FILES", "cloud_object_layout": "SOURCE_FILES",
                "provider": "MINIO", "cloud_provider": "MINIO", "read_strategy": "AUTO",
                "cloud_read_strategy": "AUTO", "credential_ref": str(credential),
                "credential_ref_kind": "path", "allow_request_heavy_cloud_layout": False,
                "use_fake": True, "automatic_spend_atoms": 0,
            }
            missing = helper.rpc("setcloudstorage", [unkeyed])
            error = missing["error"]
            require(error["code"] == "INVALID_PARAMETER" and error["message"] == "idempotency_key required",
                    "native omitted-key control did not reach key validation")
            require(cloud_status()["configured"] is False and not list(helper.store.rglob("cloud.json")),
                    "unkeyed native request mutated the store")
            record("native_without_key", {"error": error["message"], "configured": False})

            default, _ = cli_add()
            configured = cloud_status()["configured"]
            record("documented_cli_setup", {**default, "configured": configured,
                  "config_created": bool(list(helper.store.rglob("cloud.json")))})
            first_ok = (default["exit"] == 0 and default["applied"] is True and
                        default["fake"] is True and configured is True)
            if not first_ok:
                require("idempotency_key required" in (default["error"] or "") and not configured
                        and not list(helper.store.rglob("cloud.json")), "wrong CLI baseline failure")

            # Both controls on the same helper have the identical body other than its operation key.
            native = helper.ok("setcloudstorage", [dict(unkeyed, idempotency_key="cloud-fixture-native-control")])
            require(native["applied"] is True and native["fake"] is True, "keyed native setup failed")
            require(helper.ok("testcloudstorage")["probe_ok"] is True, "fake probe did not pass")
            record("native_with_key", {"applied": True, "fake": True, "probe_ok": True})

            args = ("--idempotency-key", KEY, "--prefix", "first")
            first, first_reply = cli_add(*args)
            record("explicit_cli_setup", first)
            explicit_ok = (first["exit"] == 0 and first["applied"] is True and
                           first["fake"] is True and first["prefix"] == "first")
            if explicit_ok:
                config = config_path()
                require(cloud_status()["prefix"] == "first", "first setting not active")
                require(helper.ok("testcloudstorage")["probe_ok"] is True, "first probe failed")
                backing = next(helper.store.rglob("fakes3-objects.bin"))
                before = [snapshot(config), snapshot(backing)]
                again, again_reply = cli_add(*args)
                same_reply = again_reply == first_reply
                same_store = [snapshot(config), snapshot(backing)] == before
                record("identical_retry", {**again, "same_reply": same_reply, "same_files": same_store})
                require(again["exit"] == 0 and same_reply and same_store, "retry changed configuration")
                conflict, _ = cli_add("--idempotency-key", KEY, "--prefix", "second")
                require(conflict["exit"] != 0 and "IDEMPOTENCY_CONFLICT" in (conflict["error"] or "")
                        and [snapshot(config), snapshot(backing)] == before,
                        "same operation key on a changed configuration did not fail cleanly")
                record("changed_request_same_key", {**conflict, "same_files": True})
                fresh, _ = cli_add("--idempotency-key", "cloud-fixture-cli-second", "--prefix", "second")
                require(fresh["exit"] == 0 and fresh["applied"] is True and
                        cloud_status()["prefix"] == "second", "fresh operation did not apply")
                require(helper.ok("testcloudstorage")["probe_ok"] is True, "healthy updated store probe failed")
                record("new_key_update", {**fresh, "active_prefix": "second", "probe_ok": True})
                new_default, _ = cli_add("--prefix", "default-again")
                require(new_default["exit"] == 0 and new_default["applied"] is True and
                        cloud_status()["prefix"] == "default-again", "fresh default invocation was not distinct")
                record("new_default_invocation", {**new_default, "active_prefix": "default-again"})
            else:
                require("unknown argument" in (first["error"] or "") and first["exit"] == 2,
                        "baseline did not reject the unsupported retry flag")
                repeat, _ = cli_add(*args)
                require(repeat == first, "baseline retry did not reproduce the same result")
                record("identical_retry", repeat)
            report["completed"] = True
        finally:
            helper.cleanup()
            report["clean_exit"] = not helper.cleanup_error and helper.proc is None
            save()

    report["runtime_removed"] = not root.exists()
    report["pass"] = first_ok and explicit_ok and report["clean_exit"] and report["runtime_removed"]
    save()
    return 0 if report["pass"] else 1


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    for name in ("package", "cli", "out"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    raise SystemExit(run(args.package, args.cli, args.out))
