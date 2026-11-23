// hermes pre-build config script (moon.mod: "--moonbit-unstable-prebuild").
//
// Honors unified `MBT_TARGET` (plus `HERMES_TARGET` override and legacy per-OS
// vars) and performs a 100% silent no-op on `js` / non-Hermes / unbuilt targets
// so a single consumer `moon.mod` depending on all `opraying/*` modules coexists
// cleanly across every target.
import fs from "node:fs";
import os from "node:os";
import path from "node:path";
import { fileURLToPath } from "node:url";

const NON_HERMES_TARGETS = new Set(["js", "web", "wasm", "wasm-gc", "none"]);

const NAPI_ANCHORS = [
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
];

function hostArch() {
  const a = os.arch();
  return a === "arm64" || a === "aarch64" ? "arm64" : "x86_64";
}

const TARGET_ALIASES = {
  macos: `macos-${hostArch()}`,
  macosx: `macos-${hostArch()}`,
  "ios-arm64": "ios",
  iphoneos: "ios",
  "ios-sim-arm64": "ios-sim",
  iphonesimulator: "ios-sim",
  "ios-simulator": "ios-sim",
  "visionos-arm64": "visionos",
  xros: "visionos",
  "visionos-sim-arm64": "visionos-sim",
  xrsimulator: "visionos-sim",
  "watchos-arm64": "watchos",
  "watchos-sim-arm64": "watchos-sim",
  watchsimulator: "watchos-sim",
  catalyst: "maccatalyst",
  "maccatalyst-arm64": "maccatalyst",
  "linux-aarch64": "linux-arm64",
  win32: "windows-x86_64",
  windows: "windows-x86_64",
  "windows-aarch64": "windows-arm64",
};

function emit(obj) {
  process.stdout.write(JSON.stringify(obj) + "\n");
}

function logVerbose(msg) {
  if (process.env.HERMES_PREBUILD_VERBOSE === "1") {
    process.stderr.write(`hermes-prebuild: ${msg}\n`);
  }
}

function readModuleName(modPath) {
  try {
    const txt = fs.readFileSync(modPath, "utf8");
    const m = txt.match(/^\s*name\s*=\s*"([^"]+)"/m);
    if (m) return m[1];
  } catch {
    // fallback below
  }
  return "opraying/hermes";
}

function detectTarget() {
  let raw = (process.env.HERMES_TARGET || "").trim();
  if (!raw && process.env.MBT_TARGET) {
    raw = process.env.MBT_TARGET.trim();
  }
  if (!raw && process.env.ANDROID_ABI) {
    raw = `android-${process.env.ANDROID_ABI.trim()}`;
  }
  if (!raw && process.env.LINUX_TARGET) {
    raw = process.env.LINUX_TARGET.trim();
  }
  if (!raw && process.env.WIN32_TARGET) {
    raw = process.env.WIN32_TARGET.trim();
  }
  if (!raw && process.env.OBJC2_TARGET) {
    raw = process.env.OBJC2_TARGET.trim().toLowerCase();
  }
  if (!raw) {
    const arch = hostArch();
    if (process.platform === "darwin") raw = `macos-${arch}`;
    else if (process.platform === "linux") raw = `linux-${arch}`;
    else if (process.platform === "win32") raw = `windows-${arch}`;
    else raw = process.platform;
  }
  const lower = raw.toLowerCase();
  if (NON_HERMES_TARGETS.has(lower)) {
    return lower;
  }
  const hasDbgSuffix = lower.endsWith("-dbg");
  const hasLeanSuffix = !hasDbgSuffix && lower.endsWith("-lean");
  const baseLower = hasDbgSuffix
    ? lower.slice(0, -4)
    : hasLeanSuffix
      ? lower.slice(0, -5)
      : lower;
  const rawBase = hasDbgSuffix
    ? raw.slice(0, -4)
    : hasLeanSuffix
      ? raw.slice(0, -5)
      : raw;
  let target = TARGET_ALIASES[baseLower] || rawBase;
  if ((hasDbgSuffix || process.env.HERMES_DEBUGGER === "1") && !target.endsWith("-dbg")) {
    target += "-dbg";
  } else if ((hasLeanSuffix || process.env.HERMES_LEAN === "1") && !target.endsWith("-lean")) {
    target += "-lean";
  }
  if (process.env.HERMES_ASAN === "1" && !target.endsWith("-asan")) {
    target += "-asan";
  }
  return target;
}

