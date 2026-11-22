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

echo "==> 2. host unit tests"
./scripts/hermes-build.sh test || fail=1

echo "==> 3. whole-module moon check (one moon process)"
./scripts/hermes-build.sh check || fail=1

echo "==> 4. examples/mvp_smoke"
./scripts/hermes-build.sh run examples/mvp_smoke || fail=1

echo "==> 5. examples/shermes_aot (Static Hermes AOT SHUnit, JIT off)"
./scripts/hermes-build.sh run examples/shermes_aot || fail=1

if [[ "$(uname -s)" == "Darwin" ]] && command -v xcrun >/dev/null 2>&1; then
  echo "==> 6a. examples/swift_app_module (Pure Swift Node-API Application Module)"
  ./examples/swift_app_module/build-addon.sh >/dev/null && ./scripts/hermes-build.sh run examples/swift_app_module || fail=1
fi

echo "==> 6b. examples/mbt_app_module (Pure MoonBit .node Addon + HOLTHBC1 Zero-Copy Trailer)"
./examples/mbt_app_module/build-addon.sh >/dev/null && ./scripts/hermes-build.sh run examples/mbt_app_module || fail=1

if [[ "${RUN_CONSUMER}" -eq 1 ]]; then
  echo "==> 7. packed SDK consumer smoke"
  ./scripts/test-sdk-consumer.sh || fail=1
fi

exit "${fail}"
