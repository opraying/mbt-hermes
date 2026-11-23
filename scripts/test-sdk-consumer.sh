#!/usr/bin/env bash
# Unpack _release/hermes-<ver>.tar.gz into an isolated temp workspace and verify a standalone consumer app.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

ROOT="$(pwd)"
KIT_DIR="$(python3 -c 'import scripts.prebuild as p, os; t=p.detect_target(); print(p.find_kit_dir(os.getcwd(), t) or "")')"
if [[ -z "${KIT_DIR}" || ! -f "${KIT_DIR}/kit.json" ]]; then
  echo "error: no prebuilt hermes-kit found for host target; run ./scripts/hermes-build.sh kit first" >&2
  exit 1
fi

WORK="$(mktemp -d "${TMPDIR:-/tmp}/hermes-sdk-consumer.XXXXXX")"
trap 'rm -rf "${WORK}"' EXIT

./scripts/pack-sdk.sh --check
TARBALL="$(ls -1 "${ROOT}"/_release/hermes-*.tar.gz | tail -1)"
SDK="$(basename "${TARBALL}" .tar.gz)"
tar -xzf "${TARBALL}" -C "${WORK}"

for forbidden in kit examples; do
  if [[ -e "${WORK}/${SDK}/${forbidden}" ]]; then
    echo "error: packed SDK leaked ${forbidden}/" >&2
    exit 1
  fi
done

APP="${WORK}/hermes-mini-consumer"
mkdir -p "${APP}"

# Query `HERMES_SHERMES_BIN` and `HERMES_SHUNIT_CC_FLAGS` from packed SDK's `prebuild.mjs`!
eval "$(
  HERMES_KIT_DIR="${KIT_DIR}" node - "${WORK}/${SDK}/scripts/prebuild.mjs" <<'JS'
const { execFileSync } = require("node:child_process");
const out = JSON.parse(execFileSync(process.execPath, [process.argv[2]], { encoding: "utf8" }));
const v = out.vars || {};
console.log(`SHERMES_BIN=${JSON.stringify(v.HERMES_SHERMES_BIN || "")}`);
console.log(`SHUNIT_CFLAGS=${JSON.stringify(v.HERMES_SHUNIT_CC_FLAGS || "")}`);
JS
)"

cat > "${APP}/consumer_aot.ts" <<'EOF'
const tag: string = "aot-ok";
tag;
EOF

"${SHERMES_BIN}" -O -parse-ts -transform-ts -Xes6-block-scoping \
  -exported-unit=consumer_aot -emit-c -o "${APP}/consumer_aot.c" "${APP}/consumer_aot.ts"
printf '\n#include "mbt_shunit.h"\nMBT_HERMES_EXPORT_SH_UNIT(consumer_aot)\n' >> "${APP}/consumer_aot.c"

cat > "${WORK}/moon.work" <<EOF
members = [
  "${SDK}",
  "hermes-mini-consumer",
]
EOF

cat > "${APP}/moon.mod" <<'EOF'
name = "demo/hermes-mini-consumer"
version = "0.1.0"
import {
  "opraying/hermes@0.1.0",
}
preferred_target = "native"
supported_targets = "native"
EOF

cat > "${APP}/moon.pkg" <<EOF
import {
  "opraying/hermes/HermesRuntime",
  "opraying/hermes/HostSession",
}

supported_targets = "native"

options(
  "is-main": true,
  "native-stub": [ "consumer_aot.c" ],
  link: {
    "native": {
      "stub-cc-flags": "${SHUNIT_CFLAGS}",
    },
  },
)
EOF

cat > "${APP}/main.mbt" <<'EOF'
fn main {
  run() catch {
    err => abort("consumer failed: \{err}")
  }
}

fn run() -> Unit raise @HermesRuntime.HermesError {
  if !@HermesRuntime.has_sh_unit("consumer_aot") {
    abort("expected consumer_aot SHUnit to auto-register without bridge.c")
  }
  let sess = @HostSession.Session::new(config=@HermesRuntime.Config::watchos())
  let aot_v1 = sess.boot_guest(StaticUnitName(name="consumer_aot")).to_string_strict()
  let aot_v2 = sess.reload().to_string_strict()
  if aot_v1 != "aot-ok" || aot_v2 != "aot-ok" {
    abort("unexpected SHUnit result: \{aot_v1} / \{aot_v2}")
  }
  sess.close()

  let rt = @HermesRuntime.Runtime::new()
  rt.install_namespace("$host", ["upper"], slot=0, (_slot, _ord, ctx) => {
    ctx.ret_string("OK:\{ctx.arg_string(0)}")
  })
  let out = rt.eval(
    "const x: string = $host.upper('sdk-consumer'); x;",
    typescript=true,
  )
  if out.to_string_strict() != "OK:sdk-consumer" {
    abort("unexpected result")
  }
  println("sdk-consumer verified: \{out.to_string_strict()}:shunit=\{aot_v2}")
  rt.close()
}
EOF

(
  cd "${APP}"
  export HERMES_KIT_DIR="${KIT_DIR}"
  moon check --deny-warn --target native
  moon run . --target native
)
echo "==> test-sdk-consumer: ok"
