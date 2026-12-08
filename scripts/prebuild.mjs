// hermes pre-build config script (moon.mod: "--moonbit-unstable-prebuild").
//
// Honors unified `MBT_TARGET` (plus `HERMES_TARGET` override and legacy per-OS
// vars) and performs a 100% silent no-op on `js` / non-Hermes / unbuilt targets
// so a single consumer `moon.mod` depending on all `opraying/*` modules coexists
// cleanly across every target.
import crypto from "node:crypto";
import { execFileSync } from "node:child_process";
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
  "android-arm64": "android-arm64-v8a",
  "android-aarch64": "android-arm64-v8a",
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
const rtInclude = path.join(repoRoot, "HermesRuntime", "include");
const target = detectTarget();

// CLI helper for shell scripts: `node scripts/prebuild.mjs --kit-dir` prints the
// resolved hermes-kit directory for the detected target (empty line if none).
if (process.argv.includes("--kit-dir")) {
  process.stdout.write((findKitDir(repoRoot, target) || "") + "\n");
  process.exit(0);
}

function findShermesBin(kitDir) {
  const exeName = process.platform === "win32" ? "shermes.exe" : "shermes";
  const cands = [
    path.join(kitDir, "bin", exeName),
    path.join(kitDir, "bin", "shermes"),
    path.join(kitDir, "bin", "shermes.exe"),
  ];
  for (const c of cands) {
    if (fs.existsSync(c)) return c;
  }
  return "";
}

function buildShunitCcFlags(kitInclude, runtimeInclude, isMsvcLib) {
  const base = `-O2 -DNDEBUG -I${quoteIfNeeded(kitInclude)} -I${quoteIfNeeded(runtimeInclude)}`;
  if (isMsvcLib) {
    return base;
  }
  return `${base} -Wno-unused-variable -Wno-unused-label -Wno-unused-function`;
}

function shunitAnchorFlag(unitName, target, isMsvcLib) {
  const sym = `mbt_hermes_shunit_anchor_${unitName}`;
  if (isMsvcLib) {
    return `/INCLUDE:${sym}`;
  }
  const isApple =
    process.platform === "darwin" &&
    !target.startsWith("linux-") &&
    !target.startsWith("android-") &&
    !target.startsWith("windows-");
  return isApple ? `-Wl,-u,_${sym}` : `-Wl,-u,${sym}`;
}

function scanPkgShunits(pkgDir) {
  const pkgFile = path.join(pkgDir, "moon.pkg");
  if (!fs.existsSync(pkgFile)) return [];
  let pkgText = "";
  try {
    pkgText = fs.readFileSync(pkgFile, "utf8");
  } catch {
    return [];
  }
  if (!pkgText.includes("native-stub")) return [];
  const found = new Set();
  const cFileRe = /"([^"]+\.c)"/g;
  let cm;
  while ((cm = cFileRe.exec(pkgText)) !== null) {
    const cPath = path.join(pkgDir, cm[1]);
    if (!fs.existsSync(cPath)) continue;
    try {
      const cText = fs.readFileSync(cPath, "utf8");
      const macroRe = /^\s*MBT_HERMES_EXPORT_SH_UNIT\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)/gm;
      let mm;
      while ((mm = macroRe.exec(cText)) !== null) {
        found.add(mm[1]);
      }
    } catch {
      // ignore unreadable stub
    }
  }
  return [...found];
}

const SKIP_SCAN_DIRS = new Set([
  ".git",
  ".mooncakes",
  ".direnv",
  "_build",
  "_cache",
  "_release",
  "node_modules",
  "deps",
  "target",
]);

function walkWorkspaceShunits(rootDir, skipRepoRoot, maxDepth = 5) {
  const units = new Set();
  function visit(dir, depth) {
    if (depth > maxDepth) return;
    const resolved = path.resolve(dir);
    if (resolved === skipRepoRoot) return;
    for (const u of scanPkgShunits(resolved)) {
      units.add(u);
    }
    let entries = [];
    try {
      entries = fs.readdirSync(resolved, { withFileTypes: true });
    } catch {
      return;
    }
    for (const ent of entries) {
      if (!ent.isDirectory()) continue;
      if (SKIP_SCAN_DIRS.has(ent.name) || ent.name.startsWith(".")) continue;
      visit(path.join(resolved, ent.name), depth + 1);
    }
  }
  if (fs.existsSync(rootDir)) {
    visit(rootDir, 0);
  }
  return [...units];
}