function expandHome(p) {
  if (p.startsWith("~/") || p.startsWith("~\\")) {
    return path.join(os.homedir(), p.slice(2));
  }
  return p;
}

function findKitDir(repoRoot, target) {
  const explicit = (process.env.HERMES_KIT_DIR || "").trim();
  if (explicit) {
    const resolved = path.resolve(expandHome(explicit));
    if (fs.existsSync(path.join(resolved, "kit.json"))) return resolved;
  }
  const candidates = [];
  const kitRoot = (process.env.HERMES_KIT_ROOT || "").trim();
  if (kitRoot) {
    candidates.push(path.join(expandHome(kitRoot), target));
  }
  candidates.push(path.resolve(repoRoot, "..", "..", "mbt-platforms", "deps", "hermes-kit", target));
  candidates.push(path.resolve(repoRoot, "..", "deps", "hermes-kit", target));
  if (target.startsWith("macos-")) {
    candidates.push(
      path.resolve(repoRoot, "..", "..", "mbt-platforms", "deps", "hermes-kit", "macos-universal")
    );
  }
  // Walk upward from process.cwd() so `local-registry` installs resolve workspace kits
  let cur = path.resolve(process.cwd());
  for (let depth = 0; depth < 8; depth++) {
    candidates.push(path.join(cur, "deps", "hermes-kit", target));
    candidates.push(path.join(cur, "mbt-platforms", "deps", "hermes-kit", target));
    if (target.startsWith("macos-")) {
      candidates.push(path.join(cur, "deps", "hermes-kit", "macos-universal"));
      candidates.push(path.join(cur, "mbt-platforms", "deps", "hermes-kit", "macos-universal"));
    }
    const parent = path.dirname(cur);
    if (parent === cur) break;
    cur = parent;
  }
  candidates.push(path.join(repoRoot, "_cache", "hermes-kit", target));
  candidates.push(path.join(os.homedir(), ".cache", "mbt-hermes", "kit", target));

  for (const cand of candidates) {
    if (fs.existsSync(path.join(cand, "kit.json"))) {
      return cand;
    }
  }
  return null;
}

function quoteIfNeeded(p) {
  const norm = p.replace(/\\/g, "/");
  return norm.includes(" ") ? `"${norm}"` : norm;
}

