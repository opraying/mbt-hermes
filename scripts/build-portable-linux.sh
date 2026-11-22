#!/usr/bin/env bash
# Build a portable Linux static `hermes-kit` inside AlmaLinux 8 (glibc 2.28 floor).
#
# Modeled on tmikov/hermes-node `utils/build-portable.sh`:
#   1. Builds inside `almalinux:8` with `clang` + `-DCMAKE_POSITION_INDEPENDENT_CODE=ON`
#      and `HERMES_UNICODE_LITE=ON` (ICU-free).
#   2. Audits every `.o` inside `libhermes-kit.a` and `libhermesNapi.a` via `readelf`
#      to guarantee no `GLIBC_2.29+` symbol version crept in.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

ARCH="${1:-$(uname -m)}"
case "${ARCH}" in
  x86_64|amd64) SLICE="linux-x86_64"; PLATFORM="linux/amd64" ;;
  aarch64|arm64) SLICE="linux-arm64"; PLATFORM="linux/arm64" ;;
  *) echo "error: unsupported Linux arch '${ARCH}'" >&2; exit 1 ;;
esac

DEFAULT_DEPS="$(cd ../.. && pwd)/mbt-platforms/deps/hermes-kit"
if [[ ! -d "$(dirname "${DEFAULT_DEPS}")" ]]; then
  DEFAULT_DEPS="$(pwd)/_cache/hermes-kit"
fi
OUT_ROOT="${HERMES_KIT_ROOT:-${DEFAULT_DEPS}}"
mkdir -p "${OUT_ROOT}"

EXTRA_MOUNTS=()
SRC_ARG=""
HOST_HERMES_SRC="${HOME}/.cache/mbt-hermes/src/hermes"
if [[ -d "${HOST_HERMES_SRC}/.git" ]]; then
  EXTRA_MOUNTS+=(-v "${HOST_HERMES_SRC}:/hermes-src:ro")
  SRC_ARG="--hermes-src /hermes-src"
fi

RUNTIME="${CONTAINER_RUNTIME:-docker}"
"${RUNTIME}" run --rm --platform "${PLATFORM}" \
  -v "$(pwd):/work:ro" \
  -v "${OUT_ROOT}:/out" \
  "${EXTRA_MOUNTS[@]}" \
  almalinux:8 bash -euxc "
    dnf install -y epel-release dnf-plugins-core >/dev/null &&
    dnf config-manager --set-enabled powertools >/dev/null &&
    dnf install -y cmake clang llvm python39 git make ninja-build binutils >/dev/null &&
    CC=clang CXX=clang++ python3.9 /work/scripts/build-kit.py \
      --target ${SLICE} \
      --out-root /out \
      --cache-dir /tmp/hermes-build \
      -j ${HERMES_JOBS:-4} \
      ${SRC_ARG} &&
    python3.9 - <<'PY'
import re, subprocess, sys
for lib in ('/out/${SLICE}/lib/libhermes-kit.a', '/out/${SLICE}/lib/libhermesNapi.a'):
    out = subprocess.check_output(['readelf', '-sW', lib], text=True, errors='replace')
    vers = {tuple(map(int, m.group(1).split('.'))) for m in re.finditer(r'GLIBC_(\d+\.\d+(?:\.\d+)?)', out)}
    too_new = [v for v in vers if v > (2, 28)]
    if too_new:
        sys.exit(f'{lib}: found symbol versions newer than GLIBC_2.28: {sorted(too_new)}')
print('GLIBC <= 2.28 portability check passed for ${SLICE}')
PY
  "