function discoverConsumerShunits(repoRoot) {
  const units = new Set();
  const envUnits = (process.env.HERMES_SH_UNITS || "").trim();
  if (envUnits) {
    for (const u of envUnits.split(/[,\s]+/)) {
      if (/^[A-Za-z_][A-Za-z0-9_]*$/.test(u)) units.add(u);
    }
  }
  const normRepo = repoRoot.replace(/\\/g, "/");
  // 1. Installed inside `<consumerRoot>/.mooncakes/opraying/hermes`
  const mooncakesIdx = normRepo.lastIndexOf("/.mooncakes/");
  if (mooncakesIdx > 0) {
    const consumerRoot = repoRoot.slice(0, mooncakesIdx);
    for (const u of walkWorkspaceShunits(consumerRoot, repoRoot)) {
      units.add(u);
    }
  }
  // 2. Sibling member inside a `moon.work` workspace
  let cur = path.dirname(repoRoot);
  for (let i = 0; i < 12; i++) {
    if (fs.existsSync(path.join(cur, "moon.work"))) {
      for (const u of walkWorkspaceShunits(cur, repoRoot)) {
        units.add(u);
      }
      break;
    }
    const parent = path.dirname(cur);
    if (parent === cur) break;
    cur = parent;
  }
  // 3. Path-dependency consumer (`cwd` / `PWD` / `MOON_BUILD_DIR` workspace root != `repoRoot` with `moon.mod`)
  let realRepo = path.resolve(repoRoot);
  try { realRepo = fs.realpathSync(realRepo); } catch {}
  const buildDir = (process.env.MOON_BUILD_DIR || "").replace(/\\/g, "/");
  const buildIdx = buildDir.indexOf("/_build/");
  const probeDirs = [process.cwd(), process.env.PWD || ""];
  if (buildIdx > 0) {
    probeDirs.push(buildDir.slice(0, buildIdx));
  }
  const seenDirs = new Set([realRepo]);
  for (const rawDir of probeDirs) {
    if (!rawDir) continue;
    const absDir = path.resolve(rawDir);
    let realDir = absDir;
    try { realDir = fs.realpathSync(absDir); } catch {}
    if (seenDirs.has(realDir)) continue;
    seenDirs.add(realDir);
    if (
      fs.existsSync(path.join(absDir, "moon.mod")) ||
      fs.existsSync(path.join(absDir, "moon.work"))
    ) {
      for (const u of walkWorkspaceShunits(absDir, repoRoot)) {
        units.add(u);
      }
    }
  }
  return [...units].sort();
}

function archiveStaticLib(tmpLibPath, tmpObjPath, target) {
  const moonAr = (process.env.MOON_AR || "").trim();
  const cands = [];
  if (moonAr) {
    cands.push([moonAr, ["rcs", tmpLibPath, tmpObjPath]]);
  }
  const isCrossElfOnDarwin =
    process.platform === "darwin" &&
    (target.startsWith("linux-") || target.startsWith("android-"));
  if (isCrossElfOnDarwin) {
    cands.push(["llvm-ar", ["rcs", tmpLibPath, tmpObjPath]]);
    cands.push(["zig", ["ar", "rcs", tmpLibPath, tmpObjPath]]);
  }
  if (process.platform === "darwin") {
    cands.push(["/usr/bin/ar", ["rcs", tmpLibPath, tmpObjPath]]);
  }
  cands.push(["ar", ["rcs", tmpLibPath, tmpObjPath]]);
  if (!isCrossElfOnDarwin) {
    cands.push(["llvm-ar", ["rcs", tmpLibPath, tmpObjPath]]);
    cands.push(["zig", ["ar", "rcs", tmpLibPath, tmpObjPath]]);
  }
  for (const [cmd, args] of cands) {
    try {
      try { fs.unlinkSync(tmpLibPath); } catch {}
      execFileSync(cmd, args, { stdio: "ignore" });
      if (fs.existsSync(tmpLibPath)) return true;
    } catch {
      // try next archiver candidate
    }
  }
  return false;
}

