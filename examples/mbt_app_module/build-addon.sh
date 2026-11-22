#!/usr/bin/env bash
# Build a standalone runtime-loadable `.node` native addon written in 100% pure
# MoonBit (`opraying/hermes/NapiAddon`, zero C files in user plugin!), with full
# symbol isolation so the plugin's MoonBit runtime never collides with the Host Runner's!
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"
WS_DIR="${REPO_ROOT}/_cache/mbt_app_module/plugin_ws"
OUT_NODE="${REPO_ROOT}/_cache/mbt_app_module/mbt_native_plugin.node"

mkdir -p "${WS_DIR}/plugin"
rm -f "${WS_DIR}/moon.mod.json"

cat > "${WS_DIR}/moon.work" <<EOF
members = [
  ".",
  "${REPO_ROOT}",
]
EOF

cat > "${WS_DIR}/moon.mod" <<'EOF'
name = "demo/mbt-native-plugin"
version = "0.1.0"
import {
  "opraying/hermes@0.1.0",
}
preferred_target = "native"
supported_targets = "native"
EOF

cat > "${WS_DIR}/plugin/moon.pkg" <<'EOF'
import {
  "opraying/hermes/NapiAddon",
}

pkgtype(kind: "foreign_library")
supported_targets = "native"
EOF

cat > "${WS_DIR}/plugin/plugin.mbt" <<'EOF'
///|
fn fnv1a_u32(data : Bytes) -> Int {
  let mut h = 0x811c9dc5U
  for b in data {
    h = (h ^ b.to_uint()) * 0x01000193U
  }
  (h & 0x7fffffffU).reinterpret_as_int()
}

///|
fn init {
  @NapiAddon.register_plugin(ex => {
    ex.set_string("runtime", "MoonBit-NapiAddon-v10")
    ex.def_fn("greetNative", call => {
      let who = call.arg_string(0)
      call.ret_string("MoonBit .node plugin greets \{who} 🚀")
    })
    ex.def_fn("hashBytes", call => {
      let raw = call.arg_bytes(0)
      call.ret_int(fnv1a_u32(raw))
    })
    ex.def_fn("asyncCompute", call => {
      let x = call.arg_int(0)
      call.ret_resolved_promise_int(x * x + 1)
    })
  })
}
EOF

(cd "${WS_DIR}" && moon build --target native --release plugin >/dev/null)

ARCHIVE="$(find "${WS_DIR}/_build" -name 'libplugin.a' -o -name 'plugin.a' | head -n 1)"
LIBRT="$(find "${WS_DIR}/_build" -name 'libruntime.a' | head -n 1)"
if [[ -z "${ARCHIVE}" ]]; then
  echo "error: plugin archive not found under ${WS_DIR}/_build" >&2
  exit 1
fi

CC_BIN="${CC:-cc}"
if [[ "$(uname -s)" == "Darwin" ]]; then
  "${CC_BIN}" -shared -o "${OUT_NODE}" \
    -Wl,-force_load,"${ARCHIVE}" \
    ${LIBRT:+"${LIBRT}"} \
    -Wl,-undefined,dynamic_lookup \
    -Wl,-exported_symbol,_napi_register_module_v1 \
    -lm
else
  VER_MAP="${WS_DIR}/napi_exports.map"
  cat > "${VER_MAP}" <<'EOF'
{
  global: napi_register_module_v1;
  local: *;
};
EOF
  "${CC_BIN}" -shared -o "${OUT_NODE}" \
    -Wl,--whole-archive "${ARCHIVE}" -Wl,--no-whole-archive \
    ${LIBRT:+"${LIBRT}"} \
    -Wl,--version-script="${VER_MAP}" \
    -lm -ldl -lpthread
fi

echo "${OUT_NODE}"
