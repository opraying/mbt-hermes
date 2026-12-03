// MoonBit native bindings for the Hermes JavaScript/TypeScript engine
// (HBC bytecode, UTF-16 zero-transcode strings, Baseline JIT, Static Hermes SHUnit AOT).
//
// Shipping: BUILD.md ("Shipping"). Packaging filter: .moonignore.

name = "opraying/hermes"

version = "0.1.6"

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

// Per-target static kit link flags from deps/hermes-kit/<target>/kit.json.
// Uses Node.js (.mjs) so Windows, macOS, and Linux hosts work without Python on Windows;
// scripts/prebuild.py stays in lockstep for CLI helpers.

options(
  "--moonbit-unstable-prebuild": "scripts/prebuild.mjs",
)
