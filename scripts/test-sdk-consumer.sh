#!/usr/bin/env bash
# Unpack _release/hermes-<ver>.tar.gz into an isolated temp workspace and verify a standalone consumer app.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

ROOT="$(pwd)"

# Run a module's pure-MoonBit prebuild hook the way `moon` does (MOON_MOD names the module).
run_prebuild() {
  local mod_root="$1"
  shift
  MOON_MOD="${mod_root}/moon.mod" moon run -q --target-dir "${mod_root}/_build/prebuild-cli" \
    "${mod_root}/scripts/prebuild.mbtx" -- "$@"
}

KIT_DIR="$(run_prebuild "${ROOT}" --kit-dir)"
if [[ -z "${KIT_DIR}" || ! -f "${KIT_DIR}/kit.json" ]]; then
  echo "error: no prebuilt hermes-kit found for host target; run ./scripts/hermes-build.sh kit first" >&2
  exit 1
fi

WORK="$(mktemp -d "${TMPDIR:-/tmp}/hermes-sdk-consumer.XXXXXX")"
PATH_WORK="$(mktemp -d "${TMPDIR:-/tmp}/hermes-path-consumer.XXXXXX")"
trap 'rm -rf "${WORK}" "${PATH_WORK}"' EXIT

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

# Query `HERMES_SHERMES_BIN` and `HERMES_SHUNIT_CC_FLAGS` from packed SDK's `prebuild.mbtx`!
PREBUILD_JSON="$(HERMES_KIT_DIR="${KIT_DIR}" run_prebuild "${WORK}/${SDK}")"
eval "$(
  node - "${PREBUILD_JSON}" <<'JS'
const out = JSON.parse(process.argv[2]);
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

# Regression 1: isolated consumer (`cwd != repoRoot`, no `/.mooncakes/`, `moon.work` >3 levels above SDK)
PATH_SDK="${PATH_WORK}/vendor/deep/nested/sdk"
PATH_APP="${PATH_WORK}/path-app"
mkdir -p "$(dirname "${PATH_SDK}")" "${PATH_APP}"
cp -R "${WORK}/${SDK}" "${PATH_SDK}"

cat > "${PATH_APP}/path_aot.ts" <<'EOF'
const tag: string = "path-aot-ok";
tag;
EOF

"${SHERMES_BIN}" -O -parse-ts -transform-ts -Xes6-block-scoping \
  -exported-unit=path_aot -emit-c -o "${PATH_APP}/path_aot.c" "${PATH_APP}/path_aot.ts"
printf '\n#include "mbt_shunit.h"\nMBT_HERMES_EXPORT_SH_UNIT(path_aot)\n' >> "${PATH_APP}/path_aot.c"

cat > "${PATH_WORK}/moon.work" <<'EOF'
members = [
  "vendor/deep/nested/sdk",
  "path-app",
]
EOF

cat > "${PATH_APP}/moon.mod" <<'EOF'
name = "demo/hermes-path-consumer"
version = "0.1.0"
import {
  "opraying/hermes@0.1.0",
}
preferred_target = "native"
supported_targets = "native"
EOF

cat > "${PATH_APP}/moon.pkg" <<EOF
import {
  "opraying/hermes/HermesRuntime",
  "opraying/hermes/HostSession",
}

supported_targets = "native"

options(
  "is-main": true,
  "native-stub": [ "path_aot.c" ],
  link: {
    "native": {
      "stub-cc-flags": "${SHUNIT_CFLAGS}",
    },
  },
)
EOF

cat > "${PATH_APP}/main.mbt" <<'EOF'
fn main {
  if !@HermesRuntime.has_sh_unit("path_aot") {
    abort("expected path_aot SHUnit to auto-register for cwd/path consumer")
  }
  let sess = @HostSession.Session::new(config=@HermesRuntime.Config::watchos()) catch {
    err => abort("path consumer session failed: \{err}")
  }
  let res = (sess.boot_guest(StaticUnitName(name="path_aot")).to_string_strict()) catch {
    err => abort("path consumer boot failed: \{err}")
  }
  if res != "path-aot-ok" {
    abort("unexpected path SHUnit result: \{res}")
  }
  sess.close()
  println("path-consumer verified: \{res}")
}
EOF

