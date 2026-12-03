#!/usr/bin/env bash
# PR / release gate for opraying/hermes.
#   1. ./scripts/check-tree.sh
#   2. ./scripts/hermes-build.sh test
#   3. ./scripts/hermes-build.sh check (ONE moon process, 0 warnings)
#   4. ./scripts/hermes-build.sh run examples/mvp_smoke
#   5. ./scripts/hermes-build.sh run examples/shermes_aot
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

RUN_CONSUMER=0
for arg in "$@"; do
  case "${arg}" in
    --consumer) RUN_CONSUMER=1 ;;
    -h|--help)
      sed -n '2,8p' "$0"
      exit 0
      ;;
    *)
      echo "ci.sh: unknown arg '${arg}'" >&2
      exit 1
      ;;
  esac
done

fail=0

echo "==> 1. check-tree"
./scripts/check-tree.sh || fail=1

echo "==> 1b. check-c-extern-abi"
if command -v node >/dev/null 2>&1 && [[ -f ./scripts/check-c-extern-abi.mjs ]]; then
  node ./scripts/check-c-extern-abi.mjs . || fail=1
fi
echo "==> 1c. check-mbt-idioms"
if command -v node >/dev/null 2>&1 && [[ -f ./scripts/check-mbt-idioms.mjs ]]; then
  node ./scripts/check-mbt-idioms.mjs . || fail=1
fi

echo "==> 1d. moonfmt (tracked MoonBit sources)"
./scripts/check-fmt.sh || fail=1

echo "==> 2. host unit tests"
./scripts/hermes-build.sh test || fail=1

echo "==> 3. whole-module moon check & api-snapshot diff (one moon process)"
./scripts/hermes-build.sh check || fail=1
moon info --target native >/dev/null || fail=1
resolve_latest_baseline() {
  local root="$1"
  [[ -d "$root" ]] || return 1
  local latest=""
  latest="$(find "$root" -mindepth 1 -maxdepth 1 -type d -exec basename {} \; | sort -t. -k1,1n -k2,2n -k3,3n | tail -n 1)"
  [[ -n "$latest" ]] || return 1
  printf '%s/%s\n' "$root" "$latest"
}
BASELINE_DIR="${API_BASELINE_DIR:-}"
if [[ -z "${BASELINE_DIR}" ]]; then
  base_root="$(cd ../.. && pwd)/mbt-platforms/api-baselines/hermes"
  if ! BASELINE_DIR="$(resolve_latest_baseline "$base_root")"; then
    common_dir="$(git rev-parse --path-format=absolute --git-common-dir 2>/dev/null || true)"
    primary_root="${common_dir%/.git}"
    if [[ -n "$primary_root" ]]; then
      alt_root="$(cd "$primary_root/../.." && pwd)/mbt-platforms/api-baselines/hermes"
      BASELINE_DIR="$(resolve_latest_baseline "$alt_root" || printf '%s\n' "$base_root")"
    else
      BASELINE_DIR="$base_root"
    fi
  fi
fi
if [[ -x ./scripts/api-snapshot.sh && -d "${BASELINE_DIR}" ]]; then
  ./scripts/api-snapshot.sh diff "${BASELINE_DIR}" || fail=1
fi

echo "==> 4. examples/mvp_smoke"
./scripts/hermes-build.sh run examples/mvp_smoke || fail=1

echo "==> 5. examples/shermes_aot (Static Hermes AOT SHUnit, JIT off)"
./scripts/hermes-build.sh run examples/shermes_aot || fail=1

if [[ "$(uname -s)" == "Darwin" ]] && command -v xcrun >/dev/null 2>&1; then
  echo "==> 6a. examples/swift_app_module (Pure Swift Node-API Application Module)"
  ./examples/swift_app_module/build-addon.sh >/dev/null && ./scripts/hermes-build.sh run examples/swift_app_module || fail=1
fi

echo "==> 6b. examples/mbt_app_module (Pure MoonBit .node Addon + MBTHBC01 Zero-Copy Trailer)"
./examples/mbt_app_module/build-addon.sh >/dev/null && ./scripts/hermes-build.sh run examples/mbt_app_module || fail=1

DBG_KIT="$(HERMES_DEBUGGER=1 python3 -c 'import scripts.prebuild as p, os; t=p.detect_target(); print(p.find_kit_dir(os.getcwd(), t) or "")' 2>/dev/null || true)"
if [[ -n "${DBG_KIT}" && -f "${DBG_KIT}/kit.json" ]]; then
  echo "==> 6c. debugger & heap-snapshot unit tests (${DBG_KIT##*/})"
  HERMES_DEBUGGER=1 ./scripts/hermes-build.sh test || fail=1
fi

if [[ "${RUN_CONSUMER}" -eq 1 ]]; then
  echo "==> 7. packed SDK consumer smoke"
  ./scripts/test-sdk-consumer.sh || fail=1
fi

exit "${fail}"