function buildLinkFlags(kitDir, manifest, target) {
  const parts = [];
  const kitRel = manifest.kit_archive || "lib/libhermes-kit.a";
  const isMsvcLib = kitRel.endsWith(".lib");
  const isWindows = target.startsWith("windows-");
  const isApple =
    process.platform === "darwin" &&
    !target.startsWith("linux-") &&
    !target.startsWith("android-") &&
    !isWindows;

  if (isMsvcLib) {
    // MSVC / clang-cl / lld-link COFF `.lib` kit: N-API symbols are anchored in
    // `HermesRuntime/abi_probe.c` via `#pragma comment(linker, "/include:...")`.
    if (manifest.whole_archive) {
      parts.push(quoteIfNeeded(path.join(kitDir, manifest.whole_archive)));
    }
    parts.push(quoteIfNeeded(path.join(kitDir, kitRel)));
    for (const s of manifest.syslibs || []) {
      parts.push(s);
    }
    return parts.join(" ");
  }

  if (isApple) {
    parts.push("-Wl,-dead_strip", "-Wl,-no_warn_duplicate_libraries");
    if (process.env.HERMES_EXPORT_ALL === "1") {
      parts.push("-Wl,-export_dynamic");
    } else {
      parts.push(
        "-Wl,-exported_symbol,_napi_*",
        "-Wl,-exported_symbol,_node_api_*",
        "-Wl,-exported_symbol,_hermes_*"
      );
    }
  } else if (isWindows) {
    // MinGW / zig cc -target *-windows-gnu PE archive
    parts.push("-Wl,--gc-sections", "-Wl,--export-all-symbols");
  } else {
    parts.push("-Wl,--gc-sections");
    if (process.env.HERMES_EXPORT_ALL === "1") {
      parts.push("-Wl,--export-dynamic");
    } else {
      const anchorSo = path.join(kitDir, "lib", "libhermesNapiExports.so");
      const dynSyms = path.join(kitDir, "lib", "napi-exports.syms");
      const moonCc = process.env.MOON_CC || "";
      const ldFlags = process.env.LDFLAGS || "";
      const useLldAnchor =
        target.startsWith("android-") ||
        process.platform !== "linux" ||
        /(zig|linux-cc)/i.test(moonCc) ||
        /-fuse-ld=lld/.test(ldFlags);
      if (useLldAnchor && fs.existsSync(anchorSo)) {
        parts.push("-Wl,--as-needed", quoteIfNeeded(anchorSo), "-Wl,--no-as-needed");
      } else if (fs.existsSync(dynSyms)) {
        parts.push(`-Wl,--dynamic-list=${quoteIfNeeded(dynSyms)}`);
      } else {
        parts.push("-Wl,--export-dynamic");
      }
    }
  }

  if (manifest.whole_archive) {
    const wholeAbs = quoteIfNeeded(path.join(kitDir, manifest.whole_archive));
    if (isApple) {
      parts.push(`-Wl,-force_load,${wholeAbs}`);
    } else {
      for (const sym of NAPI_ANCHORS) {
        parts.push(`-Wl,-u,${sym}`);
      }
      parts.push(wholeAbs);
    }
  }

  parts.push(quoteIfNeeded(path.join(kitDir, kitRel)));

  if (manifest.cxx_stdlib) {
    parts.push(manifest.cxx_stdlib);
  }
  for (const s of manifest.syslibs || []) {
    parts.push(s);
  }
  if (process.env.HERMES_ASAN === "1" || target.endsWith("-asan")) {
    parts.push("-fsanitize=address");
  }
  return parts.join(" ");
}

const backend = (process.env.MOON_BACKEND || "native").trim();
const repoRoot = path.resolve(path.dirname(fileURLToPath(import.meta.url)), "..");
const target = detectTarget();

if (
  (backend !== "native" && backend !== "llvm") ||
  NON_HERMES_TARGETS.has(target)
) {
  emit({ vars: { HERMES_TARGET: target, HERMES_KIT_INCLUDE: "." } });
  process.exit(0);
}

let resolvedTarget = target;
let kitDir = findKitDir(repoRoot, resolvedTarget);
if (!kitDir && resolvedTarget.endsWith("-lean") && process.env.HERMES_LEAN_STRICT !== "1") {
  const baseTarget = resolvedTarget.slice(0, -5);
  const fallbackDir = findKitDir(repoRoot, baseTarget);
  if (fallbackDir) {
    logVerbose(
      `lean slice '${resolvedTarget}' not prebuilt yet; falling back to Release '${baseTarget}'`
    );
    resolvedTarget = baseTarget;
    kitDir = fallbackDir;
  }
}
if (!kitDir) {
  logVerbose(`no prebuilt hermes-kit found for target=${target}; emitting silent no-op`);
  emit({ vars: { HERMES_TARGET: target, HERMES_KIT_INCLUDE: "." } });
  process.exit(0);
}

const manifest = JSON.parse(fs.readFileSync(path.join(kitDir, "kit.json"), "utf8"));
const mod = readModuleName(path.join(repoRoot, "moon.mod"));
const flags = buildLinkFlags(kitDir, manifest, resolvedTarget);

emit({
  vars: {
    HERMES_TARGET: resolvedTarget,
    HERMES_KIT_DIR: kitDir,
    HERMES_KIT_INCLUDE: path.join(kitDir, "include"),
  },
  link_configs: [
    {
      package: `${mod}/HermesRuntime`,
      link_flags: flags,
    },
  ],
});
