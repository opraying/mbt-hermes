#!/usr/bin/env bash
# Stage a consumer-facing source SDK tarball under _release/hermes-<version>.tar.gz.
#
# Usage:
#   ./scripts/pack-sdk.sh              # pack current tree
#   ./scripts/pack-sdk.sh --generate   # sync headers/stubs first, then pack
#   ./scripts/pack-sdk.sh --check      # pack then run 0-warning moon check --deny-warn
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

DO_GENERATE=0
DO_CHECK=0
JOBS="${HERMES_PACK_JOBS:-8}"

while [[ $# -gt 0 ]]; do
  case "$1" in
    --generate) DO_GENERATE=1; shift ;;
    --check) DO_CHECK=1; shift ;;
    -j|--jobs)
      if [[ $# -lt 2 ]]; then
        echo "error: $1 requires an integer" >&2
        exit 1
      fi
      JOBS="$2"
      shift 2
      ;;
    -j*) JOBS="${1#-j}"; shift ;;
    --jobs=*) JOBS="${1#--jobs=}"; shift ;;
    -h|--help)
      sed -n '2,8p' "$0"
      exit 0
      ;;
    *)
      echo "unknown arg: $1" >&2
      exit 1
      ;;
  esac
done

if [[ "${DO_GENERATE}" -eq 1 ]]; then
  ./scripts/hermes-build.sh generate -j "${JOBS}"
fi

./scripts/check-tree.sh

VERSION="$(python3 - <<'PY'
import re
text = open("moon.mod", encoding="utf-8").read()
m = re.search(r'version\s*=\s*"([^"]+)"', text)
print(m.group(1) if m else "0.0.0")
PY
)"
NAME="hermes-${VERSION}"
OUT_ROOT="_release"
TARBALL="${OUT_ROOT}/${NAME}.tar.gz"
mkdir -p "${OUT_ROOT}"
TMP="$(mktemp -d "${OUT_ROOT}/.pack.XXXXXX")"
STAGE="${TMP}/${NAME}"
trap 'rm -rf "${TMP}"' EXIT

mkdir -p "${STAGE}"
rsync -a \
  --exclude '/kit/' \
  --exclude '/examples/' \
  --exclude '/internal/' \
  --exclude '/moon.work' \
  --exclude '.git/' \
  --exclude '.direnv/' \
  --exclude '_build/' \
  --exclude '_cache/' \
  --exclude '_release/' \
  --exclude '__pycache__/' \
  --exclude '*.pyc' \
  --exclude 'pkg.generated.mbti' \
  --exclude '.DS_Store' \
  ./ "${STAGE}/"

rm -rf "${OUT_ROOT}/${NAME}"
mv "${STAGE}" "${OUT_ROOT}/${NAME}"
trap - EXIT
rm -rf "${TMP}"

GZIP=-1 tar -C "${OUT_ROOT}" -czf "${TARBALL}" "${NAME}"
ls -lh "${TARBALL}"

cat > "${OUT_ROOT}/INSTALL.md" <<EOF
# Install opraying/hermes ${VERSION} (source SDK)

## Requirements

- MoonBit toolchain (\`moon\`)
- Node.js (\`scripts/prebuild.mjs\`, bundled with \`moon\` workflows; Python 3 \`scripts/prebuild.py\` also included)
- Prebuilt \`hermes-kit\` slice for your target platform (\`HERMES_KIT_DIR\`, \`HERMES_KIT_ROOT/<slice>\`, or \`~/.cache/mbt-hermes/kit/<slice>\`)
EOF

if [[ "${DO_CHECK}" -eq 1 ]]; then
  echo "==> verifying staged SDK with moon check --deny-warn"
  (cd "${OUT_ROOT}/${NAME}" && moon check --deny-warn --target native)
fi
