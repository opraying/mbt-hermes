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
priv struct NativeCounter {
  mut value : Int
}

///|
let counter_key : @NapiAddon.WrapKey[NativeCounter] = @NapiAddon.WrapKey::new(
  lower=0x4D42545F434E5431UL,
  upper=0x9988776655443322UL,
)

///|
fn fnv1a_u32(data : Bytes) -> Int {
  let mut h = 0x811c9dc5U
  for b in data {
    h = (h ^ b.to_uint()) * 0x01000193U
  }
  (h & 0x7fffffffU).reinterpret_as_int()
}

///|
let env_cleanups : Ref[Int] = Ref(0)

///|
fn init {
  @NapiAddon.register_plugin(ex => {
    ex.on_cleanup(fn() { env_cleanups.val += 1 })
    ex.set_string("runtime", "MoonBit-NapiAddon-v10")
    ex.def_fn("cleanupCount", call => {
      call.ret_int(env_cleanups.val)
    })
    ex.def_fn("greetNative", call => {
      let who = call.arg_string(0)
      call.ret_string("MoonBit .node plugin greets \{who} 🚀")
    })
    ex.def_fn("hashBytes", call => {
      let raw = call.arg_bytes(0)
      call.ret_int(fnv1a_u32(raw))
    })
    ex.def_fn("hashArgsView", call => {
      let env = call.env()
      let all = call.args()
      let bv = call.arg_bytes_view(0)
      let mut acc = all.length()
      for b in bv {
        acc += b.to_int()
      }
      ignore(env)
      call.ret_int(acc)
    })
    // Zero-copy external Uint8Array + zero-copy in-place write into caller buffer!
    ex.def_fn("fillAndPin", call => {
      ignore(call.write_into_arg_bytes(0, b"\xDE\xAD\xBE\xEF"[:]))
      call.ret_external_bytes(b"\xCA\xFE\xBA\xBE")
    })
    // Type-tagged native handle (`WrapKey[NativeCounter]`) with spoofing protection!
    ex.def_fn("createCounter", call => {
      let env = call.env()
      let init_v = call.arg_int(0)
      let obj = env.new_object()
      counter_key.wrap(env, obj, { value: init_v })
      call.ret(obj)
    })
    ex.def_fn("bumpCounter", call => {
      let env = call.env()
      let ctr = counter_key.unwrap(env, call.arg(0))
      ctr.value += call.arg_int(1)
      call.ret_int(ctr.value)
    })
    // True background `spawn_async` (`napi_create_async_work`) + `ThreadsafeFunction`!
    ex.def_fn("asyncCompute", call => {
      let env = call.env()
      let x = call.arg_int(0)
      let prom = env.spawn_async(
        name="PluginSquare",
        fn() { Ok(x * x + 1) },
        fn(cenv, ans) { cenv.int(ans) },
      )
      call.ret(prom)
    })
    ex.def_fn("emitStream", call => {
      let env = call.env()
      let cb = call.arg(0)
      let tsfn = env.create_threadsafe_function(cb, name="PluginStream", fn(cenv, js_cb, msg : String) {
        ignore(js_cb.call(cenv, args=[cenv.string(msg)]) catch { _ => cenv.undefined() })
      })
      ignore(tsfn.call("tick-1"))
      ignore(tsfn.call("tick-2"))
      tsfn.release()
      call.ret_bool(true)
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