function buildWeakShunitFallbackLib(repoRoot, target, units, isMsvcLib) {
  if (units.length === 0) return "";
  const moonCc = (process.env.MOON_CC || "").trim();
  const moonAr = (process.env.MOON_AR || "").trim();
  const sig = JSON.stringify({ v: 2, target, units, isMsvcLib, moonCc, moonAr });
  const hash = crypto.createHash("sha256").update(sig).digest("hex").slice(0, 16);
  const cacheDir = path.join(os.tmpdir(), "mbt-hermes-shunit-anchors");
  fs.mkdirSync(cacheDir, { recursive: true });
  const outPath = isMsvcLib
    ? path.join(cacheDir, `weak-${target}-${hash}.obj`)
    : path.join(cacheDir, `libweak-${target}-${hash}.a`);
  if (fs.existsSync(outPath)) return outPath;

  const pidTag = `${process.pid}-${Date.now()}`;
  const cPath = path.join(cacheDir, `weak-${target}-${hash}-${pidTag}.c`);
  const tmpObj = path.join(
    cacheDir,
    `weak-${target}-${hash}-${pidTag}${isMsvcLib ? ".obj" : ".o"}`
  );
  let src = "";
  if (isMsvcLib) {
    for (const u of units) {
      const sym = `mbt_hermes_shunit_anchor_${u}`;
      const fb = `mbt_hermes_shunit_fallback_${u}`;
      src += `int ${fb} = 0;\n#pragma comment(linker, "/alternatename:${sym}=${fb}")\n`;
    }
  } else {
    for (const u of units) {
      src += `__attribute__((weak, visibility("hidden"))) int mbt_hermes_shunit_anchor_${u} = 0;\n`;
    }
  }
  fs.writeFileSync(cPath, src, "utf8");
  try {
    if (isMsvcLib) {
      const cc = moonCc || "cl.exe";
      execFileSync(cc, ["/nologo", "/c", cPath, `/Fo${tmpObj}`], { stdio: "ignore" });
      fs.renameSync(tmpObj, outPath);
    } else {
      const cc = moonCc || (process.platform === "darwin" ? "/usr/bin/clang" : "cc");
      execFileSync(cc, ["-O2", "-c", cPath, "-o", tmpObj], { stdio: "ignore" });
      const tmpLib = path.join(cacheDir, `libweak-${target}-${hash}-${pidTag}.a`);
      if (!archiveStaticLib(tmpLib, tmpObj, target)) {
        try { fs.unlinkSync(tmpLib); } catch {}
        try { fs.unlinkSync(tmpObj); } catch {}
        try { fs.unlinkSync(cPath); } catch {}
        return "";
      }
      fs.renameSync(tmpLib, outPath);
      try { fs.unlinkSync(tmpObj); } catch {}
    }
  } catch {
    try { fs.unlinkSync(tmpObj); } catch {}
    try { fs.unlinkSync(cPath); } catch {}
    return "";
  }
  try { fs.unlinkSync(cPath); } catch {}
  return fs.existsSync(outPath) ? outPath : "";
}

if (
  (backend !== "native" && backend !== "llvm") ||
  NON_HERMES_TARGETS.has(target)
) {
  emit({
    vars: {
      HERMES_TARGET: target,
      HERMES_KIT_INCLUDE: ".",
      HERMES_RUNTIME_INCLUDE: rtInclude,
      HERMES_SHERMES_BIN: "",
      HERMES_SHUNIT_CC_FLAGS: "",
    },
  });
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
  emit({
    vars: {
      HERMES_TARGET: target,
      HERMES_KIT_INCLUDE: ".",
      HERMES_RUNTIME_INCLUDE: rtInclude,
      HERMES_SHERMES_BIN: "",
      HERMES_SHUNIT_CC_FLAGS: buildShunitCcFlags(rtInclude, rtInclude, target.startsWith("windows-")),
    },
  });
  process.exit(0);
}

const manifest = JSON.parse(fs.readFileSync(path.join(kitDir, "kit.json"), "utf8"));
const mod = readModuleName(path.join(repoRoot, "moon.mod"));
const kitInclude = path.join(kitDir, "include");
const isMsvcLib = (manifest.kit_archive || "").endsWith(".lib");
const shermesBin = findShermesBin(kitDir);
const shunitCcFlags = buildShunitCcFlags(kitInclude, rtInclude, isMsvcLib);

const consumerUnits = discoverConsumerShunits(repoRoot);
let flags = buildLinkFlags(kitDir, manifest, resolvedTarget);
if (consumerUnits.length > 0) {
  const extraAnchors = consumerUnits.map((u) =>
    shunitAnchorFlag(u, resolvedTarget, isMsvcLib)
  );
  const weakLib = buildWeakShunitFallbackLib(
    repoRoot,
    resolvedTarget,
    consumerUnits,
    isMsvcLib
  );
  flags = `${flags} ${extraAnchors.join(" ")}${weakLib ? " " + quoteIfNeeded(weakLib) : ""}`;
}

const linkConfigs = [
  {
    package: `${mod}/HermesRuntime`,
    link_flags: flags,
  },
];

// Package-scoped auto-anchors for internal SHUnit packages (e.g. `examples/shermes_aot`)
const aotExampleDir = path.join(repoRoot, "examples", "shermes_aot");
const aotExampleUnits = scanPkgShunits(aotExampleDir);
if (aotExampleUnits.length > 0) {
  linkConfigs.push({
    package: `${mod}/examples/shermes_aot`,
    link_flags: aotExampleUnits
      .map((u) => shunitAnchorFlag(u, resolvedTarget, isMsvcLib))
      .join(" "),
  });
}

emit({
  vars: {
    HERMES_TARGET: resolvedTarget,
    HERMES_KIT_DIR: kitDir,
    HERMES_KIT_INCLUDE: kitInclude,
    HERMES_RUNTIME_INCLUDE: rtInclude,
    HERMES_SHERMES_BIN: shermesBin,
    HERMES_SHUNIT_CC_FLAGS: shunitCcFlags,
  },
  link_configs: linkConfigs,
});