(
  cd "${PATH_APP}"
  HERMES_KIT_DIR="${KIT_DIR}" node - "${PATH_SDK}" <<'JS'
const assert = require("node:assert/strict");
const { spawnSync } = require("node:child_process");

const sdk = process.argv[2];
const script = `${sdk}/scripts/prebuild.mbtx`;
{
  const res = spawnSync("moon", ["run", "-q", "--target-dir", `${sdk}/_build/prebuild-cli`, script], {
    env: { ...process.env, MOON_MOD: `${sdk}/moon.mod` },
    encoding: "utf8",
  });
  assert.equal(res.status, 0, `${script} exited ${res.status}: ${res.stderr}`);
  assert.equal(res.stderr, "", `${script} emitted unexpected stderr: ${res.stderr}`);
  const cfg = JSON.parse(res.stdout);
  const flags = (cfg.link_configs || [])[0]?.link_flags || "";
  assert.ok(
    flags.includes("mbt_hermes_shunit_anchor_path_aot"),
    `${script} missed path_aot anchor in link_flags: ${flags}`,
  );
}
JS
  export HERMES_KIT_DIR="${KIT_DIR}"
  moon check --deny-warn --target native
  moon run . --target native
)

# Regression 2 & 3: `MBT_TARGET=windows-x86_64` (with & without kit) and `MBT_TARGET=js` silent no-op (0 stderr bytes)
(
  cd "${PATH_APP}"
  EMPTY_HOME="${PATH_WORK}/empty-home"
  mkdir -p "${EMPTY_HOME}"
  env -u HERMES_KIT_DIR -u HERMES_KIT_ROOT -u HERMES_TARGET -u OBJC2_TARGET -u LINUX_TARGET -u WIN32_TARGET \
    node - "${PATH_SDK}" "${EMPTY_HOME}" <<'JS'
const assert = require("node:assert/strict");
const { spawnSync } = require("node:child_process");

const sdk = process.argv[2];
const script = `${sdk}/scripts/prebuild.mbtx`;
const emptyHome = process.argv[3];
// Compile once with the real HOME (moon needs its toolchain), then run with each case's env.
const build = spawnSync("moon", ["run", "-q", "--build-only", "--target-dir", `${sdk}/_build/prebuild-cli`, script], {
  encoding: "utf8",
});
assert.equal(build.status, 0, `${script} failed to build: ${build.stderr}`);
const wasm = JSON.parse(build.stdout).artifacts_path[0];
const cases = [
  { tgt: "windows-x86_64", env: { ...process.env, MBT_TARGET: "windows-x86_64" }, expectNoop: false },
  { tgt: "windows-x86_64", env: { ...process.env, HOME: emptyHome, MBT_TARGET: "windows-x86_64" }, expectNoop: true },
  { tgt: "js", env: { ...process.env, MBT_TARGET: "js" }, expectNoop: true },
];

for (const c of cases) {
  {
    const res = spawnSync("moonrun", [wasm, "--"], {
      env: { ...c.env, MOON_MOD: `${sdk}/moon.mod` },
      encoding: "utf8",
    });
    assert.equal(res.status, 0, `${script} (${c.tgt}) exited ${res.status}: ${res.stderr}`);
    assert.equal(res.stderr, "", `${script} (${c.tgt}) expected 0 stderr bytes, got: ${res.stderr}`);
    const cfg = JSON.parse(res.stdout);
    assert.equal(cfg.vars?.HERMES_TARGET, c.tgt);
    if (c.expectNoop) {
      assert.equal(cfg.vars?.HERMES_SHERMES_BIN, "");
      assert.equal((cfg.link_configs || []).length, 0);
    }
  }
}
JS
)
echo "==> test-sdk-consumer: ok"
