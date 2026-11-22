#!/usr/bin/env python3
"""Reproducible Hermes engine & binary-size hill-climbing benchmark harness (`opraying/hermes`).

Outputs stable JSON metrics covering:
  - `runtime_boot_us`        (fresh `Runtime::new()` + N-API + built-in globals + `close()`)
  - `trailer_mmap_verify_us` (16KB-aligned `MBTHBC01` trailer inspect + manifest + zero-copy `eval_trailer`)
  - `hbc_eval_us`            (zero-copy `BytesView` `.hbc` evaluation)
  - `ts_eval_us`             (native C++ TypeScript stripping + compilation + evaluation)
  - `session_reload_us`      (transactional `HostSession::Session::reload` with caps + integers + N-API + state)
  - `hmr_patch_us`           (1:1 line-preserving pure-JS/TS HMR `compile_module_function` + invocation)
  - `napi_call_ns`           (tight-loop JS -> Node-API v10 native call roundtrip in nanoseconds)
  - `lib_size_bytes`         (total static archive bytes: `libhermes-kit` + `libhermesNapi` for active target)
plus `fast_lane_int_ns`, `runner_exe_bytes`, `stripped_exe_bytes`, per-slice archive sizes, and host telemetry.
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import platform
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import time
from datetime import datetime, timezone
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

REQUIRED_METRIC_KEYS = (
    "runtime_boot_us",
    "trailer_mmap_verify_us",
    "hbc_eval_us",
    "ts_eval_us",
    "session_reload_us",
    "hmr_patch_us",
    "napi_call_ns",
    "lib_size_bytes",
)


def default_host_target() -> str:
    mach = platform.machine().lower()
    arch = "arm64" if mach in ("arm64", "aarch64") else "x86_64"
    if sys.platform == "darwin":
        return f"macos-{arch}"
    if sys.platform.startswith("linux"):
        return f"linux-{arch}"
    if sys.platform == "win32":
        return f"windows-{arch}"
    return sys.platform


def find_moon_bin() -> str | None:
    if shutil.which("moon"):
        return None
    cand = os.path.expanduser("~/.moon/bin")
    if os.path.isfile(os.path.join(cand, "moon")):
        return cand
    nix_cands = sorted(glob.glob("/nix/store/*moonbit*/bin/moon"))
    if nix_cands:
        return os.path.dirname(nix_cands[-1])
    return None


def find_node_bin() -> str | None:
    if shutil.which("node"):
        return None
    nix_cands = sorted(glob.glob("/nix/store/*nodejs*/bin/node"))
    if nix_cands:
        return os.path.dirname(nix_cands[-1])
    return None


def build_env(target: str, debugger: bool, lean: bool) -> dict[str, str]:
    env = os.environ.copy()
    extra_paths = [p for p in (find_moon_bin(), find_node_bin()) if p]
    if extra_paths:
        cur = env.get("PATH", "")
        env["PATH"] = os.pathsep.join(extra_paths + ([cur] if cur else []))
    env["MBT_TARGET"] = target
    if debugger:
        env["HERMES_DEBUGGER"] = "1"
        env.pop("HERMES_LEAN", None)
    elif lean:
        env["HERMES_LEAN"] = "1"
        env["HERMES_LEAN_STRICT"] = "1"
        env.pop("HERMES_DEBUGGER", None)
    else:
        env.pop("HERMES_DEBUGGER", None)
        env.pop("HERMES_LEAN", None)
    return env


def resolve_kit_root() -> Path | None:
    explicit = os.environ.get("HERMES_KIT_ROOT", "").strip()
    if explicit and os.path.isdir(os.path.expanduser(explicit)):
        return Path(os.path.expanduser(explicit)).resolve()
    cands = [
        REPO_ROOT.parent.parent / "mbt-platforms" / "deps" / "hermes-kit",
        REPO_ROOT.parent / "deps" / "hermes-kit",
        REPO_ROOT / "_cache" / "hermes-kit",
        Path.home() / ".cache" / "mbt-hermes" / "kit",
    ]
    for c in cands:
        if c.is_dir():
            return c.resolve()
    return None


def measure_kit_sizes(kit_root: Path | None, target: str, debugger: bool, lean: bool) -> dict:
    if debugger and not target.endswith("-dbg"):
        eff_target = f"{target}-dbg"
    elif lean and not target.endswith("-lean"):
        eff_target = f"{target}-lean"
    else:
        eff_target = target
    out = {
        "effective_target": eff_target,
        "lib_size_bytes": 0,
        "hermes_kit_bytes": 0,
        "hermes_napi_bytes": 0,
        "slice_sizes_bytes": {},
    }
    if not kit_root or not kit_root.is_dir():
        return out

    for entry in sorted(kit_root.iterdir()):
        if not entry.is_dir() or entry.is_symlink():
            continue
        k_a = entry / "lib" / "libhermes-kit.a"
        k_lib = entry / "lib" / "hermes-kit.lib"
        n_a = entry / "lib" / "libhermesNapi.a"
        n_lib = entry / "lib" / "hermesNapi.lib"
        kb = k_lib.stat().st_size if k_lib.is_file() else (k_a.stat().st_size if k_a.is_file() else 0)
        nb = n_lib.stat().st_size if n_lib.is_file() else (n_a.stat().st_size if n_a.is_file() else 0)
        if kb > 0:
            out["slice_sizes_bytes"][entry.name] = kb + nb

    tdir = kit_root / eff_target
    if tdir.is_dir():
        k_a = tdir / "lib" / "libhermes-kit.a"
        k_lib = tdir / "lib" / "hermes-kit.lib"
        n_a = tdir / "lib" / "libhermesNapi.a"
        n_lib = tdir / "lib" / "hermesNapi.lib"
        kb = k_lib.stat().st_size if k_lib.is_file() else (k_a.stat().st_size if k_a.is_file() else 0)
        nb = n_lib.stat().st_size if n_lib.is_file() else (n_a.stat().st_size if n_a.is_file() else 0)
        out["hermes_kit_bytes"] = kb
        out["hermes_napi_bytes"] = nb
        out["lib_size_bytes"] = kb + nb
    return out


def host_snapshot() -> dict:
    snap: dict = {
        "timestamp": datetime.now(timezone.utc).isoformat(),
        "platform": platform.platform(),
        "cpus": os.cpu_count(),
    }
    if hasattr(os, "getloadavg"):
        snap["loadavg"] = [round(x, 2) for x in os.getloadavg()]
    return snap


def measure_stripped_exe_bytes(exe_path: Path) -> int:
    if not exe_path.is_file():
        return 0
    strip_bin = shutil.which("strip")
    if not strip_bin:
        return exe_path.stat().st_size
    with tempfile.TemporaryDirectory() as td:
        copied = Path(td) / exe_path.name
        shutil.copy2(exe_path, copied)
        args = [strip_bin, "-x", str(copied)] if sys.platform == "darwin" else [strip_bin, str(copied)]
        subprocess.run(args, capture_output=True)
        return copied.stat().st_size


def build_bench_binary(env: dict[str, str], eff_target: str) -> tuple[Path, float]:
    target_dir = f"_build/bench-{eff_target}"
    t0 = time.monotonic()
    r = subprocess.run(
        [
            "moon",
            "build",
            "--release",
            "--target",
            "native",
            "--target-dir",
            target_dir,
            "examples/engine_bench",
        ],
        cwd=REPO_ROOT,
        env=env,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    dt = round(time.monotonic() - t0, 3)
    if r.returncode != 0:
        sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
        sys.exit(r.returncode)

    cands = sorted((REPO_ROOT / target_dir).rglob("*engine_bench.exe"))
    if not cands:
        cands = sorted((REPO_ROOT / target_dir).rglob("*engine_bench*"))
    exe_cands = [c for c in cands if c.is_file() and os.access(c, os.X_OK)]
    if not exe_cands:
        sys.exit(f"error: built engine_bench executable not found under {target_dir}")
    return exe_cands[0], dt


def run_bench_once(exe: Path, env: dict[str, str]) -> dict:
    use_time_l = sys.platform == "darwin" and os.path.isfile("/usr/bin/time")
    cmd = (["/usr/bin/time", "-l", str(exe)] if use_time_l else [str(exe)])
    t0 = time.monotonic()
    r = subprocess.run(
        cmd,
        cwd=REPO_ROOT,
        env=env,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    wall_s = round(time.monotonic() - t0, 4)
    if r.returncode != 0:
        sys.stderr.write(r.stdout + "\n" + r.stderr + "\n")
        sys.exit(r.returncode)

    payload = None
    for line in r.stdout.splitlines():
        if line.startswith("BENCH_JSON:"):
            payload = json.loads(line[len("BENCH_JSON:") :])
            break
    if payload is None:
        sys.exit(f"error: BENCH_JSON line missing in output:\n{r.stdout}")

    max_rss_mb = 0.0
    m_rss = re.search(r"(\d+)\s+maximum resident set size", r.stderr)
    if m_rss:
        max_rss_mb = round(int(m_rss.group(1)) / (1024.0 * 1024.0), 2)
    payload["process_wall_s"] = wall_s
    payload["max_rss_mb"] = max_rss_mb
    return payload


def prepare_lean_hbc_fixtures(kit_root: Path | None, base_target: str, target_dir: Path) -> Path:
    hermesc = None
    if kit_root:
        for cand_slice in (base_target, f"{base_target}-lean", default_host_target()):
            cand = kit_root / cand_slice / "bin" / ("hermesc.exe" if os.name == "nt" else "hermesc")
            if cand.is_file() and os.access(cand, os.X_OK):
                hermesc = cand
                break
    if not hermesc:
        sys.exit("error: hermesc not found in hermes-kit/<slice>/bin for --lean fixture precompilation")

    fix_dir = target_dir / "lean-fixtures"
    fix_dir.mkdir(parents=True, exist_ok=True)
    specs = {
        "workload": (
            True,
            "interface Point { x: number; y: number; }\n"
            "function dotSum(n: number): number {\n"
            "  let acc = 0;\n"
            "  for (let i = 0; i < n; i++) {\n"
            "    const p: Point = { x: i, y: i + 1 };\n"
            "    acc += p.x * p.y;\n"
            "  }\n"
            "  return acc;\n"
            "}\n"
            "dotSum(32);\n",
        ),
        "boot": (
            False,
            'globalThis.__benchRoute = globalThis.__benchRoute ?? { path: "/bench", seq: 1 };\n'
            'const m = requireNativeModule("bench_napi");\n'
            'm.fastAdd(__host.env.ping(), $fast.add(20, 21));\n',
        ),
        "napi_driver": (
            False,
            "(function() { const m = requireNativeModule('bench_napi'); return function(n) { let s = 0; for (let i = 0; i < n; i++) { s = m.fastAdd(s, 1); } return s; }; })();\n",
        ),
        "fast_driver": (
            False,
            "(function() { const f = $fast; return function(n) { let s = 0; for (let i = 0; i < n; i++) { s = f.add(s, 1); } return s; }; })();\n",
        ),
    }
    for stem, (is_ts, code) in specs.items():
        src_p = fix_dir / f"{stem}.{'ts' if is_ts else 'js'}"
        hbc_p = fix_dir / f"{stem}.hbc"
        src_p.write_text(code, encoding="utf-8")
        cmd = [str(hermesc), "-emit-binary", "-O", "-Xes6-block-scoping", "-Xasync-generators"]
        if is_ts:
            cmd.extend(["-parse-ts", "-transform-ts"])
        cmd.extend(["-out", str(hbc_p), str(src_p)])
        subprocess.check_call(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return fix_dir


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--target", default=default_host_target(), help="Target slice (default: host)")
    ap.add_argument("--debugger", action="store_true", help="Benchmark against `<target>-dbg` slice")
    ap.add_argument("--lean", action="store_true", help="Benchmark against `<target>-lean` compiler-free slice")
    ap.add_argument("--runs", type=int, default=3, help="Process repetitions (reports median, default: 3)")
    ap.add_argument("--out", help="Write full JSON report to this file")
    ap.add_argument("--compare", help="Compare metrics against a baseline JSON report")
    ap.add_argument("--json", action="store_true", help="Print JSON report directly to stdout")
    args = ap.parse_args()

    if args.runs < 1:
        ap.error("--runs must be >= 1")
    if args.debugger and args.lean:
        ap.error("--debugger and --lean are mutually exclusive")
    if args.target.endswith("-dbg"):
        args.target = args.target[:-4]
        args.debugger = True
    elif args.target.endswith("-lean"):
        args.target = args.target[:-5]
        args.lean = True

    env = build_env(args.target, args.debugger, args.lean)
    kit_root = resolve_kit_root()
    size_info = measure_kit_sizes(kit_root, args.target, args.debugger, args.lean)
    if size_info["lib_size_bytes"] <= 0:
        sys.exit(
            f"error: hermes-kit slice '{size_info['effective_target']}' not found under {kit_root}"
        )

    snap = host_snapshot()
    exe_path, build_s = build_bench_binary(env, size_info["effective_target"])
    if args.lean:
        lean_fix = prepare_lean_hbc_fixtures(
            kit_root, args.target, REPO_ROOT / f"_build/bench-{size_info['effective_target']}"
        )
        env["HERMES_BENCH_LEAN_DIR"] = str(lean_fix)
    else:
        env.pop("HERMES_BENCH_LEAN_DIR", None)
    runner_exe_bytes = exe_path.stat().st_size
    stripped_exe_bytes = measure_stripped_exe_bytes(exe_path)

    samples = [run_bench_once(exe_path, env) for _ in range(args.runs)]

    metrics = {
        "runtime_boot_us": round(statistics.median(s["runtime_boot_us"] for s in samples), 2),
        "trailer_mmap_verify_us": round(
            statistics.median(s["trailer_mmap_verify_us"] for s in samples), 2
        ),
        "hbc_eval_us": round(statistics.median(s["hbc_eval_us"] for s in samples), 2),
        "ts_eval_us": round(statistics.median(s["ts_eval_us"] for s in samples), 2),
        "session_reload_us": round(statistics.median(s["session_reload_us"] for s in samples), 2),
        "hmr_patch_us": round(statistics.median(s["hmr_patch_us"] for s in samples), 2),
        "napi_call_ns": round(statistics.median(s["napi_call_ns"] for s in samples), 2),
        "lib_size_bytes": size_info["lib_size_bytes"],
        "fast_lane_int_ns": round(statistics.median(s["fast_lane_int_ns"] for s in samples), 2),
        "hermes_kit_bytes": size_info["hermes_kit_bytes"],
        "hermes_napi_bytes": size_info["hermes_napi_bytes"],
        "runner_exe_bytes": runner_exe_bytes,
        "stripped_exe_bytes": stripped_exe_bytes,
        "max_rss_mb": round(statistics.median(s["max_rss_mb"] for s in samples), 2),
        "build_release_s": build_s,
    }

    for k in REQUIRED_METRIC_KEYS:
        assert k in metrics, f"missing required metric {k}"

    report = {
        "schema_version": 1,
        "target": size_info["effective_target"],
        "runs": args.runs,
        "host": snap,
        "metrics": metrics,
        "slice_sizes_bytes": size_info["slice_sizes_bytes"],
        "samples": samples,
    }

    if args.compare:
        with open(args.compare, encoding="utf-8") as f:
            base_doc = json.load(f)
        base_m = base_doc.get("metrics", base_doc)
        deltas = {}
        for k in REQUIRED_METRIC_KEYS + ("fast_lane_int_ns", "stripped_exe_bytes"):
            if k in base_m and base_m[k]:
                cur_v = metrics[k]
                old_v = base_m[k]
                pct = round((cur_v - old_v) / old_v * 100.0, 2)
                deltas[k] = {"baseline": old_v, "current": cur_v, "delta_pct": pct}
        report["comparison"] = deltas

    if args.out:
        out_path = Path(args.out)
        out_path.parent.mkdir(parents=True, exist_ok=True)
        out_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")

    if args.json:
        print(json.dumps(report, indent=2))
    else:
        print(f"Target: {report['target']} ({args.runs} runs)")
        for k in REQUIRED_METRIC_KEYS + ("fast_lane_int_ns", "stripped_exe_bytes", "max_rss_mb"):
            extra = ""
            if "comparison" in report and k in report["comparison"]:
                pct = report["comparison"][k]["delta_pct"]
                extra = f"  ({pct:+.2f}% vs baseline)"
            print(f"  {k:26s}: {metrics[k]}{extra}")
        if args.out:
            print(f"\nSaved JSON report -> {args.out}")


if __name__ == "__main__":
    main()
