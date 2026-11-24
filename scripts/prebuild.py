#!/usr/bin/env python3
"""hermes pre-build config script (moon.mod: "--moonbit-unstable-prebuild").

Discovers the prebuilt static `hermes-kit` for the selected target and emits
`link_configs` for `opraying/hermes/HermesRuntime` so downstream consumers
(`moon test`, `moon build`, `moon run`) link automatically with zero
wrapper scripts or manual `-l` flags in `moon.pkg`.

Target resolution order:
  1. `HERMES_KIT_DIR` (explicit path to a `<target>/` kit directory containing `kit.json`)
  2. `HERMES_TARGET` (or `OBJC2_TARGET` on Apple / `android-<ANDROID_ABI>` on Android)
     resolved under `HERMES_KIT_ROOT` -> `<mbt-platforms>/deps/hermes-kit/<target>`
     -> `<repo>/_cache/hermes-kit/<target>` -> `~/.cache/mbt-hermes/kit/<target>`.
"""
import hashlib
import json
import os
import platform
import re
import subprocess
import sys
import tempfile

NON_HERMES_TARGETS = {"js", "web", "wasm", "wasm-gc", "none"}

TARGET_ALIASES = {
    "macos": "macos-arm64" if platform.machine().lower() in ("arm64", "aarch64") else "macos-x86_64",
    "macosx": "macos-arm64" if platform.machine().lower() in ("arm64", "aarch64") else "macos-x86_64",
    "ios-arm64": "ios",
    "iphoneos": "ios",
    "ios-sim-arm64": "ios-sim",
    "iphonesimulator": "ios-sim",
    "ios-simulator": "ios-sim",
    "visionos-arm64": "visionos",
    "xros": "visionos",
    "visionos-sim-arm64": "visionos-sim",
    "xrsimulator": "visionos-sim",
    "watchos-arm64": "watchos",
    "watchos-sim-arm64": "watchos-sim",
    "watchsimulator": "watchos-sim",
    "catalyst": "maccatalyst",
    "maccatalyst-arm64": "maccatalyst",
    "android-arm64": "android-arm64-v8a",
    "android-aarch64": "android-arm64-v8a",
    "linux-aarch64": "linux-arm64",
    "win32": "windows-x86_64",
    "windows": "windows-x86_64",
    "windows-aarch64": "windows-arm64",
}


def log(msg):
    if os.environ.get("HERMES_PREBUILD_VERBOSE") == "1":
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
    if not raw and os.environ.get("MBT_TARGET"):
        raw = os.environ["MBT_TARGET"].strip()
    if not raw and os.environ.get("ANDROID_ABI"):
        raw = "android-" + os.environ["ANDROID_ABI"].strip()
    if not raw and os.environ.get("LINUX_TARGET"):
        raw = os.environ["LINUX_TARGET"].strip()
    if not raw and os.environ.get("WIN32_TARGET"):
        raw = os.environ["WIN32_TARGET"].strip()
    if not raw and os.environ.get("OBJC2_TARGET"):
        raw = os.environ["OBJC2_TARGET"].strip().lower()
    if not raw:
        mach = platform.machine().lower()
        arch = "arm64" if mach in ("arm64", "aarch64") else "x86_64"
        if sys.platform == "darwin":
            raw = f"macos-{arch}"
        elif sys.platform.startswith("linux"):
            raw = f"linux-{arch}"
        elif sys.platform == "win32":
            raw = f"windows-{arch}"
        else:
            raw = sys.platform
    low = raw.lower()
    if low in NON_HERMES_TARGETS:
        return low
    has_dbg = low.endswith("-dbg")
    has_lean = (not has_dbg) and low.endswith("-lean")
    base_low = low[:-4] if has_dbg else (low[:-5] if has_lean else low)
    raw_base = raw[:-4] if has_dbg else (raw[:-5] if has_lean else raw)
    target = TARGET_ALIASES.get(base_low, raw_base)
    if (has_dbg or os.environ.get("HERMES_DEBUGGER", "") == "1") and not target.endswith("-dbg"):
        target += "-dbg"
    elif (has_lean or os.environ.get("HERMES_LEAN", "") == "1") and not target.endswith("-lean"):
        target += "-lean"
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
    # Walk upward from os.getcwd() so `local-registry` installs resolve workspace kits
    cur = os.path.abspath(os.getcwd())
    for _ in range(8):
        candidates.append(os.path.join(cur, "deps", "hermes-kit", target))
        candidates.append(os.path.join(cur, "mbt-platforms", "deps", "hermes-kit", target))
        if target.startswith("macos-"):
            candidates.append(os.path.join(cur, "deps", "hermes-kit", "macos-universal"))
            candidates.append(os.path.join(cur, "mbt-platforms", "deps", "hermes-kit", "macos-universal"))
        parent = os.path.dirname(cur)
        if parent == cur:
            break
        cur = parent
    candidates.append(os.path.join(repo_root, "_cache", "hermes-kit", target))
    candidates.append(os.path.expanduser(f"~/.cache/mbt-hermes/kit/{target}"))
    for cand in candidates:
        if os.path.isfile(os.path.join(cand, "kit.json")):
            return cand
    return None


