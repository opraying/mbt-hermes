#!/usr/bin/env bash
# Unified cross-platform generate, kit, check, test, build, run, and pack CLI for opraying/hermes.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
cd "${REPO_ROOT}"

usage() {
  cat <<'EOF'
Usage:
  ./scripts/hermes-build.sh <command> [--target <slice>] [Pkg ...]

Commands:
  generate [Pkg ...] [--with-deps] [--slices L] [-j N|--jobs N] [--force]
                           Sync pure-C ABI/Static-Hermes headers, refresh package READMEs,
                           and regenerate AOT example C stubs (write-if-changed).
  kit [--target <slice>] [-j N|--jobs N] [--asan] [--debugger] [--lean]
                           Build a prebuilt static `hermes-kit` slice via scripts/build-kit.py.
  env [--target <slice>]   Print shell exports for the selected target slice.
  check [Pkg ...]          Run ONE `moon check --deny-warn --target native` process.
  test [--build-only] [Pkg ...]
                           Build/run native package tests for the selected target slice.
  build|run <path>         Run `moon build` or `moon run` on <path> for --target.
  publish-check [Pkg ...]  Verify tree invariants + 0-warning `moon check --deny-warn`.
  pack [--generate] [--check] [-j N]
                           Stage a consumer source SDK tarball under _release/.

Slices:
  macos-arm64 | macos-x86_64 | macos-universal | maccatalyst
  ios | ios-sim | visionos | visionos-sim | watchos | watchos-arm64_32 | watchos-sim
  android-arm64-v8a | android-x86_64
  linux-x86_64 | linux-arm64 | windows-x86_64
  (append `-dbg` or `--debugger` / `HERMES_DEBUGGER=1` for CDPAgent debugger slice;
   append `-lean` or `--lean` / `HERMES_LEAN=1` for compiler-free ~2.15MB production .hbc/SHUnit slice)
EOF
}

if [[ $# -eq 0 ]]; then
  usage
  exit 1
fi

CMD="$1"
shift

case "${CMD}" in
  -h|--help|help)
    usage
    exit 0
    ;;
esac

# Pure-MoonBit prebuild hook (moon.mod "--moonbit-unstable-prebuild"), run as a CLI
# helper from the repo root (the module root it resolves when MOON_MOD is unset).
run_prebuild() {
  moon run -q --target-dir _build/prebuild-cli scripts/prebuild.mbtx -- "$@"
}

detect_default_target() {
  local uname_s uname_m arch
  uname_s="$(uname -s)"
  uname_m="$(uname -m)"
  if [[ "${uname_m}" == "arm64" || "${uname_m}" == "aarch64" ]]; then
    arch="arm64"
  else
    arch="x86_64"
  fi
  if [[ "${uname_s}" == "Darwin" ]]; then
    printf 'macos-%s' "${arch}"
  else
    printf 'linux-%s' "${arch}"
  fi
}

DEFAULT_HOST_TARGET="$(detect_default_target)"
TARGET="${HERMES_TARGET:-${MBT_TARGET:-${DEFAULT_HOST_TARGET}}}"
SLICES=""
WITH_DEPS=0
FORCE=0
BUILD_ONLY=0
ASAN=0
DEBUGGER="${HERMES_DEBUGGER:-0}"
LEAN="${HERMES_LEAN:-0}"
JOBS="${HERMES_JOBS:-}"
PACK_GENERATE=0
PACK_CHECK=0
PKGS=()

while [[ $# -gt 0 ]]; do
  case "$1" in
    --target|-t)
      if [[ $# -lt 2 ]]; then
        echo "error: $1 requires a slice name" >&2
        exit 1
      fi
      TARGET="$2"
      shift 2
      ;;
    --target=*)
      TARGET="${1#--target=}"
      shift
      ;;
    --with-deps)
      WITH_DEPS=1
      shift
      ;;
    --force)
      FORCE=1
      shift
      ;;
    --build-only)
      BUILD_ONLY=1
      shift
      ;;
    --asan)
      ASAN=1
      shift
      ;;
    --debugger)
      DEBUGGER=1
      shift
      ;;
    --lean)
      LEAN=1
      shift
      ;;
    --slices)
      if [[ $# -lt 2 ]]; then
        echo "error: $1 requires a slice list" >&2
        exit 1
      fi
      SLICES="$2"
      shift 2
      ;;
    --slices=*)
      SLICES="${1#--slices=}"
      shift
      ;;
    -j|--jobs)
      if [[ $# -lt 2 ]]; then
        echo "error: $1 requires an integer" >&2
        exit 1
      fi
      JOBS="$2"
      shift 2
      ;;
    -j*)
      JOBS="${1#-j}"
      shift
      ;;
    --jobs=*)
      JOBS="${1#--jobs=}"
      shift
      ;;
    --generate)
      PACK_GENERATE=1
      shift
      ;;
    --check)
      PACK_CHECK=1
      shift
      ;;
    -h|--help)
      usage
      exit 0
      ;;
    *)
      pkg_arg="${1#opraying/hermes/}"
      pkg_arg="${pkg_arg#hermes/}"
      PKGS+=("${pkg_arg}")
      shift
      ;;
  esac
