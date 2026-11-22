#!/usr/bin/env python3
"""Build a standalone static `hermes-kit` for macOS, iOS, visionOS, watchOS, Android, or Linux.

Default Hermes upstream: `https://github.com/tmikov/hermes.git` (`hermes-node` integration
branch `80ea8dc99faa5fb5e43525f056d4708f283a785a`: `static_h` + `no-icu` + `sh-unit-embedding`
+ `x86-jit` + `wasm-new` + `hermes-node-fixes`).

Supported targets:
  Apple:   macos-arm64, macos-x86_64, macos-universal,
           ios, ios-sim, visionos, visionos-sim,
           watchos (arm64), watchos-arm64_32 (Boost.Context=0 + HV_PREFER32), watchos-sim,
           maccatalyst
  Android: android-arm64-v8a, android-x86_64 (HERMES_IS_ANDROID=OFF => zero fbjni/Java dep!)
  Linux:   linux-x86_64, linux-arm64 (ICU-free via `no-icu`, PIC=ON, JIT=1)
"""
import argparse
import os
import platform
import shutil
import subprocess
import sys
from pathlib import Path

DEFAULT_REPO = "https://github.com/tmikov/hermes.git"
DEFAULT_COMMIT = "80ea8dc99faa5fb5e43525f056d4708f283a785a"

APPLE_TARGETS = {
    # target: (sdk, archs, min_os, jit_mode, extra_cmake_args)
    "macos-arm64":     ("macosx",           "arm64",        "14.0", 1, []),
    "macos-x86_64":    ("macosx",           "x86_64",       "14.0", 1, []),
    "macos-universal": ("macosx",           "arm64;x86_64", "14.0", 1, []),
    "ios":             ("iphoneos",         "arm64",        "17.0", 0, []),
    "ios-sim":         ("iphonesimulator",  "arm64",        "17.0", 0, []),
    "visionos":        ("xros",             "arm64",        "1.0",  0, []),
    "visionos-sim":    ("xrsimulator",      "arm64",        "1.0",  0, []),
    "watchos":         ("watchos",          "arm64",        "10.0", 0, [
        "-DHERMESVM_LOG_HEAP_SEGMENT_SIZE=20",
    ]),
    "watchos-arm64_32": ("watchos",         "arm64_32",     "10.0", 0, [
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
        "-DHERMESVM_HEAP_HV_MODE=HEAP_HV_PREFER32",
        "-DHERMESVM_LOG_HEAP_SEGMENT_SIZE=20",
    ]),
    "watchos-sim":     ("watchsimulator",   "arm64",        "10.0", 0, [
        "-DHERMESVM_LOG_HEAP_SEGMENT_SIZE=20",
    ]),
    "maccatalyst":     ("catalyst",         "arm64",        "17.0", 1, [
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
    ]),
}


def run(cmd, cwd=None, env=None):
    print("+", " ".join(str(x) for x in cmd), flush=True)
    subprocess.check_call([str(x) for x in cmd], cwd=cwd, env=env)


def default_host_target():
    mach = platform.machine().lower()
    arch = "arm64" if mach in ("arm64", "aarch64") else "x86_64"
    if sys.platform == "darwin":
        return f"macos-{arch}"
    if sys.platform.startswith("linux"):
        return f"linux-{arch}"
    sys.exit(f"unsupported host platform: {sys.platform}")


def ensure_hermes_source(cache_root: Path, repo: str, commit: str) -> Path:
    src = cache_root / "src" / "hermes"
    if not (src / ".git").is_dir():
        src.parent.mkdir(parents=True, exist_ok=True)
        run(["git", "init", src])
        run(["git", "-C", src, "remote", "add", "origin", repo])
    head = subprocess.run(
        ["git", "-C", str(src), "rev-parse", "HEAD"],
        capture_output=True, text=True
    )
    if head.returncode != 0 or not head.stdout.strip().startswith(commit[:12]):
        run(["git", "-C", src, "fetch", "--depth", "1", "origin", commit])
        run(["git", "-C", src, "checkout", "--detach", "FETCH_HEAD"])
    return src


def cmake_generator():
    if shutil.which("ninja"):
        return ["-G", "Ninja"]
    return []