NAPI_ELF_ANCHORS = (
    "hermes_napi_create_env",
    "napi_create_arraybuffer",
    "napi_async_init",
    "napi_create_async_work",
    "napi_create_bigint_int64",
    "napi_create_buffer",
    "napi_create_dataview",
    "napi_throw_error",
    "napi_create_external",
    "napi_create_function",
    "napi_create_object",
    "napi_create_promise",
    "napi_create_reference",
    "napi_open_handle_scope",
    "hermes_init_sh_unit",
    "napi_create_string_utf16",
    "napi_create_threadsafe_function",
    "napi_create_typedarray",
    "napi_type_tag_object",
    "napi_get_undefined",
    "napi_wrap",
)


def build_link_flags(kit_dir, manifest, target):
    parts = []
    kit_rel = manifest.get("kit_archive", "lib/libhermes-kit.a")
    is_msvc_lib = kit_rel.endswith(".lib")
    is_windows = target.startswith("windows-")
    is_apple = sys.platform == "darwin" and not target.startswith(("linux-", "android-")) and not is_windows

    if is_msvc_lib:
        whole_rel = manifest.get("whole_archive")
        if whole_rel:
            w_abs = os.path.join(kit_dir, whole_rel).replace("\\", "/")
            parts.append(f'"{w_abs}"' if " " in w_abs else w_abs)
        k_abs = os.path.join(kit_dir, kit_rel).replace("\\", "/")
        parts.append(f'"{k_abs}"' if " " in k_abs else k_abs)
        parts.extend(manifest.get("syslibs", []))
        return " ".join(parts)

    if is_apple:
        parts.extend(["-Wl,-dead_strip", "-Wl,-no_warn_duplicate_libraries"])
        if os.environ.get("HERMES_EXPORT_ALL") == "1":
            parts.append("-Wl,-export_dynamic")
        else:
            parts.extend([
                "-Wl,-exported_symbol,_napi_*",
                "-Wl,-exported_symbol,_node_api_*",
                "-Wl,-exported_symbol,_hermes_*",
            ])
    elif is_windows:
        parts.extend(["-Wl,--gc-sections", "-Wl,--export-all-symbols"])
    elif target.startswith(("linux-", "android-")) or sys.platform.startswith("linux"):
        parts.append("-Wl,--gc-sections")
        if os.environ.get("HERMES_EXPORT_ALL") == "1":
            parts.append("-Wl,--export-dynamic")
        else:
            anchor_so = os.path.join(kit_dir, "lib", "libhermesNapiExports.so")
            dyn_syms = os.path.join(kit_dir, "lib", "napi-exports.syms")
            moon_cc = os.environ.get("MOON_CC", "")
            ldflags = os.environ.get("LDFLAGS", "")
            use_lld_anchor = (
                target.startswith("android-")
                or not sys.platform.startswith("linux")
                or ("zig" in moon_cc.lower() or "linux-cc" in moon_cc.lower())
                or "-fuse-ld=lld" in ldflags
            )
            if use_lld_anchor and os.path.isfile(anchor_so):
                w_so = anchor_so.replace("\\", "/")
                parts.extend([
                    "-Wl,--as-needed",
                    f'"{w_so}"' if " " in w_so else w_so,
                    "-Wl,--no-as-needed",
                ])
            elif os.path.isfile(dyn_syms):
                w_ds = dyn_syms.replace("\\", "/")
                parts.append(f'-Wl,--dynamic-list="{w_ds}"' if " " in w_ds else f"-Wl,--dynamic-list={w_ds}")
            else:
                parts.append("-Wl,--export-dynamic")

    whole_rel = manifest.get("whole_archive")
    if whole_rel:
        whole_abs = os.path.join(kit_dir, whole_rel)
        if is_apple:
            parts.extend(["-Wl,-force_load," + whole_abs])
        else:
            # Avoid `--whole-archive` on ELF because `moon` repeats `link_configs`
            # on `blackbox_test` / diamond edges, which triggers `ld.lld` duplicate
            # symbol errors. `-Wl,-u,<sym>` pulls every N-API TU once and exports it.
            for sym in NAPI_ELF_ANCHORS:
                parts.append(f"-Wl,-u,{sym}")
            parts.append(whole_abs)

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