done

if [[ "${TARGET}" == *-dbg ]]; then
  TARGET="${TARGET%-dbg}"
  DEBUGGER=1
elif [[ "${TARGET}" == *-lean ]]; then
  TARGET="${TARGET%-lean}"
  LEAN=1
fi

case "${TARGET}" in
  macos|macosx) TARGET="${DEFAULT_HOST_TARGET}" ;;
  iphoneos|ios-arm64) TARGET="ios" ;;
  iphonesimulator|ios-sim-arm64) TARGET="ios-sim" ;;
  xros|visionos-arm64) TARGET="visionos" ;;
  xrsimulator|visionos-sim-arm64) TARGET="visionos-sim" ;;
  watchos-arm64) TARGET="watchos" ;;
  watchsimulator|watchos-sim-arm64) TARGET="watchos-sim" ;;
  catalyst|maccatalyst-arm64) TARGET="maccatalyst" ;;
  android-arm64|android-aarch64) TARGET="android-arm64-v8a" ;;
  linux-aarch64) TARGET="linux-arm64" ;;
  windows|win32) TARGET="windows-x86_64" ;;
  windows-aarch64) TARGET="windows-arm64" ;;
esac

export HERMES_TARGET="${TARGET}"
if [[ "${DEBUGGER}" -eq 1 ]]; then
  export HERMES_DEBUGGER=1
elif [[ "${LEAN}" -eq 1 ]]; then
  export HERMES_LEAN=1
fi
if [[ "${ASAN}" -eq 1 ]]; then
  export HERMES_ASAN=1
fi

TARGET_DIR_ARGS=()
if [[ "${TARGET}" != "${DEFAULT_HOST_TARGET}" || "${ASAN}" -eq 1 || "${DEBUGGER}" -eq 1 || "${LEAN}" -eq 1 ]]; then
  dbg_suffix=""
  if [[ "${DEBUGGER}" -eq 1 ]]; then
    dbg_suffix="-dbg"
  elif [[ "${LEAN}" -eq 1 ]]; then
    dbg_suffix="-lean"
  fi
  asan_suffix=""
  if [[ "${ASAN}" -eq 1 ]]; then
    asan_suffix="-asan"
  fi
  TARGET_DIR_ARGS=(--target-dir "_build/${TARGET}${dbg_suffix}${asan_suffix}")
fi
case "${TARGET}" in
  ios|ios-sim|visionos|visionos-sim|watchos|watchos-arm64_32|watchos-sim|maccatalyst)
    export MOON_CC="${REPO_ROOT}/scripts/apple-cc/cc"
    export MOON_AR="${REPO_ROOT}/scripts/apple-cc/ar"
    ;;
  android-arm64-v8a|android-x86_64)
    export MOON_CC="${REPO_ROOT}/scripts/android-cc/cc"
    export MOON_AR="${REPO_ROOT}/scripts/android-cc/ar"
    ;;
esac

write_if_changed() {
  local src="$1"
  local dst="$2"
  if [[ ! -f "${dst}" ]] || ! cmp -s "${src}" "${dst}"; then
    mkdir -p "$(dirname "${dst}")"
    cp "${src}" "${dst}"
  fi
}

run_generate() {
  local jobs="${JOBS:-8}"
  if ! [[ "${jobs}" =~ ^[0-9]+$ ]] || [[ "${jobs}" -eq 0 ]]; then
    echo "error: jobs must be a positive integer (got: ${jobs})" >&2
    exit 1
  fi
  mkdir -p _cache/emit-stamps
  if [[ "${FORCE}" -eq 1 ]]; then
    rm -f _cache/run.stamp _cache/emit-stamps/*.stamp
  fi

  # 1. Sync pure-C99 ABI header (write-if-changed preserves mtime for incremental builds)
  write_if_changed "kit/hermes_kit_abi.h" "HermesRuntime/hermes_kit_abi.h"
  write_if_changed "kit/hermes_kit_abi.h" "HermesRuntime/include/hermes_kit_abi.h"

  # 2. Regenerate Static Hermes AOT example C unit if shermes is available
  local kit_dir=""
  kit_dir="$(run_prebuild --kit-dir)"
  if [[ -n "${kit_dir}" && -x "${kit_dir}/bin/shermes" && -f "examples/shermes_aot/aot_kernel.ts" ]]; then
    local tmp_c="_cache/aot_kernel.generated.c.tmp"
    "${kit_dir}/bin/shermes" -O -parse-ts -transform-ts -Xes6-block-scoping -Xasync-generators \
      -exported-unit=aot_kernel -emit-c -o "${tmp_c}" "examples/shermes_aot/aot_kernel.ts"
    # Strip machine-local source comment emitted by shermes and append auto-registration macro
    python3 - "${tmp_c}" <<'PY'
import re, sys
p = sys.argv[1]
txt = re.sub(r"^// .*/aot_kernel\.ts:", "// aot_kernel.ts:", open(p, encoding="utf-8").read(), flags=re.M)
if "MBT_HERMES_EXPORT_SH_UNIT" not in txt:
    txt = txt.rstrip() + '\n\n#include "mbt_shunit.h"\nMBT_HERMES_EXPORT_SH_UNIT(aot_kernel)\n'
open(p, "w", encoding="utf-8").write(txt)
PY
    write_if_changed "${tmp_c}" "examples/shermes_aot/aot_kernel.generated.c"
    rm -f "${tmp_c}"
  fi

  printf '%s\n' "${TARGET}:${SLICES}:${WITH_DEPS}" > _cache/run.stamp
}

