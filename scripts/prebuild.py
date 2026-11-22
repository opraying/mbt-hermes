#!/usr/bin/env python3
"""hermes pre-build config script (moon.mod: "--moonbit-unstable-prebuild").

Discovers the prebuilt static `hermes-kit` for the selected target and emits
`link_configs` for `opraying/hermes/HermesRuntime` so downstream consumers
(`moon test`, `moon build`, `moon run`, `holt`) link automatically with zero
wrapper scripts or manual `-l` flags in `moon.pkg`.

Target resolution order:
  1. `HERMES_KIT_DIR` (explicit path to a `<target>/` kit directory containing `kit.json`)
  2. `HERMES_TARGET` (or `OBJC2_TARGET` on Apple / `android-<ANDROID_ABI>` on Android)
     resolved under `HERMES_KIT_ROOT` -> `<mbt-platforms>/deps/hermes-kit/<target>`
     -> `<repo>/_cache/hermes-kit/<target>` -> `~/.cache/mbt-hermes/kit/<target>`.
"""
import json
import os
import platform
import re
import sys

TARGET_ALIASES = {
    "macos": "macos-arm64" if platform.machine().lower() in ("arm64", "aarch64") else "macos-x86_64",
    "macosx": "macos-arm64" if platform.machine().lower() in ("arm64", "aarch64") else "macos-x86_64",
    "iphoneos": "ios",
    "iphonesimulator": "ios-sim",
    "xros": "visionos",
    "xrsimulator": "visionos-sim",
    "watchsimulator": "watchos-sim",
    "catalyst": "maccatalyst",
}


def log(msg):
    sys.stderr.write(f"hermes-prebuild: {msg}\n")


def emit(obj):
    sys.stdout.write(json.dumps(obj) + "\n")


def module_name(mod_path):
    try:
        with open(mod_path, encoding="utf-8") as f:
            for line in f:
                m = re.match(r'\s*name\s*=\s*"([^"]+)"', line)
                if m:
                    return m.group(1)
    except OSError:
        pass
    return "opraying/hermes"


def detect_target():
    raw = os.environ.get("HERMES_TARGET", "").strip()
    if not raw and os.environ.get("ANDROID_ABI"):
        raw = "android-" + os.environ["ANDROID_ABI"].strip()
    if not raw and os.environ.get("OBJC2_TARGET"):
        raw = os.environ["OBJC2_TARGET"].strip().lower()
    if not raw:
        mach = platform.machine().lower()
        arch = "arm64" if mach in ("arm64", "aarch64") else "x86_64"
        if sys.platform == "darwin":
            raw = f"macos-{arch}"
        elif sys.platform.startswith("linux"):
            raw = f"linux-{arch}"
        else:
            raw = sys.platform
    target = TARGET_ALIASES.get(raw, raw)
    if os.environ.get("HERMES_ASAN", "") == "1" and not target.endswith("-asan"):
        target += "-asan"
    return target


def find_kit_dir(repo_root, target):
    explicit = os.environ.get("HERMES_KIT_DIR", "").strip()
    if explicit:
        return os.path.abspath(os.path.expanduser(explicit))
    candidates = []
    kit_root = os.environ.get("HERMES_KIT_ROOT", "").strip()
    if kit_root:
        candidates.append(os.path.join(os.path.expanduser(kit_root), target))
    # Workspace-shared deps/hermes-kit/<target>
    candidates.append(
        os.path.abspath(os.path.join(repo_root, "..", "..", "mbt-platforms", "deps", "hermes-kit", target))
    )
    candidates.append(os.path.abspath(os.path.join(repo_root, "..", "deps", "hermes-kit", target)))
    # Universal fallback on macOS
    if target.startswith("macos-"):
        candidates.append(
            os.path.abspath(os.path.join(repo_root, "..", "..", "mbt-platforms", "deps", "hermes-kit", "macos-universal"))
        )
    candidates.append(os.path.join(repo_root, "_cache", "hermes-kit", target))
    candidates.append(os.path.expanduser(f"~/.cache/mbt-hermes/kit/{target}"))
    for cand in candidates:
        if os.path.isfile(os.path.join(cand, "kit.json")):
            return cand
    return None


def build_link_flags(kit_dir, manifest, target):
    parts = []
    is_apple = sys.platform == "darwin" and not target.startswith(("linux-", "android-"))
    if is_apple:
        parts.append("-Wl,-dead_strip")
    elif target.startswith(("linux-", "android-")) or sys.platform.startswith("linux"):
        parts.append("-Wl,--gc-sections")

    whole_rel = manifest.get("whole_archive")
    if whole_rel:
        whole_abs = os.path.join(kit_dir, whole_rel)
        if is_apple:
            parts.extend(["-Wl,-force_load," + whole_abs])
        else:
            parts.extend(["-Wl,--whole-archive", whole_abs, "-Wl,--no-whole-archive"])

    kit_abs = os.path.join(kit_dir, manifest["kit_archive"])
    parts.append(kit_abs)

    cxx = manifest.get("cxx_stdlib")
    if cxx:
        parts.append(cxx)

    for s in manifest.get("syslibs", []):
        parts.append(s)

    if os.environ.get("HERMES_ASAN", "") == "1" or target.endswith("-asan"):
        parts.append("-fsanitize=address")

    return " ".join(parts)


def main():
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    target = detect_target()
    if os.environ.get("MOON_BACKEND", "native") not in ("native", "llvm"):
        emit({"vars": {"HERMES_TARGET": target, "HERMES_KIT_INCLUDE": "."}})
        return

    mod = module_name(os.path.join(repo_root, "moon.mod"))
    kit_dir = find_kit_dir(repo_root, target)
    if not kit_dir or not os.path.isfile(os.path.join(kit_dir, "kit.json")):
        log(
            f"no prebuilt hermes-kit found for target={target!r} "
            f"(moon check still works; run `python3 scripts/build-kit.py --target {target}` before linking)"
        )
        emit({"vars": {"HERMES_TARGET": target, "HERMES_KIT_INCLUDE": "."}})
        return

    with open(os.path.join(kit_dir, "kit.json"), encoding="utf-8") as f:
        manifest = json.load(f)

    flags = build_link_flags(kit_dir, manifest, target)
    emit({
        "vars": {
            "HERMES_TARGET": target,
            "HERMES_KIT_DIR": kit_dir,
            "HERMES_KIT_INCLUDE": os.path.join(kit_dir, "include"),
        },
        "link_configs": [
            {
                "package": f"{mod}/HermesRuntime",
                "link_flags": flags,
            }
        ],
    })


if __name__ == "__main__":
    main()