def quote_if_needed(p):
    norm = p.replace("\\", "/")
    return f'"{norm}"' if " " in norm else norm


def find_shermes_bin(kit_dir):
    exe_name = "shermes.exe" if os.name == "nt" else "shermes"
    for cand in (
        os.path.join(kit_dir, "bin", exe_name),
        os.path.join(kit_dir, "bin", "shermes"),
        os.path.join(kit_dir, "bin", "shermes.exe"),
    ):
        if os.path.isfile(cand):
            return cand
    return ""


def build_shunit_cc_flags(kit_inc, rt_inc, is_msvc_lib):
    base = f"-O2 -DNDEBUG -I{quote_if_needed(kit_inc)} -I{quote_if_needed(rt_inc)}"
    if is_msvc_lib:
        return base
    return f"{base} -Wno-unused-variable -Wno-unused-label -Wno-unused-function"


def shunit_anchor_flag(unit_name, target, is_msvc_lib):
    sym = f"mbt_hermes_shunit_anchor_{unit_name}"
    if is_msvc_lib:
        return f"/INCLUDE:{sym}"
    is_apple = (
        sys.platform == "darwin"
        and not target.startswith(("linux-", "android-", "windows-"))
    )
    return f"-Wl,-u,_{sym}" if is_apple else f"-Wl,-u,{sym}"


def scan_pkg_shunits(pkg_dir):
    pkg_file = os.path.join(pkg_dir, "moon.pkg")
    if not os.path.isfile(pkg_file):
        return []
    try:
        pkg_text = open(pkg_file, encoding="utf-8").read()
    except OSError:
        return []
    if "native-stub" not in pkg_text:
        return []
    found = []
    for c_rel in re.findall(r'"([^"]+\.c)"', pkg_text):
        c_path = os.path.join(pkg_dir, c_rel)
        if not os.path.isfile(c_path):
            continue
        try:
            c_text = open(c_path, encoding="utf-8").read()
        except OSError:
            continue
        for u in re.findall(
            r"^\s*MBT_HERMES_EXPORT_SH_UNIT\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)",
            c_text,
            flags=re.M,
        ):
            if u not in found:
                found.append(u)
    return found


SKIP_SCAN_DIRS = {
    ".git", ".mooncakes", ".direnv", "_build", "_cache", "_release",
    "node_modules", "deps", "target",
}


def walk_workspace_shunits(root_dir, skip_repo_root, max_depth=5):
    units = []
    skip_abs = os.path.abspath(skip_repo_root)

    def visit(d, depth):
        if depth > max_depth:
            return
        d_abs = os.path.abspath(d)
        if d_abs == skip_abs:
            return
        for u in scan_pkg_shunits(d_abs):
            if u not in units:
                units.append(u)
        try:
            entries = sorted(os.listdir(d_abs))
        except OSError:
            return
        for name in entries:
            if name in SKIP_SCAN_DIRS or name.startswith("."):
                continue
            sub = os.path.join(d_abs, name)
            if os.path.isdir(sub):
                visit(sub, depth + 1)

    if os.path.isdir(root_dir):
        visit(root_dir, 0)
    return units


def discover_consumer_shunits(repo_root):
    units = []
    env_units = os.environ.get("HERMES_SH_UNITS", "").strip()
    if env_units:
        for u in re.split(r"[,\s]+", env_units):
            if re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", u) and u not in units:
                units.append(u)
    norm_repo = os.path.abspath(repo_root).replace("\\", "/")
    mc_idx = norm_repo.rfind("/.mooncakes/")
    if mc_idx > 0:
        consumer_root = os.path.abspath(repo_root)[:mc_idx]
        for u in walk_workspace_shunits(consumer_root, repo_root):
            if u not in units:
                units.append(u)
    cur = os.path.dirname(os.path.abspath(repo_root))
    for _ in range(12):
        if os.path.isfile(os.path.join(cur, "moon.work")):
            for u in walk_workspace_shunits(cur, repo_root):
                if u not in units:
                    units.append(u)
            break
        parent = os.path.dirname(cur)
        if parent == cur:
            break
        cur = parent
    real_repo = os.path.realpath(os.path.abspath(repo_root))
    build_dir = os.environ.get("MOON_BUILD_DIR", "").replace("\\", "/")
    build_idx = build_dir.find("/_build/")
    probe_dirs = [os.getcwd(), os.environ.get("PWD", "")]
    if build_idx > 0:
        probe_dirs.append(build_dir[:build_idx])
    seen_dirs = {real_repo}
    for raw_dir in probe_dirs:
        if not raw_dir:
            continue
        abs_dir = os.path.abspath(raw_dir)
        real_dir = os.path.realpath(abs_dir)
        if real_dir in seen_dirs:
            continue
        seen_dirs.add(real_dir)
        if os.path.isfile(os.path.join(abs_dir, "moon.mod")) or os.path.isfile(
            os.path.join(abs_dir, "moon.work")
        ):
            for u in walk_workspace_shunits(abs_dir, repo_root):
                if u not in units:
                    units.append(u)
    return sorted(units)