def build_host_tools(src: Path, cache_root: Path, jobs: int) -> Path:
    host_build = cache_root / "build-host-tools"
    import_cmake = host_build / "ImportHostCompilers.cmake"
    hermesc = host_build / "bin" / "hermesc"
    shermes = host_build / "bin" / "shermes"
    if import_cmake.is_file() and hermesc.is_file() and shermes.is_file():
        return host_build
    cc = "/usr/bin/clang" if sys.platform == "darwin" else (shutil.which("clang") or "clang")
    cxx = "/usr/bin/clang++" if sys.platform == "darwin" else (shutil.which("clang++") or "clang++")
    run([
        "cmake", "-S", src, "-B", host_build, *cmake_generator(),
        f"-DCMAKE_C_COMPILER={cc}",
        f"-DCMAKE_CXX_COMPILER={cxx}",
        "-DCMAKE_BUILD_TYPE=Release",
        "-DHERMES_ENABLE_DEBUGGER=OFF",
        "-DHERMES_ENABLE_INTL=OFF",
        "-DHERMES_ENABLE_TEST_SUITE=OFF",
        "-DHERMESVM_ALLOW_JIT=0",
    ])
    run(["cmake", "--build", host_build, "--target", "hermesc", "shermes", "-j", str(jobs)])
    return host_build


