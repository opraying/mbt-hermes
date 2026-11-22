import Foundation

// Pure Swift Node-API (N-API v10) Application Module — zero `PhValue`, zero
// `HOLT_METHOD` preprocessor macros, zero JSON-in-string serialization!
//
// Directly constructs real JS Objects, TypedArrays (`Uint8Array`), booleans,
// UTF-8/UTF-16 strings, and throws real JS `TypeError`s via `node_api.h`.

nonisolated(unsafe) private var clipboardText: String = "initial-swift-pasteboard"
nonisolated(unsafe) private var changeCount: Int32 = 1

private func napiString(_ env: napi_env, _ text: String) -> napi_value? {
  var result: napi_value?
  text.withCString { ptr in
    _ = napi_create_string_utf8(env, ptr, text.utf8.count, &result)
  }
  return result
}

private let getStringCb: napi_callback = { env, _ in
  guard let env else { return nil }
  return napiString(env, clipboardText)
}

private let setStringCb: napi_callback = { env, info in
  guard let env, let info else { return nil }
  var argc: Int = 1
  var arg0: napi_value?
  _ = napi_get_cb_info(env, info, &argc, &arg0, nil, nil)
  var vtype = napi_undefined
  if argc < 1 || arg0 == nil || napi_typeof(env, arg0, &vtype) != napi_ok || vtype != napi_string {
    _ = napi_throw_type_error(env, "ERR_CLIPBOARD_ARG", "Clipboard.setString expects a string")
    return nil
  }
  var len: Int = 0
  _ = napi_get_value_string_utf8(env, arg0, nil, 0, &len)
  var buf = [CChar](repeating: 0, count: len + 1)
  _ = napi_get_value_string_utf8(env, arg0, &buf, len + 1, &len)
  clipboardText = String(cString: buf)
  changeCount += 1
  var out: napi_value?
  _ = napi_create_int32(env, changeCount, &out)
  return out
}

/// Returns a rich native JS Object `{ text, changeCount, utf8: Uint8Array, engine: "Swift-NAPI" }`
/// — impossible in the legacy `PhValue` protocol without JSON-in-string hacks!
private let snapshotCb: napi_callback = { env, _ in
  guard let env else { return nil }
  var obj: napi_value?
  _ = napi_create_object(env, &obj)

  if let textVal = napiString(env, clipboardText) {
    _ = napi_set_named_property(env, obj, "text", textVal)
  }
  var countVal: napi_value?
  _ = napi_create_int32(env, changeCount, &countVal)
  if let countVal {
    _ = napi_set_named_property(env, obj, "changeCount", countVal)
  }
  if let engineVal = napiString(env, "Swift-NAPI-v10") {
    _ = napi_set_named_property(env, obj, "engine", engineVal)
  }

  let utf8Bytes = Array(clipboardText.utf8)
  var rawPtr: UnsafeMutableRawPointer?
  var ab: napi_value?
  _ = napi_create_arraybuffer(env, utf8Bytes.count, &rawPtr, &ab)
  if let rawPtr, !utf8Bytes.isEmpty {
    utf8Bytes.withUnsafeBytes { src in
      if let base = src.baseAddress {
        rawPtr.copyMemory(from: base, byteCount: utf8Bytes.count)
      }
    }
  }
  var u8View: napi_value?
  if let ab {
    _ = napi_create_typedarray(env, napi_uint8_array, utf8Bytes.count, ab, 0, &u8View)
  }
  if let u8View {
    _ = napi_set_named_property(env, obj, "utf8", u8View)
  }
  return obj
}

private func defineMethod(_ env: napi_env, _ exports: napi_value, _ name: String, _ cb: @escaping napi_callback) {
  var fnVal: napi_value?
  name.withCString { cName in
    _ = napi_create_function(env, cName, name.utf8.count, cb, nil, &fnVal)
    if let fnVal {
      _ = napi_set_named_property(env, exports, cName, fnVal)
    }
  }
}

/// Standard Node-API module entrypoint (`napi_register_module_v1`):
/// works BOTH when dynamically loaded as `.node`/`.dylib` AND when statically registered!
@_cdecl("napi_register_module_v1")
public func swiftClipboardRegister(env: napi_env?, exports: napi_value?) -> napi_value? {
  guard let env, let exports else { return exports }
  defineMethod(env, exports, "getString", getStringCb)
  defineMethod(env, exports, "setString", setStringCb)
  defineMethod(env, exports, "snapshot", snapshotCb)
  return exports
}