case "${CMD}" in
  generate)
    run_generate
    ;;
  kit)
    kit_args=(--target "${TARGET}")
    if [[ -n "${JOBS}" ]]; then
      if ! [[ "${JOBS}" =~ ^[0-9]+$ ]] || [[ "${JOBS}" -eq 0 ]]; then
        echo "error: jobs must be a positive integer (got: ${JOBS})" >&2
        exit 1
      fi
      kit_args+=(-j "${JOBS}")
    fi
    if [[ "${DEBUGGER}" -eq 1 ]]; then
      kit_args+=(--debugger)
    elif [[ "${LEAN}" -eq 1 ]]; then
      kit_args+=(--lean)
    fi
    if [[ "${ASAN}" -eq 1 ]]; then
      kit_args+=(--asan)
    fi
    python3 scripts/build-kit.py "${kit_args[@]}"
    ;;
  env)
    printf 'export HERMES_TARGET=%q\n' "${TARGET}"
    if [[ "${DEBUGGER}" -eq 1 ]]; then
      printf 'export HERMES_DEBUGGER=1\n'
    elif [[ "${LEAN}" -eq 1 ]]; then
      printf 'export HERMES_LEAN=1\n'
    fi
    if [[ "${ASAN}" -eq 1 ]]; then
      printf 'export HERMES_ASAN=1\n'
    fi
    run_prebuild | node -e '
let s = "";
process.stdin.on("data", (d) => (s += d)).on("end", () => {
  const vars = JSON.parse(s.trim()).vars || {};
  const keys = ["HERMES_KIT_DIR", "HERMES_KIT_INCLUDE", "HERMES_RUNTIME_INCLUDE", "HERMES_SHERMES_BIN", "HERMES_SHUNIT_CC_FLAGS"];
  const q = (v) => (/^[A-Za-z0-9_@%+=:,.\/-]+$/.test(v) ? v : "\x27" + v.replace(/\x27/g, "\x27\"\x27\"\x27") + "\x27");
  const lines = keys.filter((k) => vars[k]).map((k) => `export ${k}=${q(vars[k])}`);
  if (lines.length) console.log(lines.join("\n"));
});'
    ;;
  check)
    if [[ ${#PKGS[@]} -eq 0 ]]; then
      moon check --deny-warn --target native "${TARGET_DIR_ARGS[@]}"
    else
      moon check --deny-warn --target native "${TARGET_DIR_ARGS[@]}" "${PKGS[@]}"
    fi
    ;;
  test)
    extra_test=()
    if [[ "${BUILD_ONLY}" -eq 1 ]]; then
      extra_test+=(--build-only)
    fi
    if [[ ${#PKGS[@]} -eq 0 ]]; then
      moon test --target native "${TARGET_DIR_ARGS[@]}" "${extra_test[@]}" -p opraying/hermes/HermesRuntime
      moon test --target native "${TARGET_DIR_ARGS[@]}" "${extra_test[@]}" -p opraying/hermes/HostSession
    else
      for p in "${PKGS[@]}"; do
        moon test --target native "${TARGET_DIR_ARGS[@]}" "${extra_test[@]}" -p "opraying/hermes/${p}"
      done
    fi
    ;;
  build|run)
    if [[ ${#PKGS[@]} -ne 1 ]]; then
      echo "error: '${CMD}' requires exactly one package path (e.g. examples/mvp_smoke)" >&2
      exit 1
    fi
    moon "${CMD}" "${PKGS[0]}" --target native "${TARGET_DIR_ARGS[@]}"
    ;;
  publish-check)
    ./scripts/check-tree.sh
    if [[ ${#PKGS[@]} -eq 0 ]]; then
      moon check --deny-warn --target native "${TARGET_DIR_ARGS[@]}"
    else
      moon check --deny-warn --target native "${TARGET_DIR_ARGS[@]}" "${PKGS[@]}"
    fi
    ;;
  pack)
    pack_args=()
    [[ "${PACK_GENERATE}" -eq 1 ]] && pack_args+=(--generate)
    [[ "${PACK_CHECK}" -eq 1 ]] && pack_args+=(--check)
    [[ -n "${JOBS}" ]] && pack_args+=(-j "${JOBS}")
    ./scripts/pack-sdk.sh "${pack_args[@]}"
    ;;
  fmt)
    ./scripts/check-fmt.sh write
    ;;
  fmt-check)
    ./scripts/check-fmt.sh check
    ;;
  *)
    echo "error: unknown command '${CMD}'" >&2
    usage >&2
    exit 1
    ;;
esac
