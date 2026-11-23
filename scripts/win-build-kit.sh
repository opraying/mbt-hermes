#!/usr/bin/env bash
# Build `windows-x86_64` static `hermes-kit` (`hermes-kit.lib` + `hermesNapi.lib`)
# on a remote Windows 11 MSVC host over SSH, run `moon test` (`HermesRuntime` +
# `HostSession`) live on Windows, and pull the built kit into `deps/hermes-kit/windows-x86_64/`.
#
# Env:
#   WIN32_SSH_HOST   (required: user@host)
#   WIN32_REMOTE_DIR (default: C:\mbt-hermes-win)
#   WIN32_PYTHON     (optional explicit path to python.exe on remote Windows)
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

VARIANT_FLAG=""
OUT_SLICE="windows-x86_64"
RUN_TESTS=1
for arg in "$@"; do
  case "${arg}" in
    --lean) VARIANT_FLAG="--lean"; OUT_SLICE="windows-x86_64-lean"; RUN_TESTS=0 ;;
    --debugger) VARIANT_FLAG="--debugger"; OUT_SLICE="windows-x86_64-dbg" ;;
    *) echo "error: unknown arg '${arg}'" >&2; exit 1 ;;
  esac
done

: "${WIN32_SSH_HOST:?set WIN32_SSH_HOST to user@host}"
HOST="${WIN32_SSH_HOST}"
RDIR="${WIN32_REMOTE_DIR:-C:\\mbt-hermes-win}"
RDIR_POSIX="${RDIR//\\//}"
VCVARS="${WIN32_VCVARS:-C:\\Program Files (x86)\\Microsoft Visual Studio\\2022\\BuildTools\\VC\\Auxiliary\\Build\\vcvars64.bat}"

DEFAULT_DEPS="$(cd ../.. && pwd)/mbt-platforms/deps/hermes-kit"
if [[ ! -d "$(dirname "${DEFAULT_DEPS}")" ]]; then
  DEFAULT_DEPS="$(pwd)/_cache/hermes-kit"
fi
OUT_ROOT="${HERMES_KIT_ROOT:-${DEFAULT_DEPS}}"
mkdir -p "${OUT_ROOT}"

SSH_CMD=(ssh -o BatchMode=yes -o StrictHostKeyChecking=no -o ConnectTimeout=10 -o ServerAliveInterval=15 -o ServerAliveCountMax=3)
SCP_CMD=(scp -o BatchMode=yes -o StrictHostKeyChecking=no -o ConnectTimeout=10 -o ServerAliveInterval=15 -o ServerAliveCountMax=3)

export COPYFILE_DISABLE=1

# 1. Upload Hermes upstream source once if not cached on Windows host
HERMES_LOCAL_SRC="${HERMES_SRC_DIR:-${HOME}/.cache/mbt-hermes/src/hermes}"
if [[ ! -f "${HERMES_LOCAL_SRC}/CMakeLists.txt" ]]; then
  echo "error: Hermes source checkout not found at ${HERMES_LOCAL_SRC}" >&2
  exit 1
fi

HAS_SRC="$("${SSH_CMD[@]}" "${HOST}" "if exist ${RDIR}\\hermes-src\\CMakeLists.txt (echo YES) else (echo NO)" | tr -d '\r\n')"
if [[ "${HAS_SRC}" != "YES" ]]; then
  echo "==> Uploading Hermes source tree to ${HOST}:${RDIR}\\hermes-src (one-time)"
  TMP_SRC="$(mktemp -t hermes-src-win.XXXXXX.tgz)"
  trap 'rm -f "${TMP_SRC}"' EXIT
  tar -C "${HERMES_LOCAL_SRC}" --exclude='.git' -czf "${TMP_SRC}" .
  "${SSH_CMD[@]}" "${HOST}" "if not exist ${RDIR}\\hermes-src mkdir ${RDIR}\\hermes-src"
  "${SCP_CMD[@]}" "${TMP_SRC}" "${HOST}:${RDIR_POSIX}/hermes-src.tgz"
  "${SSH_CMD[@]}" "${HOST}" "tar -xzf ${RDIR}\\hermes-src.tgz -C ${RDIR}\\hermes-src && del /q ${RDIR}\\hermes-src.tgz"
  rm -f "${TMP_SRC}"