def main():
    repo_root = Path(__file__).resolve().parents[1]
    default_deps = repo_root.parent.parent / "mbt-platforms" / "deps" / "hermes-kit"
    if not default_deps.parent.is_dir():
        default_deps = repo_root / "_cache" / "hermes-kit"

    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--target", default=default_host_target(), help="Target slice to build")
    ap.add_argument("--out-root", default=str(default_deps), help="Root directory for <target>/ kit")
    ap.add_argument("--cache-dir", default=str(Path.home() / ".cache" / "mbt-hermes"))
    ap.add_argument("--hermes-repo", default=DEFAULT_REPO)
    ap.add_argument("--hermes-commit", default=DEFAULT_COMMIT)
    ap.add_argument("--hermes-src", help="Use an existing Hermes source directory")
    ap.add_argument("--build-type", default="Release", choices=["Release", "MinSizeRel", "Debug"])
    ap.add_argument("--asan", action="store_true", help="Enable AddressSanitizer")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
    args = ap.parse_args()

    cache_root = Path(args.cache_dir).expanduser().resolve()
    src = Path(args.hermes_src).resolve() if args.hermes_src else ensure_hermes_source(
        cache_root, args.hermes_repo, args.hermes_commit
    )
    commit = subprocess.check_output(["git", "-C", str(src), "rev-parse", "HEAD"], text=True).strip()

    suffix = f"{args.target}{'-asan' if args.asan else ''}"
    out_dir = Path(args.out_root).expanduser().resolve() / suffix
    build_dir = cache_root / f"build-kit-{suffix}"
    kit_cmake_dir = repo_root / "kit"

    common_flags = [
        f"-DHERMES_SRC_DIR={src}",
        f"-DHERMES_KIT_OUT_DIR={out_dir}",
        f"-DHERMES_KIT_TARGET_NAME={suffix}",
        f"-DHERMES_KIT_COMMIT={commit}",
        f"-DCMAKE_BUILD_TYPE={'Debug' if args.asan else args.build_type}",
        "-DCMAKE_POSITION_INDEPENDENT_CODE=ON",
        "-DBUILD_SHARED_LIBS=OFF",
        "-DHERMES_BUILD_SHARED_JSI=OFF",
        "-DHERMES_BUILD_APPLE_FRAMEWORK=OFF",
        "-DHERMES_ENABLE_NAPI=ON",
        "-DHERMES_ENABLE_DEBUGGER=OFF",
        "-DHERMES_ENABLE_INTL=OFF",
        "-DHERMES_ENABLE_TEST_SUITE=OFF",
        f"-DHERMES_ENABLE_ADDRESS_SANITIZER={'ON' if args.asan else 'OFF'}",
    ]

    host_tools_dir = None
    target = args.target

    if target in APPLE_TARGETS:
        if sys.platform != "darwin":
            sys.exit("Apple targets require macOS with Xcode")
        sdk, archs, min_os, jit_mode, extra = APPLE_TARGETS[target]
        xcrun_sdk = "macosx" if sdk == "catalyst" else sdk
        sdk_path = subprocess.check_output(
            ["xcrun", "--sdk", xcrun_sdk, "--show-sdk-path"], text=True
        ).strip()
        is_host_mac = (sdk == "macosx")
        if not is_host_mac:
            host_tools_dir = build_host_tools(src, cache_root, args.jobs)
            common_flags.append(f"-DIMPORT_HOST_COMPILERS={host_tools_dir / 'ImportHostCompilers.cmake'}")
        cfg_cmd = [
            "cmake", "-S", kit_cmake_dir, "-B", build_dir, *cmake_generator(),
            "-DCMAKE_C_COMPILER=/usr/bin/clang",
            "-DCMAKE_CXX_COMPILER=/usr/bin/clang++",
            f"-DHERMES_APPLE_SYSROOT_PATH={sdk_path}",
            f"-DHERMES_APPLE_TARGET_PLATFORM={sdk_path if sdk != 'catalyst' else 'catalyst'}",
            f"-DCMAKE_OSX_SYSROOT={sdk_path}",
            f"-DCMAKE_OSX_ARCHITECTURES={archs}",
            f"-DCMAKE_OSX_DEPLOYMENT_TARGET={min_os}",
            f"-DHERMESVM_ALLOW_JIT={jit_mode}",
            *common_flags,
            *extra,
        ]
    elif target.startswith("android-"):
        abi = target.removeprefix("android-")
        ndk = os.environ.get("ANDROID_NDK_HOME") or os.environ.get("ANDROID_NDK_ROOT")
        if not ndk:
            sys.exit("Set ANDROID_NDK_HOME to build Android kits")
        host_tools_dir = build_host_tools(src, cache_root, args.jobs)
        jit_mode = 1 if abi in ("arm64-v8a", "x86_64") else 0
        cfg_cmd = [
            "cmake", "-S", kit_cmake_dir, "-B", build_dir, *cmake_generator(),
            f"-DCMAKE_TOOLCHAIN_FILE={ndk}/build/cmake/android.toolchain.cmake",
            f"-DANDROID_ABI={abi}",
            "-DANDROID_PLATFORM=android-33",
            "-DANDROID_STL=c++_shared",
            # HERMES_IS_ANDROID=OFF deliberately avoids fbjni & Java Unicode/Intl!
            "-DHERMES_IS_ANDROID=OFF",
            f"-DHERMESVM_ALLOW_JIT={jit_mode}",
            f"-DIMPORT_HOST_COMPILERS={host_tools_dir / 'ImportHostCompilers.cmake'}",
            *common_flags,
        ]
    elif target in ("linux-x86_64", "linux-arm64"):
        cc = shutil.which("clang") or "clang"
        cxx = shutil.which("clang++") or "clang++"
        cfg_cmd = [
            "cmake", "-S", kit_cmake_dir, "-B", build_dir, *cmake_generator(),
            f"-DCMAKE_C_COMPILER={cc}",
            f"-DCMAKE_CXX_COMPILER={cxx}",
            "-DHERMESVM_ALLOW_JIT=1",
            *common_flags,
        ]
    else:
        sys.exit(f"unknown target: {target!r}")

    run(cfg_cmd)
    # Build host compilers in-tree when building native host slice, plus cut the kit
    build_targets = ["hermes-kit-probe"]
    if host_tools_dir is None:
        build_targets.extend(["hermesc", "shermes"])
    run(["cmake", "--build", build_dir, "--target", *build_targets, "-j", str(args.jobs)])

    out_bin = out_dir / "bin"
    out_bin.mkdir(parents=True, exist_ok=True)
    bin_dirs = [host_tools_dir / "bin"] if host_tools_dir else [build_dir / "bin", build_dir / "hermes" / "bin"]
    for tool in ("hermesc", "shermes"):
        for bd in bin_dirs:
            tp = bd / tool
            if tp.is_file():
                shutil.copy2(tp, out_bin / tool)
                break

    # Keep HermesRuntime's header copy + Static Hermes C headers in lockstep
    rt_hdr = repo_root / "HermesRuntime" / "hermes_kit_abi.h"
    if rt_hdr.parent.is_dir():
        shutil.copy2(kit_cmake_dir / "hermes_kit_abi.h", rt_hdr)
        rt_inc = repo_root / "HermesRuntime" / "include"
        if (out_dir / "include").is_dir():
            shutil.copytree(out_dir / "include", rt_inc, dirs_exist_ok=True)

    print(f"\nBuilt Hermes kit successfully: {out_dir}")


if __name__ == "__main__":
    main()
