#!/usr/bin/env bash
# Compile ClipboardModule.swift into a standard Node-API `.node` dynamic addon on macOS.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/../.."

OUT_DIR="_cache/swift_app_module"
mkdir -p "${OUT_DIR}"
OUT_NODE="${OUT_DIR}/swift_clipboard.node"

SDK_PATH="$(xcrun --sdk macosx --show-sdk-path)"
xcrun swiftc \
  -O \
  -sdk "${SDK_PATH}" \
  -emit-library \
  -import-objc-header examples/swift_app_module/napi_bridge.h \
  -I HermesRuntime/include \
  -Xlinker -undefined -Xlinker dynamic_lookup \
  examples/swift_app_module/ClipboardModule.swift \
  -o "${OUT_NODE}"

printf '%s\n' "${OUT_NODE}"
