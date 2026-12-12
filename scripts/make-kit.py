#!/usr/bin/env python3
"""CMake RULE_LAUNCH_LINK interceptor that cuts a portable `hermes-kit`.

Adapted from tmikov/hermes-node `utils/make-kit.py`:
  1. Intercepts CMake's exact link command for `hermes-kit-probe`.
  2. Merges all static `.a` archives via `libtool -static` (macOS/Apple) or
     `ar -M` (Linux/Android) instead of `ld -r`, preserving function-section /
     `MH_SUBSECTIONS_VIA_SYMBOLS` atoms so `-Wl,-dead_strip` / `--gc-sections`
     strips unused Hermes code in downstream MoonBit executables.
  3. Keeps the `-force_load` / `--whole-archive` archive (`libhermesNapi.a`)
     separate so whole-archive applies only to NAPI exports.
  4. Verifies every architecture slice has non-zero symbols (`nm`), catching
     silent empty `lipo`/`libtool` slices early.
  5. Writes `kit.json` consumed by `mbt-hermes/scripts/prebuild.mbtx`.
"""
import argparse
import json
import os
import re
import shlex
import shutil
import subprocess
import sys

FORCE_PRE = ("-force_load", "-Wl,--whole-archive")
FORCE_POST = ("-Wl,--no-whole-archive",)
SHARED_LIB_RE = re.compile(r"\.(so|dylib|tbd)(\.\d+)*$")
LINKABLE_LIB_RE = re.compile(r"^lib(.+)\.(so|dylib|tbd)$")
MRI_SAFE_RE = re.compile(r"^[A-Za-z0-9_./+$:\\-]+$")


def as_link_flags(arg):
    if not os.path.isabs(arg):
        return None
    m = LINKABLE_LIB_RE.match(os.path.basename(arg))
    if not m:
        return None
    return ["-L" + os.path.dirname(arg), "-l" + m.group(1)]


def mri_path(path):
    for cand in (os.path.relpath(path), path):
        if MRI_SAFE_RE.match(cand):
            return cand
    sys.exit(f"make-kit: path unsafe for GNU ar MRI script: {path!r}")


def find_elf_tool(driver_path, tool_names):
    drv_dir = os.path.dirname(os.path.abspath(driver_path)) if driver_path else ""
    for name in tool_names:
        cand = os.path.join(drv_dir, name)
        if drv_dir and os.path.isfile(cand) and os.access(cand, os.X_OK):
            return cand
    for name in tool_names:
        found = shutil.which(name)
        if found:
            return found
    return tool_names[-1]


def merge_archives(archives, out_path, is_macho, is_msvc, driver_path):
    if os.path.exists(out_path):
        os.remove(out_path)
    if is_msvc:
        drv_dir = os.path.dirname(os.path.abspath(driver_path)) if driver_path else ""
        cand_lib = os.path.join(drv_dir, "lib.exe")
        lib_bin = cand_lib if os.path.isfile(cand_lib) else (shutil.which("lib.exe") or shutil.which("llvm-lib") or "lib.exe")
        subprocess.check_call([lib_bin, "/NOLOGO", f"/OUT:{out_path}"] + archives)
    elif is_macho:
        subprocess.check_call(["/usr/bin/libtool", "-static", "-o", out_path] + archives)
    else:
        script = f"create {mri_path(out_path)}\n"
        for a in archives:
            script += f"addlib {mri_path(a)}\n"
        script += "save\nend\n"
        ar_bin = os.environ.get("AR") or find_elf_tool(driver_path, ("llvm-ar", "ar"))
        subprocess.run([ar_bin, "-M"], input=script, text=True, check=True)


def verify_symbols(archive_path, archs, is_macho, is_msvc, driver_path):
    if is_msvc:
        if not os.path.isfile(archive_path) or os.path.getsize(archive_path) < 32768:
            sys.exit(f"make-kit: MSVC archive {archive_path} is missing or unexpectedly small!")
        return
    if is_macho:
        nm_bin = "/usr/bin/nm"
        if archs:
            for arch in archs:
                out = subprocess.check_output([nm_bin, "-arch", arch, archive_path], stderr=subprocess.DEVNULL)
                if len(out.splitlines()) < 50:
                    sys.exit(f"make-kit: slice {arch} in {archive_path} is empty or truncated!")
            return
    else:
        nm_bin = find_elf_tool(driver_path, ("llvm-nm", "nm"))
    out = subprocess.check_output([nm_bin, archive_path], stderr=subprocess.DEVNULL)
    if len(out.splitlines()) < 50:
        sys.exit(f"make-kit: archive {archive_path} has unexpectedly few symbols!")