def archive_static_lib(tmp_lib, tmp_obj, target):
    moon_ar = os.environ.get("MOON_AR", "").strip()
    cands = []
    if moon_ar:
        cands.append([moon_ar, "rcs", tmp_lib, tmp_obj])
    is_cross_elf_on_darwin = sys.platform == "darwin" and target.startswith(("linux-", "android-"))
    if is_cross_elf_on_darwin:
        cands.append(["llvm-ar", "rcs", tmp_lib, tmp_obj])
        cands.append(["zig", "ar", "rcs", tmp_lib, tmp_obj])
    if sys.platform == "darwin":
        cands.append(["/usr/bin/ar", "rcs", tmp_lib, tmp_obj])
    cands.append(["ar", "rcs", tmp_lib, tmp_obj])
    if not is_cross_elf_on_darwin:
        cands.append(["llvm-ar", "rcs", tmp_lib, tmp_obj])
        cands.append(["zig", "ar", "rcs", tmp_lib, tmp_obj])
    for cmd in cands:
        try:
            try:
                os.unlink(tmp_lib)
            except OSError:
                pass
            subprocess.run(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=True)
            if os.path.isfile(tmp_lib):
                return True
        except Exception:
            continue
    return False


def build_weak_shunit_fallback_lib(target, units, is_msvc_lib):
    if not units:
        return ""
    moon_cc = os.environ.get("MOON_CC", "").strip()
    moon_ar = os.environ.get("MOON_AR", "").strip()
    sig = json.dumps(
        {"v": 2, "target": target, "units": units, "msvc": is_msvc_lib, "cc": moon_cc, "ar": moon_ar},
        sort_keys=True,
    )
    digest = hashlib.sha256(sig.encode("utf-8")).hexdigest()[:16]
    cache_dir = os.path.join(tempfile.gettempdir(), "mbt-hermes-shunit-anchors")
    os.makedirs(cache_dir, exist_ok=True)
    out_path = (
        os.path.join(cache_dir, f"weak-{target}-{digest}.obj")
        if is_msvc_lib
        else os.path.join(cache_dir, f"libweak-{target}-{digest}.a")
    )
    if os.path.isfile(out_path):
        return out_path
    pid_tag = f"{os.getpid()}"
    c_path = os.path.join(cache_dir, f"weak-{target}-{digest}-{pid_tag}.c")
    tmp_obj = os.path.join(
        cache_dir, f"weak-{target}-{digest}-{pid_tag}{'.obj' if is_msvc_lib else '.o'}"
    )
    lines = []
    if is_msvc_lib:
        for u in units:
            sym = f"mbt_hermes_shunit_anchor_{u}"
            fb = f"mbt_hermes_shunit_fallback_{u}"
            lines.append(f'int {fb} = 0;\n#pragma comment(linker, "/alternatename:{sym}={fb}")\n')
    else:
        for u in units:
            lines.append(f'__attribute__((weak, visibility("hidden"))) int mbt_hermes_shunit_anchor_{u} = 0;\n')
    open(c_path, "w", encoding="utf-8").write("".join(lines))
    try:
        if is_msvc_lib:
            cc = moon_cc or "cl.exe"
            subprocess.run([cc, "/nologo", "/c", c_path, f"/Fo{tmp_obj}"], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=True)
            os.replace(tmp_obj, out_path)
        else:
            cc = moon_cc or ("/usr/bin/clang" if sys.platform == "darwin" else "cc")
            subprocess.run([cc, "-O2", "-c", c_path, "-o", tmp_obj], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=True)
            tmp_lib = os.path.join(cache_dir, f"libweak-{target}-{digest}-{pid_tag}.a")
            if not archive_static_lib(tmp_lib, tmp_obj, target):
                for p in (tmp_lib, tmp_obj, c_path):
                    try:
                        os.unlink(p)
                    except OSError:
                        pass
                return ""
            os.replace(tmp_lib, out_path)
            try:
                os.unlink(tmp_obj)
            except OSError:
                pass
    except Exception:
        for p in (tmp_obj, c_path):
            try:
                os.unlink(p)
            except OSError:
                pass
        return ""
    try:
        os.unlink(c_path)
    except OSError:
        pass
    return out_path if os.path.isfile(out_path) else ""