fi

# 2. Upload current mbt-hermes repo working files
echo "==> Syncing mbt-hermes workspace to ${HOST}:${RDIR}\\repo"
TMP_REPO="$(mktemp -t mbt-hermes-repo.XXXXXX.tgz)"
trap 'rm -f "${TMP_REPO}"' EXIT
tar --exclude='.git' --exclude='_build' --exclude='_cache' --exclude='_release' --exclude='.direnv' -czf "${TMP_REPO}" .
"${SSH_CMD[@]}" "${HOST}" "if exist ${RDIR}\\repo rmdir /s /q ${RDIR}\\repo"
"${SSH_CMD[@]}" "${HOST}" "mkdir ${RDIR}\\repo"
"${SCP_CMD[@]}" "${TMP_REPO}" "${HOST}:${RDIR_POSIX}/repo.tgz"
"${SSH_CMD[@]}" "${HOST}" "tar -xzf ${RDIR}\\repo.tgz -C ${RDIR}\\repo && del /q ${RDIR}\\repo.tgz"
rm -f "${TMP_REPO}"

# 3. Discover real python.exe on remote Windows if WIN32_PYTHON is unset
PY_EXE="${WIN32_PYTHON:-}"
if [[ -z "${PY_EXE}" ]]; then
  PY_EXE="$("${SSH_CMD[@]}" "${HOST}" "(dir /s /b \"%LOCALAPPDATA%\\Programs\\Python\\python.exe\" 2>nul & dir /s /b \"%USERPROFILE%\\.lmstudio\\python.exe\" 2>nul & dir /s /b \"C:\\Program Files\\NVIDIA Corporation\\python.exe\" 2>nul)" | tr -d '\r' | grep -v -i 'venv\|Scripts' | head -n 1 || true)"
fi
if [[ -z "${PY_EXE}" ]]; then
  echo "error: real python.exe not found on ${HOST}; set WIN32_PYTHON" >&2
  exit 1
fi
echo "==> Using remote Python: ${PY_EXE}"

# 4. Build windows-x86_64 MSVC kit (+ live moon test unless --lean)!
echo "==> Building ${OUT_SLICE} kit on ${HOST}"
TEST_CMD=""
if [[ "${RUN_TESTS}" -eq 1 ]]; then
  TEST_CMD="&& set HERMES_KIT_ROOT=${RDIR}\\out&& set MBT_TARGET=${OUT_SLICE}&& moon test --target native -p opraying/hermes/HermesRuntime && moon test --target native -p opraying/hermes/HostSession "
fi
"${SSH_CMD[@]}" "${HOST}" "call \"${VCVARS}\" >nul && cd /d ${RDIR}\\repo && \"${PY_EXE}\" scripts\\build-kit.py --target windows-x86_64 ${VARIANT_FLAG} --hermes-src ${RDIR}\\hermes-src --cache-dir ${RDIR}\\build-cache --out-root ${RDIR}\\out -j 8 ${TEST_CMD}&& tar -C ${RDIR}\\out -czf ${RDIR}\\${OUT_SLICE}-kit.tgz ${OUT_SLICE}"

# 5. Pull built kit back to local deps/hermes-kit/<slice>/
TMP_KIT="$(mktemp -t win-hermes-kit.XXXXXX.tgz)"
trap 'rm -f "${TMP_KIT}"' EXIT
"${SCP_CMD[@]}" "${HOST}:${RDIR_POSIX}/${OUT_SLICE}-kit.tgz" "${TMP_KIT}"
rm -rf "${OUT_ROOT}/${OUT_SLICE}"
tar -C "${OUT_ROOT}" -xzf "${TMP_KIT}"
rm -f "${TMP_KIT}"
echo "==> Pulled verified ${OUT_SLICE} kit into ${OUT_ROOT}/${OUT_SLICE}"