def parse_bytecode_version(hermes_src):
    hdr = os.path.join(hermes_src, "include/hermes/BCGen/HBC/BytecodeVersion.h")
    if os.path.isfile(hdr):
        m = re.search(r"BYTECODE_VERSION\s*=\s*(\d+)", open(hdr, encoding="utf-8").read())
        if m:
            return int(m.group(1))
    return 0


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--kit-dir", required=True)
    p.add_argument("--target-name", required=True)
    p.add_argument("--hermes-commit", required=True)
    p.add_argument("--jit-mode", required=True)
    p.add_argument("--abi-header", required=True)
    p.add_argument("--hermes-src", required=True)
    p.add_argument("--hermes-build", default="")
    opts, rest = p.parse_known_args()
    if rest and rest[0] == "--":
        rest = rest[1:]
    if not rest:
        sys.exit("make-kit: empty link command")

    # Unwrap CMake Windows `cmake.exe -E vs_link_exe ... -- link.exe ...`
    if "vs_link_exe" in rest and "--" in rest:
        rest = rest[rest.index("--") + 1:]

    driver_path = rest[0]
    raw_tokens = rest[1:]
    tokens = []
    for tok in raw_tokens:
        if tok.startswith("@") and os.path.isfile(tok[1:]):
            rsp_text = open(tok[1:], encoding="utf-8", errors="replace").read()
            tokens.extend(shlex.split(rsp_text, posix=(os.name != "nt")))
        else:
            tokens.append(tok)

    is_msvc = opts.target_name.startswith("windows-") and (
        os.name == "nt" or driver_path.lower().endswith(("link.exe", "lld-link", "lld-link.exe"))
    )
    is_macho = (
        sys.platform == "darwin"
        and not is_msvc
        and not opts.target_name.startswith(("android-", "linux-", "windows-"))
    )
    archives = []
    seen_archives = set()
    syslibs = []
    archs = []
    force_lib = None
    stamp = None

    i = 0
    while i < len(tokens):
        a = tokens[i]
        if a == "-o":
            stamp = tokens[i + 1]
            i += 2
            continue
        if a.upper().startswith(("/OUT:", "-OUT:")):
            stamp = a.split(":", 1)[1]
            i += 1
            continue
        if a.upper().startswith(("/WHOLEARCHIVE:", "-WHOLEARCHIVE:")):
            cand_w = a.split(":", 1)[1]
            if os.path.isfile(cand_w):
                force_lib = cand_w
            i += 1
            continue
        if a == "-arch" and i + 1 < len(tokens):
            archs.append(tokens[i + 1])
            i += 2
            continue
        if a in ("-framework", "-weak_framework") and i + 1 < len(tokens):
            pair = [a, tokens[i + 1]]
            syslibs.extend(pair)
            i += 2
            continue
        if a in FORCE_PRE:
            lib = tokens[i + 1]
            force_lib = lib
            i += 2
            if a == "-Wl,--whole-archive" and i < len(tokens) and tokens[i] in FORCE_POST:
                i += 1
            continue
        if a in FORCE_POST:
            i += 1
            continue
        if a.endswith((".o", ".obj", ".res", ".exp", ".def")):
            i += 1
            continue
        if is_msvc and a.startswith(("/", "-")):
            i += 1
            continue
        if a.endswith(".a") or (is_msvc and a.lower().endswith(".lib")):
            if is_msvc and a.lower().endswith(".lib") and not os.path.isfile(a):
                if a not in syslibs:
                    syslibs.append(a)
                i += 1
                continue
            if is_msvc and os.path.basename(a).lower() == "hermesnapi.lib":
                force_lib = a
                i += 1
                continue
            if a != force_lib and a not in seen_archives:
                seen_archives.add(a)
                archives.append(a)
            i += 1
            continue
        if a.startswith("-l") or a == "-pthread":
            if a not in syslibs:
                syslibs.append(a)
            i += 1
            continue
        if SHARED_LIB_RE.search(os.path.basename(a)):
            flags = as_link_flags(a)
            if flags:
                for f in flags:
                    if f not in syslibs:
                        syslibs.append(f)
            else:
                syslibs.append(a)
            i += 1
            continue
        i += 1

    if force_lib and force_lib in archives:
        archives = [x for x in archives if x != force_lib]
    # `libhermesvm_a.a` / `libhermesvmlean_a.a` already bundle `hermesVMRuntime` + `LLVHSupport` + `dtoa`
    if any(
        os.path.basename(x) in ("libhermesvm_a.a", "hermesvm_a.lib", "libhermesvmlean_a.a", "hermesvmlean_a.lib")
        for x in archives
    ):
        archives = [
            x for x in archives
            if os.path.basename(x) not in ("libhermesVMRuntime.a", "hermesVMRuntime.lib")
        ]

    # On portable Linux (`almalinux:8` + `gcc-toolset-*`), merge `libstdc++_nonshared.a`
    # directly into `libhermes-kit.a` so symbols like `_ZSt28__throw_bad_array_new_lengthv`,
    # `std::__cxx11::basic_ostringstream`, and `_Sp_make_shared_tag::_S_eq` resolve statically
    # against stock RHEL 8 / AlmaLinux 8 `libstdc++.so.6` (`GLIBCXX_3.4.25`, `glibc 2.28`).
    if opts.target_name.startswith("linux-"):
        try:
            ns_out = subprocess.check_output(
                [driver_path, "-print-file-name=libstdc++_nonshared.a"],
                text=True,
                stderr=subprocess.DEVNULL,
            ).strip()
            if ns_out and os.path.isabs(ns_out) and os.path.isfile(ns_out) and ns_out not in seen_archives:
                seen_archives.add(ns_out)
                archives.append(ns_out)
        except Exception:
            pass

    kit_dir = os.path.abspath(opts.kit_dir)
    lib_dir = os.path.join(kit_dir, "lib")
    inc_dir = os.path.join(kit_dir, "include")
    napi_inc_dir = os.path.join(inc_dir, "hermes", "napi")
    os.makedirs(lib_dir, exist_ok=True)
    os.makedirs(napi_inc_dir, exist_ok=True)

    kit_lib_name = "hermes-kit.lib" if is_msvc else "libhermes-kit.a"
    merged_path = os.path.join(lib_dir, kit_lib_name)
    merge_archives(archives, merged_path, is_macho, is_msvc, driver_path)
    if not is_macho and not is_msvc and not opts.target_name.endswith("-asan"):
        cand_strip = os.path.join(os.path.dirname(driver_path), "llvm-strip")
        strip_bin = cand_strip if os.path.isfile(cand_strip) else shutil.which("llvm-strip") or shutil.which("strip")
        if strip_bin:
            subprocess.call([strip_bin, "--strip-debug", merged_path])
    verify_symbols(merged_path, sorted(set(archs)), is_macho, is_msvc, driver_path)

    force_name = None
    if force_lib:
        force_name = os.path.basename(force_lib)
        dst_force = os.path.join(lib_dir, force_name)
        shutil.copy2(force_lib, dst_force)
        if not is_macho and not is_msvc and not opts.target_name.endswith("-asan"):
            cand_strip = os.path.join(os.path.dirname(driver_path), "llvm-strip")
            strip_bin = cand_strip if os.path.isfile(cand_strip) else shutil.which("llvm-strip") or shutil.which("strip")
            if strip_bin:
                subprocess.call([strip_bin, "--strip-debug", dst_force])
        verify_symbols(dst_force, sorted(set(archs)), is_macho, is_msvc, driver_path)

        # Emit narrow ELF N-API dynamic-export artifacts (`napi-exports.syms` for GNU ld/lld
        # and zero-DT_NEEDED `libhermesNapiExports.so` for `zig cc` / Android NDK `ld.lld`)
        # so downstream Linux/Android binaries export `napi_*` / `node_api_*` / `hermes_*`
        # without `-Wl,--export-dynamic` pinning dead GTK4 / host wrapper symbols.
        if not is_macho and not is_msvc:
            with open(os.path.join(lib_dir, "napi-exports.syms"), "w", encoding="utf-8") as sf:
                sf.write("{\n  napi_*;\n  node_api_*;\n  hermes_*;\n};\n")
            nm_bin = find_elf_tool(driver_path, ("llvm-nm", "nm"))
            nm_lines = subprocess.check_output(
                [nm_bin, "-g", "--defined-only", dst_force], text=True, errors="replace"
            ).splitlines()
            napi_syms = sorted({
                ln.split()[-1]
                for ln in nm_lines
                if len(ln.split()) >= 3
                and ln.split()[-2] == "T"
                and ln.split()[-1].startswith(("napi_", "node_api_", "hermes_"))
            })
            if napi_syms:
                target_flags = []
                ti = 0
                while ti < len(tokens):
                    tk = tokens[ti]
                    if tk.startswith(("--target=", "--sysroot=", "--gcc-toolchain=")):
                        target_flags.append(tk)
                    elif tk in ("-target", "-isysroot") and ti + 1 < len(tokens):
                        target_flags.extend([tk, tokens[ti + 1]])
                        ti += 1
                    ti += 1
                anchor_src = "\n".join(f"extern void {s}(void);" for s in napi_syms)
                anchor_src += (
                    "\n__attribute__((used, visibility(\"hidden\")))\n"
                    "void __hermes_napi_exports_anchor(void) {\n"
                    + "\n".join(f"  {s}();" for s in napi_syms)
                    + "\n}\n"
                )
                anchor_so = os.path.join(lib_dir, "libhermesNapiExports.so")
                subprocess.run(
                    [
                        driver_path,
                        *target_flags,
                        "-x",
                        "c",
                        "-",
                        "-shared",
                        "-fPIC",
                        "-nostdlib",
                        "-Wl,-soname,libhermesNapiExports.so",
                        "-o",
                        anchor_so,
                    ],
                    input=anchor_src,
                    text=True,
                    check=True,
                )

    shutil.copy2(opts.abi_header, os.path.join(inc_dir, "hermes_kit_abi.h"))
    for hdr_dir in (
        os.path.join(opts.hermes_src, "include/hermes/napi"),
        os.path.join(opts.hermes_src, "API/napi"),
    ):
        if os.path.isdir(hdr_dir):
            for fn in os.listdir(hdr_dir):
                if fn.endswith(".h") and "internal" not in fn and "impl" not in fn:
                    shutil.copy2(os.path.join(hdr_dir, fn), os.path.join(napi_inc_dir, fn))

    # Bundle Static Hermes C headers so `shermes -emit-c` AOT units compile against <kit>/include
    for rel_hdr in (
        "hermes/VM/static_h.h",
        "hermes/VM/sh_config.h",
        "hermes/VM/sh_legacy_value.h",
        "hermes/VM/sh_mirror.h",
        "hermes/VM/sh_runtime.h",
        "hermes/VM/sh_segment_info.h",
        "hermes/VM/sh_small_hermes_value.h",
        "hermes/VM/sh_stack_frame.h",
        "hermes/VM/SHRuntimeHermesValueFields.def",
        "hermes/Support/sh_tryfast_fp_cvt.h",
        "hermes/VMLayouts/sh_stack_frame_layout.h",
    ):
        src_hdr = os.path.join(opts.hermes_src, "include", rel_hdr)
        if os.path.isfile(src_hdr):
            dst_hdr = os.path.join(inc_dir, rel_hdr)
            os.makedirs(os.path.dirname(dst_hdr), exist_ok=True)
            shutil.copy2(src_hdr, dst_hdr)

    if opts.hermes_build:
        vm_cfg = os.path.join(opts.hermes_build, "lib", "config", "libhermesvm-config.h")
        if os.path.isfile(vm_cfg):
            shutil.copy2(vm_cfg, os.path.join(inc_dir, "libhermesvm-config.h"))

    manifest = {
        "schema": 1,
        "target": opts.target_name,
        "hermes_commit": opts.hermes_commit,
        "bytecode_version": parse_bytecode_version(opts.hermes_src),
        "jit_mode": int(opts.jit_mode) if opts.jit_mode.isdigit() else 0,
        "lean": opts.target_name.endswith("-lean"),
        "debugger": opts.target_name.endswith("-dbg"),
        "archs": sorted(set(archs)),
        "kit_archive": f"lib/{kit_lib_name}",
        "whole_archive": f"lib/{force_name}" if force_name else None,
        "cxx_stdlib": "" if is_msvc else ("-lc++" if (sys.platform == "darwin" or "android" in opts.target_name) else "-lstdc++"),
        "syslibs": syslibs,
    }
    with open(os.path.join(kit_dir, "kit.json"), "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=2)
        f.write("\n")

    if stamp:
        os.makedirs(os.path.dirname(os.path.abspath(stamp)), exist_ok=True)
        open(stamp, "wb").close()
    print(f"make-kit: cut {opts.target_name} -> {kit_dir} ({len(archives)} archives merged)")


if __name__ == "__main__":
    main()
