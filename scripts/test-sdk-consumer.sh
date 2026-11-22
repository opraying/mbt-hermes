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

cat > "${APP}/moon.pkg" <<'EOF'
import {
  "opraying/hermes/HermesRuntime",
}

supported_targets = "native"

options(
  "is-main": true,
)
EOF

cat > "${APP}/main.mbt" <<'EOF'
fn main {
  run() catch {
    err => abort("consumer failed: \{err}")
  }
}

fn run() -> Unit raise @HermesRuntime.HermesError {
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
  println("sdk-consumer verified: \{out.to_string_strict()}")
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