def main():
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    rt_inc = os.path.join(repo_root, "HermesRuntime", "include")
    target = detect_target()
    if os.environ.get("MOON_BACKEND", "native") not in ("native", "llvm") or target in NON_HERMES_TARGETS:
        emit({
            "vars": {
                "HERMES_TARGET": target,
                "HERMES_KIT_INCLUDE": ".",
                "HERMES_RUNTIME_INCLUDE": rt_inc,
                "HERMES_SHERMES_BIN": "",
                "HERMES_SHUNIT_CC_FLAGS": "",
            }
        })
        return

    mod = module_name(os.path.join(repo_root, "moon.mod"))
    resolved_target = target
    kit_dir = find_kit_dir(repo_root, resolved_target)
    if (
        (not kit_dir or not os.path.isfile(os.path.join(kit_dir, "kit.json")))
        and resolved_target.endswith("-lean")
        and os.environ.get("HERMES_LEAN_STRICT") != "1"
    ):
        base_target = resolved_target[:-5]
        fb_dir = find_kit_dir(repo_root, base_target)
        if fb_dir and os.path.isfile(os.path.join(fb_dir, "kit.json")):
            log(f"lean slice {resolved_target!r} not prebuilt yet; falling back to {base_target!r}")
            resolved_target = base_target
            kit_dir = fb_dir
    if not kit_dir or not os.path.isfile(os.path.join(kit_dir, "kit.json")):
        log(
            f"no prebuilt hermes-kit found for target={target!r} "
            f"(moon check still works; run `python3 scripts/build-kit.py --target {target}` before linking)"
        )
        emit({
            "vars": {
                "HERMES_TARGET": target,
                "HERMES_KIT_INCLUDE": ".",
                "HERMES_RUNTIME_INCLUDE": rt_inc,
                "HERMES_SHERMES_BIN": "",
                "HERMES_SHUNIT_CC_FLAGS": build_shunit_cc_flags(rt_inc, rt_inc, target.startswith("windows-")),
            }
        })
        return

    with open(os.path.join(kit_dir, "kit.json"), encoding="utf-8") as f:
        manifest = json.load(f)

    flags = build_link_flags(kit_dir, manifest, resolved_target)
    kit_inc = os.path.join(kit_dir, "include")
    is_msvc_lib = (manifest.get("kit_archive") or "").endswith(".lib")

    consumer_units = discover_consumer_shunits(repo_root)
    if consumer_units:
        extra_anchors = [shunit_anchor_flag(u, resolved_target, is_msvc_lib) for u in consumer_units]
        weak_lib = build_weak_shunit_fallback_lib(resolved_target, consumer_units, is_msvc_lib)
        flags = flags + " " + " ".join(extra_anchors)
        if weak_lib:
            flags = flags + " " + quote_if_needed(weak_lib)

    link_configs = [
        {
            "package": f"{mod}/HermesRuntime",
            "link_flags": flags,
        }
    ]
    aot_dir = os.path.join(repo_root, "examples", "shermes_aot")
    aot_units = scan_pkg_shunits(aot_dir)
    if aot_units:
        link_configs.append({
            "package": f"{mod}/examples/shermes_aot",
            "link_flags": " ".join(shunit_anchor_flag(u, resolved_target, is_msvc_lib) for u in aot_units),
        })

    emit({
        "vars": {
            "HERMES_TARGET": resolved_target,
            "HERMES_KIT_DIR": kit_dir,
            "HERMES_KIT_INCLUDE": kit_inc,
            "HERMES_RUNTIME_INCLUDE": rt_inc,
            "HERMES_SHERMES_BIN": find_shermes_bin(kit_dir),
            "HERMES_SHUNIT_CC_FLAGS": build_shunit_cc_flags(kit_inc, rt_inc, is_msvc_lib),
        },
        "link_configs": link_configs,
    })


if __name__ == "__main__":
    main()
