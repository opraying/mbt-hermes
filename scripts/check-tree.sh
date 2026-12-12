#!/usr/bin/env bash
# Verify tree, ABI header sync, Perceus handle rules, and path-hygiene invariants.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

fail=0

# 1. Pure-C99 ABI header must stay byte-identical between kit/ and HermesRuntime/
if ! cmp -s kit/hermes_kit_abi.h HermesRuntime/hermes_kit_abi.h || ! cmp -s kit/hermes_kit_abi.h HermesRuntime/include/hermes_kit_abi.h; then
  echo "error: kit/hermes_kit_abi.h and HermesRuntime copies drifted; run ./scripts/hermes-build.sh generate" >&2
  fail=1
fi

# 2. Managed external object shells MUST NEVER carry #external in HermesRuntime/ffi.mbt
if grep -E -B1 'priv type (RuntimeBox|ValueBox|HbcBox|CdpBox|CdpStateBox|SerializedBox)' HermesRuntime/ffi.mbt | grep -q '#external'; then
  echo "error: Managed Box types must not be annotated #external (suppresses Perceus moonbit_decref)" >&2
  fail=1
fi

# 3. Verify Static Hermes headers exist in HermesRuntime/include/
if [[ ! -f HermesRuntime/include/hermes/VM/static_h.h || ! -f HermesRuntime/include/libhermesvm-config.h ]]; then
  echo "error: Static Hermes headers missing under HermesRuntime/include/" >&2
  fail=1
fi

# 4. Ensure no machine-local paths leaked into tracked files
local_pat="/""Users/"
if grep -RIn --exclude=check-tree.sh --exclude-dir=.git --exclude-dir=_build --exclude-dir=_cache --exclude-dir=_release --exclude-dir=.direnv "${local_pat}" . >/dev/null 2>&1; then
  echo "error: machine-local home path leaked into repository:" >&2
  grep -RIn --exclude=check-tree.sh --exclude-dir=.git --exclude-dir=_build --exclude-dir=_cache --exclude-dir=_release --exclude-dir=.direnv "${local_pat}" . >&2 || true
  fail=1
fi

# 5. Enforce 100% consumer-neutral engine boundary (no downstream product names in opraying/hermes)
brand_pat="holt"
if grep -RIn -i --exclude=check-tree.sh --exclude-dir=.git --exclude-dir=_build --exclude-dir=_cache --exclude-dir=_release --exclude-dir=.direnv --exclude-dir=examples "${brand_pat}" . >/dev/null 2>&1; then
  echo "error: downstream consumer branding leaked into generic opraying/hermes repository:" >&2
  grep -RIn -i --exclude=check-tree.sh --exclude-dir=.git --exclude-dir=_build --exclude-dir=_cache --exclude-dir=_release --exclude-dir=.direnv --exclude-dir=examples "${brand_pat}" . >&2 || true
  fail=1
fi

if [[ "${fail}" -ne 0 ]]; then
  exit 1
fi
echo "check-tree: ok"
