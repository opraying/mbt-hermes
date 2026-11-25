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
  Android: android-arm64-v8a, android-x86_64 (HERMES_IS_ANDROID=OFF + UNICODE_LITE=ON => zero fbjni/Java dep!)
  Linux:   linux-x86_64, linux-arm64 (ICU-free via `HERMES_UNICODE_LITE=ON`, PIC=ON, JIT=1)
"""
import argparse
import glob
import os
import platform
import shutil
import subprocess
import sys
from pathlib import Path

DEFAULT_REPO = "https://github.com/tmikov/hermes.git"
DEFAULT_COMMIT = "80ea8dc99faa5fb5e43525f056d4708f283a785a"

APPLE_TARGETS = {
    # target: (sdk, cmake_sys_name, archs, min_os, triple_opt, jit_mode, extra_cmake_args)
    "macos-arm64":     ("macosx",          "Darwin",   "arm64",        "14.0", "",                                   1, []),
    "macos-x86_64":    ("macosx",          "Darwin",   "x86_64",       "14.0", "",                                   1, []),
    "macos-universal": ("macosx",          "Darwin",   "arm64;x86_64", "14.0", "",                                   1, []),
    "ios":             ("iphoneos",        "iOS",      "arm64",        "17.0", "arm64-apple-ios17.0",                0, [
        "-DHERMES_IS_MOBILE_BUILD=ON",
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
    ]),
    "ios-sim":         ("iphonesimulator", "iOS",      "arm64",        "17.0", "arm64-apple-ios17.0-simulator",      0, [
        "-DHERMES_IS_MOBILE_BUILD=ON",
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
    ]),
    "visionos":        ("xros",            "visionOS", "arm64",        "1.0",  "arm64-apple-xros1.0",                0, [
        "-DHERMES_IS_MOBILE_BUILD=ON",
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
    ]),
    "visionos-sim":    ("xrsimulator",     "visionOS", "arm64",        "1.0",  "arm64-apple-xros1.0-simulator",      0, [
        "-DHERMES_IS_MOBILE_BUILD=ON",
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
    ]),
    "watchos":         ("watchos",         "watchOS",  "arm64",        "10.0", "arm64-apple-watchos10.0",            0, [
        "-DHERMES_IS_MOBILE_BUILD=ON",
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
        "-DHERMESVM_LOG_HEAP_SEGMENT_SIZE=20",
    ]),
    "watchos-arm64_32": ("watchos",        "watchOS",  "arm64_32",     "10.0", "arm64_32-apple-watchos10.0",         0, [
        "-DHERMES_IS_MOBILE_BUILD=ON",
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
        "-DHERMESVM_HEAP_HV_MODE=HEAP_HV_PREFER32",
        "-DHERMESVM_LOG_HEAP_SEGMENT_SIZE=20",
    ]),
    "watchos-sim":     ("watchsimulator",  "watchOS",  "arm64",        "10.0", "arm64-apple-watchos10.0-simulator",  0, [
        "-DHERMES_IS_MOBILE_BUILD=ON",
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
        "-DHERMESVM_LOG_HEAP_SEGMENT_SIZE=20",
    ]),
    "maccatalyst":     ("catalyst",        "Darwin",   "arm64",        "17.0", "arm64-apple-ios17.0-macabi",         0, [
        "-DHERMES_IS_MOBILE_BUILD=ON",
        "-DHERMES_ALLOW_BOOST_CONTEXT=0",
        "-DCMAKE_THREAD_LIBS_INIT=-lpthread",
        "-DCMAKE_HAVE_THREADS_LIBRARY=1",
        "-DCMAKE_USE_PTHREADS_INIT=1",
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
    if sys.platform == "win32":
        return f"windows-{arch}"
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


def discover_android_ndk() -> str:
    for var in ("ANDROID_NDK_HOME", "ANDROID_NDK_ROOT"):
        val = os.environ.get(var, "").strip()
        if val and os.path.isdir(val):
            return val
    roots = []
    if os.environ.get("ANDROID_HOME"):
        roots.append(os.path.join(os.environ["ANDROID_HOME"], "ndk"))
    if os.environ.get("ANDROID_SDK_ROOT"):
        roots.append(os.path.join(os.environ["ANDROID_SDK_ROOT"], "ndk"))
    roots.extend([
        "/opt/homebrew/share/android-commandlinetools/ndk",
        os.path.expanduser("~/Library/Android/sdk/ndk"),
        os.path.expanduser("~/Android/Sdk/ndk"),
    ])
    for r in roots:
        cands = sorted(glob.glob(os.path.join(r, "*")))
        for c in reversed(cands):
            if os.path.isfile(os.path.join(c, "build/cmake/android.toolchain.cmake")):
                return c
    return ""


def build_host_tools(src: Path, cache_root: Path, jobs: int) -> Path:
    # Fast path: reuse compilers already built inside `build-kit-<host>`!
    host_kit_build = cache_root / f"build-kit-{default_host_target()}"
    if (
        (host_kit_build / "ImportHostCompilers.cmake").is_file()
        and (host_kit_build / "bin" / "hermesc").is_file()
        and (host_kit_build / "bin" / "shermes").is_file()
    ):
        return host_kit_build

    host_build = cache_root / "build-host-tools"
    import_cmake = host_build / "ImportHostCompilers.cmake"
    hermesc = host_build / "bin" / "hermesc"
    shermes = host_build / "bin" / "shermes"
    if import_cmake.is_file() and hermesc.is_file() and shermes.is_file():
        return host_build
    cc = "/usr/bin/clang" if sys.platform == "darwin" else (shutil.which("clang") or shutil.which("gcc") or "cc")
    cxx = "/usr/bin/clang++" if sys.platform == "darwin" else (shutil.which("clang++") or shutil.which("g++") or "c++")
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
    ap.add_argument("--debugger", action="store_true", help="Enable Hermes CDPAgent Debugger + Memory Instrumentation (-dbg slice)")
    ap.add_argument("--lean", action="store_true", help="Build compiler-free, JIT-free VM-only slice (-lean, ~1.90MB stripped for .hbc/SHUnit production shells)")
    ap.add_argument("--lean-with-jit", action="store_true", help="Keep baseline JIT enabled when building --lean")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
    args = ap.parse_args()

    if args.target.endswith("-dbg"):
        args.target = args.target[:-4]
        args.debugger = True
    elif args.target.endswith("-lean"):
        args.target = args.target[:-5]
        args.lean = True
    if args.debugger and args.lean:
        ap.error("--debugger and --lean are mutually exclusive")

    cache_root = Path(args.cache_dir).expanduser().resolve()
    src = Path(args.hermes_src).resolve() if args.hermes_src else ensure_hermes_source(
        cache_root, args.hermes_repo, args.hermes_commit
    )
    if (src / ".git").is_dir() and shutil.which("git"):
        commit = subprocess.check_output(["git", "-C", str(src), "rev-parse", "HEAD"], text=True).strip()
    else:
        commit = args.hermes_commit

    suffix = f"{args.target}{'-dbg' if args.debugger else ''}{'-lean' if args.lean else ''}{'-asan' if args.asan else ''}"
    out_dir = Path(args.out_root).expanduser().resolve() / suffix
    build_dir = cache_root / f"build-kit-{suffix}"
    kit_cmake_dir = repo_root / "kit"

    common_flags = [
        f"-DPython_EXECUTABLE={Path(sys.executable).as_posix()}",
        f"-DHERMES_SRC_DIR={src.as_posix()}",
        f"-DHERMES_KIT_OUT_DIR={out_dir.as_posix()}",
        f"-DHERMES_KIT_TARGET_NAME={suffix}",
        f"-DHERMES_KIT_COMMIT={commit}",
        f"-DCMAKE_BUILD_TYPE={'Debug' if args.asan else args.build_type}",
        "-DCMAKE_POSITION_INDEPENDENT_CODE=ON",
        "-DBUILD_SHARED_LIBS=OFF",
        "-DHERMES_BUILD_SHARED_JSI=OFF",
        "-DHERMES_BUILD_APPLE_FRAMEWORK=OFF",
        "-DHERMES_ENABLE_NAPI=ON",
        "-DJSI_UNSTABLE=ON",
        f"-DHERMES_BUILD_LEAN_LIBHERMES={'ON' if args.lean else 'OFF'}",
        f"-DHERMES_KIT_LEAN={'ON' if args.lean else 'OFF'}",
        f"-DHERMES_ENABLE_DEBUGGER={'ON' if args.debugger else 'OFF'}",
        f"-DHERMES_MEMORY_INSTRUMENTATION={'ON' if args.debugger else 'OFF'}",
        "-DHERMES_ENABLE_INTL=OFF",
        "-DHERMES_ENABLE_TEST_SUITE=OFF",
        f"-DHERMES_ENABLE_ADDRESS_SANITIZER={'ON' if args.asan else 'OFF'}",
    ]

    host_tools_dir = None
    target = args.target

    if target in APPLE_TARGETS:
        if sys.platform != "darwin":
            sys.exit("Apple targets require macOS with Xcode")
        sdk, _sys_name, archs, min_os, triple_opt, jit_mode, extra = APPLE_TARGETS[target]
        if args.debugger or (args.lean and not args.lean_with_jit):
            jit_mode = 0
        xcrun_sdk = "macosx" if sdk == "catalyst" else sdk
        sdk_path = subprocess.check_output(
            ["xcrun", "--sdk", xcrun_sdk, "--show-sdk-path"], text=True
        ).strip()
        is_host_mac = (sdk == "macosx")
        if not is_host_mac or args.debugger or args.lean:
            host_tools_dir = build_host_tools(src, cache_root, args.jobs)
            common_flags.append(f"-DIMPORT_HOST_COMPILERS={host_tools_dir / 'ImportHostCompilers.cmake'}")

        clang_extra = ""
        if triple_opt:
            clang_extra = f"-target {triple_opt}"
            if sdk == "catalyst":
                clang_extra += f" -isystem {sdk_path}/System/iOSSupport/usr/include"

        cmake_cache = build_dir / "CMakeCache.txt"
        if cmake_cache.is_file() and (
            "CMAKE_SYSTEM_NAME:UNINITIALIZED=" in cmake_cache.read_text(errors="ignore")
            or "CMAKE_OSX_SYSROOT:PATH=macosx" in cmake_cache.read_text(errors="ignore")
        ):
            shutil.rmtree(build_dir, ignore_errors=True)

        cfg_cmd = [
            "cmake", "-S", kit_cmake_dir, "-B", build_dir, *cmake_generator(),
            "-DCMAKE_MACOSX_BUNDLE=OFF",
            "-DCMAKE_C_COMPILER=/usr/bin/clang",
            "-DCMAKE_CXX_COMPILER=/usr/bin/clang++",
            f"-DHERMES_APPLE_SYSROOT_PATH={sdk_path}",
            f"-DHERMES_APPLE_TARGET_PLATFORM={sdk_path}",
            f"-DCMAKE_OSX_SYSROOT={sdk_path}",
            f"-DCMAKE_OSX_ARCHITECTURES={archs}",
            f"-DCMAKE_OSX_DEPLOYMENT_TARGET={min_os if is_host_mac else ''}",
            f"-DHERMESVM_ALLOW_JIT={jit_mode}",
            *([f"-DCMAKE_C_FLAGS={clang_extra}", f"-DCMAKE_CXX_FLAGS={clang_extra}"] if clang_extra else []),
            *common_flags,
            *extra,
        ]
    elif target.startswith("android-"):
        abi = target.removeprefix("android-")
        ndk = discover_android_ndk()
        if not ndk:
            sys.exit("Set ANDROID_NDK_HOME (no Android NDK found)")
        host_tools_dir = build_host_tools(src, cache_root, args.jobs)
        jit_mode = 0 if (args.debugger or (args.lean and not args.lean_with_jit)) else (1 if abi in ("arm64-v8a", "x86_64") else 0)
        cfg_cmd = [
            "cmake", "-S", kit_cmake_dir, "-B", build_dir, *cmake_generator(),
            f"-DCMAKE_TOOLCHAIN_FILE={ndk}/build/cmake/android.toolchain.cmake",
            f"-DANDROID_ABI={abi}",
            "-DANDROID_PLATFORM=android-33",
            "-DANDROID_STL=c++_shared",
            # HERMES_IS_ANDROID=OFF + HERMES_UNICODE_LITE=ON avoids fbjni & Java Unicode completely!
            "-DHERMES_IS_ANDROID=OFF",
            "-DHERMES_IS_MOBILE_BUILD=ON",
            "-DHERMES_UNICODE_LITE=ON",
            f"-DHERMESVM_ALLOW_JIT={jit_mode}",
            f"-DIMPORT_HOST_COMPILERS={host_tools_dir / 'ImportHostCompilers.cmake'}",
            *common_flags,
        ]
    elif target in ("linux-x86_64", "linux-arm64"):
        cc = os.environ.get("CC") or shutil.which("clang") or shutil.which("gcc") or "cc"
        cxx = os.environ.get("CXX") or shutil.which("clang++") or shutil.which("g++") or "c++"
        jit_mode = 0 if (args.debugger or (args.lean and not args.lean_with_jit)) else 1
        if args.lean or args.debugger:
            cand_host = cache_root / f"build-kit-{target}"
            if (cand_host / "ImportHostCompilers.cmake").is_file():
                host_tools_dir = cand_host
                common_flags.append(f"-DIMPORT_HOST_COMPILERS={cand_host / 'ImportHostCompilers.cmake'}")
        cfg_cmd = [
            "cmake", "-S", kit_cmake_dir, "-B", build_dir, *cmake_generator(),
            f"-DCMAKE_C_COMPILER={cc}",
            f"-DCMAKE_CXX_COMPILER={cxx}",
            "-DHERMES_UNICODE_LITE=ON",
            f"-DHERMESVM_ALLOW_JIT={jit_mode}",
            *common_flags,
        ]
    elif target in ("windows-x86_64", "windows-arm64"):
        jit_mode = 0 if (args.debugger or (args.lean and not args.lean_with_jit)) else (1 if target.endswith("arm64") else 0)
        if args.lean or args.debugger:
            cand_host = cache_root / f"build-kit-{target}"
            if (cand_host / "ImportHostCompilers.cmake").is_file():
                host_tools_dir = cand_host
                common_flags.append(
                    f"-DIMPORT_HOST_COMPILERS={(cand_host / 'ImportHostCompilers.cmake').as_posix()}"
                )
        cmake_cache = build_dir / "CMakeCache.txt"
        if cmake_cache.is_file() and "MultiThreadedDLL" in cmake_cache.read_text(errors="ignore"):
            shutil.rmtree(build_dir, ignore_errors=True)
        gen = cmake_generator()
        arch_flags = [] if gen else ["-A", "ARM64" if target.endswith("arm64") else "x64"]
        cfg_cmd = [
            "cmake", "-S", kit_cmake_dir.as_posix(), "-B", build_dir.as_posix(), *gen, *arch_flags,
            # Match MoonBit native backend's static CRT (`libcmt.lib` / `/MT`) on Windows
            # so single-file `.exe` runners have zero VC++ Redistributable DLL dependency!
            "-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded",
            "-DHERMES_UNICODE_LITE=ON",
            f"-DHERMESVM_ALLOW_JIT={jit_mode}",
            *common_flags,
        ]
    else:
        sys.exit(f"unknown target: {target!r}")

    run(cfg_cmd)
    build_targets = ["hermes-kit-probe"]
    if host_tools_dir is None:
        build_targets.extend(["hermesc", "shermes"])
    run(["cmake", "--build", build_dir, "--target", *build_targets, "-j", str(args.jobs)])

    out_bin = out_dir / "bin"
    out_bin.mkdir(parents=True, exist_ok=True)
    bin_dirs = [host_tools_dir / "bin"] if host_tools_dir else [build_dir / "bin", build_dir / "hermes" / "bin"]
    exe_ext = ".exe" if os.name == "nt" else ""
    for tool in ("hermesc", "shermes"):
        tname = tool + exe_ext
        for bd in bin_dirs:
            tp = bd / tname
            if tp.is_file():
                shutil.copy2(tp, out_bin / tname)
                break

    # Keep HermesRuntime's header copy + Static Hermes C headers in lockstep on host builds
    if host_tools_dir is None and sys.platform == "darwin":
        rt_hdr = repo_root / "HermesRuntime" / "hermes_kit_abi.h"
        if rt_hdr.parent.is_dir():
            shutil.copy2(kit_cmake_dir / "hermes_kit_abi.h", rt_hdr)
            rt_inc = repo_root / "HermesRuntime" / "include"
            if (out_dir / "include").is_dir():
                shutil.copytree(out_dir / "include", rt_inc, dirs_exist_ok=True)
                subprocess.call([sys.executable, str(repo_root / "scripts" / "prebuild.py"), "--sync-headers-only"], cwd=repo_root, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
                for vm_hdr in (rt_inc / "hermes" / "VM").glob("*.h"):
                    txt = vm_hdr.read_text(encoding="utf-8")
                    txt2 = (
                        txt.replace('#include "hermes/Support/', '#include "../Support/')
                           .replace('#include "hermes/VMLayouts/', '#include "../VMLayouts/')
                           .replace('#include "hermes/VM/', '#include "')
                    )
                    if txt2 != txt:
                        vm_hdr.write_text(txt2, encoding="utf-8")

    print(f"\nBuilt Hermes kit successfully: {out_dir}")


if __name__ == "__main__":
    main()
