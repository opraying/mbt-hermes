// MoonBit native bindings for the Hermes JavaScript/TypeScript engine
// (HBC bytecode, UTF-16 zero-transcode strings, Baseline JIT, Static Hermes SHUnit AOT).
//
// Shipping: BUILD.md ("Shipping"). Packaging filter: .moonignore.

name = "opraying/hermes"

version = "0.2.4"

repository = "https://github.com/opraying/mbt-hermes"

readme = "README.md"

license = "Apache-2.0"

keywords = [
  "hermes",
  "javascript",
  "typescript",
  "jsi",
  "napi",
  "shermes",
  "bytecode",
  "jit",
  "moonbit",
]

preferred_target = "native"

supported_targets = "native"

description = "Hermes JS/TS/HBC/SHUnit native runtime bindings for MoonBit (macOS, iOS, visionOS, watchOS, Android, Linux, Windows)"

import {
  "opraying/host-value@0.3.0",
}

// Per-target static kit link flags from deps/hermes-kit/<target>/kit.json.
// Pure MoonBit (.mbtx) run by `moon` itself, so consumers need neither Node.js nor Python.
// CLI helpers (hermes-build.sh env, ci.sh) run the same script via `moon run` and read its JSON.

options(
  "--moonbit-unstable-prebuild": "scripts/prebuild.mbtx",
)
