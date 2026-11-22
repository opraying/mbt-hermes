#!/usr/bin/env bash
# Scaffold a minimal runnable MoonBit + Hermes app under examples/<name>/.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

if [[ $# -ne 1 || -z "$1" ]]; then
  echo "Usage: ./scripts/new-app.sh <name>" >&2
  exit 1
fi

NAME="$1"
DIR="examples/${NAME}"
if [[ -e "${DIR}" ]]; then
  echo "error: ${DIR} already exists" >&2
  exit 1
fi

mkdir -p "${DIR}"

cat > "${DIR}/moon.pkg" <<'EOF'
import {
  "opraying/hermes/HermesRuntime",
}

supported_targets = "native"

options(
  "is-main": true,
)
EOF

cat > "${DIR}/main.mbt" <<'EOF'
fn main {
  let rt = @HermesRuntime.Runtime::new() catch { err => abort("\{err}") }
  let v = rt.eval("1 + 2", typescript=true) catch { err => abort("\{err}") }
  println(v.to_int() catch { err => abort("\{err}") })
  rt.close()
}
EOF

echo "Scaffolded ${DIR} — run with: ./scripts/hermes-build.sh run ${DIR}"
