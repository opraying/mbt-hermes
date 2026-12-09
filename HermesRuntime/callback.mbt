// Host callbacks & high-throughput ordinal / integer fast-path lanes.
//
// Invariants:
//   - Callback slots never retain `RuntimeBox` at rest (zero RC cycles!).
//   - Raising any `HermesError` inside a MoonBit host callback automatically
//     throws a real JavaScript `Error` into the active Hermes frame via
//     `mbt_hermes_ctx_throw`.

///|
/// Stack-scoped host callback frame providing zero-box argument readers and return setters.
///
/// Only valid for the duration of the callback invocation.
///
/// `#valtype`: passed by value (three scalars), so dispatching a host call
/// allocates no MoonBit heap object for the frame.
#valtype
pub struct CallContext {
  priv shell_addr : UInt64
  priv raw : UInt64
  priv argc_ : Int32
}

///|
/// Obtain a managed `Runtime` handle for the active VM inside a callback without
/// needing to capture `rt` in the callback closure.
pub fn CallContext::runtime(self : CallContext) -> Runtime {
  Runtime(mbt_hermes_retain_shell(self.shell_addr))
}

///|
pub fn CallContext::argc(self : CallContext) -> Int32 {
  self.argc_
}

///|
pub fn CallContext::arg_type(self : CallContext, index : Int32) -> ValueType {
  code_to_value_type(mbt_hermes_ctx_arg_typeof(self.raw, index))
}

///|
pub fn CallContext::arg_is_bytes_view(
  self : CallContext,
  index : Int32,
) -> Bool {
  mbt_hermes_ctx_arg_is_bytes_view(self.raw, index) != 0
}

///|
/// Return `true` iff argument `index` is `undefined`, `null`, `boolean`, `number`,
/// `string`, or a bytes view (`ArrayBuffer`/`TypedArray`/`DataView`) — rejecting
/// plain JS objects/arrays without triggering guest `toString` / `valueOf` coercion.
pub fn CallContext::arg_is_strict_value(
  self : CallContext,
  index : Int32,
) -> Bool {
  mbt_hermes_ctx_arg_is_strict(self.raw, index) != 0
}

///|
/// Live byte length of a bytes-view argument, re-inspecting the JS view so
/// detached or resized buffers are detected immediately.
pub fn CallContext::arg_byte_length(
  self : CallContext,
  index : Int32,
) -> Int32 raise HermesError {
  let n = mbt_hermes_ctx_arg_byte_len(self.raw, index)
  if n < 0 {
    raise TypeError(
      message="expected ArrayBuffer, TypedArray, or DataView at arg \{index}",
    )
  }
  n
}

///|
pub fn CallContext::arg_bool(self : CallContext, index : Int32) -> Bool {
  mbt_hermes_ctx_arg_bool(self.raw, index) != 0
}

///|
pub fn CallContext::arg_double(self : CallContext, index : Int32) -> Double {
  mbt_hermes_ctx_arg_f64(self.raw, index)
}

///|
pub fn CallContext::arg_int(self : CallContext, index : Int32) -> Int32 {
  mbt_hermes_ctx_arg_i32(self.raw, index)
}

///|
/// Read argument `index` directly into a MoonBit UTF-16LE `String` without boxing a `Value` root.
pub fn CallContext::arg_string(self : CallContext, index : Int32) -> String {
  mbt_hermes_ctx_arg_string(self.raw, index)
}

///|
/// Copy the byte slice `[byteOffset .. byteOffset + byteLength)` of an `ArrayBuffer`,
/// `TypedArray`, or `DataView` argument without boxing a `Value` root.
pub fn CallContext::arg_bytes(self : CallContext, index : Int32) -> Bytes {
  mbt_hermes_ctx_arg_bytes(self.raw, index)
}

///|
/// Copy `src` directly into a writable JS `ArrayBuffer` / `TypedArray` / `DataView` argument
/// (honoring `byteOffset` and checking bounds).
pub fn CallContext::copy_into_arg_bytes(
  self : CallContext,
  index : Int32,
  src : Bytes,
) -> Unit raise HermesError {
  let rc = mbt_hermes_ctx_arg_copy_into(self.raw, index, src)
  if rc != 0 {
    raise status_to_error(
      rc, "copy_into_arg_bytes failed (not a bytes view or buffer too small)",
    )
  }
}

///|
/// Write `src` into a writable JS output buffer argument and return the number of bytes written.
pub fn CallContext::write_output_bytes(
  self : CallContext,
  index : Int32,
  src : Bytes,
) -> Int32 raise HermesError {
  self.copy_into_arg_bytes(index, src)
  src.length()
}

///|
/// Zero-copy `(raw_data_ptr, byte_length)` inspection of bytes-view argument `index`
/// (`ArrayBuffer`, `TypedArray`, or `DataView`, honoring `byteOffset`) without boxing a `Value` root.
pub fn CallContext::arg_bytes_raw_view(
  self : CallContext,
  index : Int32,
) -> (UInt64, Int32) raise HermesError {
  let rc = mbt_hermes_ctx_arg_bytes_raw_view(self.raw, index)
  if rc != 0 {
    raise status_to_error(rc, "arg_bytes_raw_view failed at arg \{index}")
  }
  (mbt_hermes_tls_raw_ptr(), mbt_hermes_tls_aux_status())
}

///|
/// Zero-copy write of `src` (`BytesView`) directly into JS bytes-view argument `index`
/// at `dst_offset` without boxing a `Value` or allocating intermediate `Bytes`.
pub fn CallContext::write_into_arg_bytes(
  self : CallContext,
  index : Int32,
  src : BytesView,
  dst_offset~ : Int32 = 0,
) -> Int32 raise HermesError {
  if dst_offset < 0 {
    raise InvalidArgument(
      message="write_into_arg_bytes negative dst_offset: \{dst_offset}",
    )
  }
  let n = src.length()
  let rc = mbt_hermes_ctx_arg_write_bytes_slice(
    self.raw,
    index,
    dst_offset,
    src.data(),
    src.start_offset(),
    n,
  )
  if rc != 0 {
    raise status_to_error(rc, "write_into_arg_bytes failed at arg \{index}")
  }
  n
}

///|
/// Copy `byte_len` bytes directly from JS bytes-view argument `index` (at `src_offset`)
/// into a reusable MoonBit `FixedArray[Byte]` (`dst` at `dst_offset`).
pub fn CallContext::read_arg_bytes_into(
  self : CallContext,
  index : Int32,
  dst : FixedArray[Byte],
  dst_offset~ : Int32 = 0,
  src_offset~ : Int32 = 0,
  byte_len~ : Int32 = -1,
) -> Int32 raise HermesError {
  if src_offset < 0 {
    raise InvalidArgument(
      message="read_arg_bytes_into negative src_offset: \{src_offset}",
    )
  }
  let n = resolve_array_slice(dst.length(), dst_offset, byte_len)
  let rc = mbt_hermes_ctx_arg_read_bytes_into(
    self.raw,
    index,
    src_offset,
    dst,
    dst_offset,
    n,
  )
  if rc != 0 {
    raise status_to_error(rc, "read_arg_bytes_into failed at arg \{index}")
  }
  n
}

///|
/// Copy `count` IEEE-754 float32 samples directly from JS `Float32Array` / bytes-view argument `index`
/// (starting at `src_byte_offset`) into a MoonBit `FixedArray[Float]` at `dst_offset`.
pub fn CallContext::read_arg_f32_into(
  self : CallContext,
  index : Int32,
  dst : FixedArray[Float],
  dst_offset~ : Int32 = 0,
  src_byte_offset~ : Int32 = 0,
  count~ : Int32 = -1,
) -> Int32 raise HermesError {
  if src_byte_offset < 0 {
    raise InvalidArgument(
      message="read_arg_f32_into negative src_byte_offset: \{src_byte_offset}",
    )
  }
  let n = resolve_array_slice(dst.length(), dst_offset, count)
  let rc = mbt_hermes_ctx_arg_read_f32_into(
    self.raw,
    index,
    src_byte_offset,
    dst,
    dst_offset,
    n,
  )
  if rc != 0 {
    raise status_to_error(rc, "read_arg_f32_into failed at arg \{index}")
  }
  n
}

///|
/// Write `count` IEEE-754 float32 samples directly from a MoonBit `FixedArray[Float]` (at `src_offset`)
/// into JS `Float32Array` / bytes-view argument `index` starting at `dst_byte_offset`.
pub fn CallContext::write_f32_into_arg(
  self : CallContext,
  index : Int32,
  src : FixedArray[Float],
  src_offset~ : Int32 = 0,
  count~ : Int32 = -1,
  dst_byte_offset~ : Int32 = 0,
) -> Int32 raise HermesError {
  if dst_byte_offset < 0 {
    raise InvalidArgument(
      message="write_f32_into_arg negative dst_byte_offset: \{dst_byte_offset}",
    )
  }
  let n = resolve_array_slice(src.length(), src_offset, count)
  let rc = mbt_hermes_ctx_arg_write_f32_into(
    self.raw,
    index,
    dst_byte_offset,
    src,
    src_offset,
    n,
  )
  if rc != 0 {
    raise status_to_error(rc, "write_f32_into_arg failed at arg \{index}")
  }
  n
}

///|
/// Return a JavaScript `Array` of `number`s without JSON encoding.
pub fn CallContext::ret_number_array(
  self : CallContext,
  values : FixedArray[Double],
) -> Unit raise HermesError {
  let rc = mbt_hermes_ctx_ret_f64_array(self.raw, values, values.length())
  if rc != 0 {
    raise status_to_error(rc, "ret_number_array failed")
  }
}

///|
/// Promote argument `index` into a persistent `Value` handle when it needs to outlive the callback.
pub fn CallContext::arg_value(self : CallContext, index : Int32) -> Value {
  {
    rt: mbt_hermes_retain_shell(self.shell_addr),
    box: mbt_hermes_ctx_arg_value(self.raw, index),
  }
}

///|
pub fn CallContext::this_value(self : CallContext) -> Value {
  {
    rt: mbt_hermes_retain_shell(self.shell_addr),
    box: mbt_hermes_ctx_this_value(self.raw),
  }
}

///|
pub fn CallContext::ret_undefined(self : CallContext) -> Unit {
  mbt_hermes_ctx_ret_undef(self.raw)
}

///|
pub fn CallContext::ret_null(self : CallContext) -> Unit {
  mbt_hermes_ctx_ret_null(self.raw)
}

///|
pub fn CallContext::ret_bool(self : CallContext, v : Bool) -> Unit {
  mbt_hermes_ctx_ret_bool(self.raw, if v { 1 } else { 0 })
}

///|
pub fn CallContext::ret_double(self : CallContext, v : Double) -> Unit {
  mbt_hermes_ctx_ret_f64(self.raw, v)
}

///|
pub fn CallContext::ret_int(self : CallContext, v : Int32) -> Unit {
  mbt_hermes_ctx_ret_i32(self.raw, v)
}

///|
pub fn CallContext::ret_string(
  self : CallContext,
  s : String,
) -> Unit raise HermesError {
  let rc = mbt_hermes_ctx_ret_string(self.raw, s)
  if rc != 0 {
    raise status_to_error(rc, "ret_string failed")
  }
}

///|
pub fn CallContext::ret_bytes(
  self : CallContext,
  bytes : Bytes,
) -> Unit raise HermesError {
  let rc = mbt_hermes_ctx_ret_bytes(self.raw, bytes)
  if rc != 0 {
    raise status_to_error(rc, "ret_bytes failed")
  }
}

///|
/// Return a `BytesView` slice to JavaScript as an `ArrayBuffer` without allocating an intermediate `Bytes`.
pub fn CallContext::ret_bytes_view(
  self : CallContext,
  view : BytesView,
) -> Unit raise HermesError {
  let data = view.data()
  defer keep_alive_bytes(data)
  let rc = mbt_hermes_ctx_ret_bytes_slice(
    self.raw,
    data,
    view.start_offset(),
    view.length(),
  )
  if rc != 0 {
    raise status_to_error(rc, "ret_bytes_view failed")
  }
}

///|
/// Return a zero-copy external `ArrayBuffer` backed directly by MoonBit `Bytes`.
pub fn CallContext::ret_external_bytes(
  self : CallContext,
  bytes : Bytes,
) -> Unit raise HermesError {
  let rc = mbt_hermes_ctx_ret_external_bytes(self.raw, bytes)
  if rc != 0 {
    raise status_to_error(rc, "ret_external_bytes failed")
  }
}

///|
pub fn CallContext::ret_value(
  self : CallContext,
  val : Value,
) -> Unit raise HermesError {
  let rc = mbt_hermes_ctx_ret_value(self.raw, val.box)
  keep_alive_val(val.box)
  if rc != 0 {
    raise status_to_error(rc, "ret_value failed")
  }
}

// --- Callback Slot Tables (cycle-free) ---------------------------------------

///|
priv enum CallbackEntry {
  Host((CallContext) -> Unit raise)
  Namespace((Int32, Int32, CallContext) -> Unit raise)
  LazyInit((Runtime) -> Value raise)
}

///|
let callback_slots : Array[CallbackEntry?] = []

///|
let free_callback_ids : Array[Int32] = []

///|
let int_noop_handler : (Int32, Int32, Int32, Int32, Int32, Int32) -> Int32 = fn(
  _s,
  _o,
  _a,
  _b,
  _c,
  _d,
) {
  0
}

///|
let int_callback_slots : Array[
  (Int32, Int32, Int32, Int32, Int32, Int32) -> Int32,
] = []

///|
let free_int_callback_ids : Array[Int32] = []

///|
fn alloc_int_callback(
  handler : (Int32, Int32, Int32, Int32, Int32, Int32) -> Int32,
) -> Int32 {
  match free_int_callback_ids.pop() {
    Some(id) => {
      int_callback_slots[id] = handler
      id
    }
    None => {
      let id = int_callback_slots.length()
      int_callback_slots.push(handler)
      id
    }
  }
}

///|
fn drop_int_callback_trampoline(cb_id : Int32) -> Unit {
  if cb_id >= 0 && cb_id < int_callback_slots.length() {
    int_callback_slots[cb_id] = int_noop_handler
    free_int_callback_ids.push(cb_id)
  }
}

///|
fn alloc_callback(entry : CallbackEntry) -> Int32 {
  match free_callback_ids.pop() {
    Some(id) => {
      callback_slots[id] = Some(entry)
      id
    }
    None => {
      let id = callback_slots.length()
      callback_slots.push(Some(entry))
      id
    }
  }
}

///|
fn drop_callback_trampoline(cb_id : Int32) -> Unit {
  if cb_id >= 0 && cb_id < callback_slots.length() {
    callback_slots[cb_id] = None
    free_callback_ids.push(cb_id)
  }
}

///|
fn error_to_js_message(err : Error) -> String {
  match err {
    HermesError::JsException(message~)
    | HermesError::OwnerThreadViolation(message~)
    | HermesError::Closed(message~)
    | HermesError::InvalidBytecode(message~)
    | HermesError::TypeError(message~)
    | HermesError::InvalidArgument(message~)
    | HermesError::OutOfMemory(message~) => message
    _ => "\{err}"
  }
}

///|
fn host_invoke_trampoline(
  cb_id : Int32,
  shell_addr : UInt64,
  ctx_raw : UInt64,
  argc : Int32,
) -> Int32 {
  if cb_id < 0 || cb_id >= callback_slots.length() {
    mbt_hermes_ctx_throw(ctx_raw, "stale host callback slot")
    return 2
  }
  match callback_slots[cb_id] {
    Some(Host(handler)) => {
      let ctx : CallContext = { shell_addr, raw: ctx_raw, argc_: argc, }
      handler(ctx) catch {
        err => {
          mbt_hermes_ctx_throw(ctx_raw, error_to_js_message(err))
          return 2
        }
      }
      0
    }
    _ => {
      mbt_hermes_ctx_throw(ctx_raw, "invalid host callback kind")
      2
    }
  }
}

///|
fn ns_invoke_trampoline(
  cb_id : Int32,
  slot : Int32,
  ordinal : Int32,
  shell_addr : UInt64,
  ctx_raw : UInt64,
  argc : Int32,
) -> Int32 {
  if cb_id < 0 || cb_id >= callback_slots.length() {
    mbt_hermes_ctx_throw(ctx_raw, "stale namespace callback slot")
    return 2
  }
  match callback_slots[cb_id] {
    Some(Namespace(handler)) => {
      let ctx : CallContext = { shell_addr, raw: ctx_raw, argc_: argc, }
      handler(slot, ordinal, ctx) catch {
        err => {
          mbt_hermes_ctx_throw(ctx_raw, error_to_js_message(err))
          return 2
        }
      }
      0
    }
    _ => {
      mbt_hermes_ctx_throw(ctx_raw, "invalid namespace callback kind")
      2
    }
  }
}

///|
fn int_invoke_trampoline(
  cb_id : Int32,
  slot : Int32,
  ordinal : Int32,
  a0 : Int32,
  a1 : Int32,
  a2 : Int32,
  a3 : Int32,
) -> Int32 {
  if cb_id >= 0 && cb_id < int_callback_slots.length() {
    int_callback_slots[cb_id](slot, ordinal, a0, a1, a2, a3)
  } else {
    0
  }
}

///|
fn pack_nul_separated_ops(ops : ArrayView[String]) -> Bytes raise HermesError {
  if ops.is_empty() {
    return b""
  }
  let buf : Array[Byte] = []
  for op in ops {
    if op == "" {
      raise InvalidArgument(
        message="operation name in namespace must not be empty",
      )
    }
    let encoded = @utf8.encode(op)
    for b in encoded {
      if b == b'\x00' {
        raise InvalidArgument(message="operation name must not contain NUL")
      }
      buf.push(b)
    }
    buf.push(b'\x00')
  }
  Bytes::from_array(buf)
}

///|
/// Create a JavaScript `Function` backed by a MoonBit closure.
/// Raising any `Error` inside `handler` propagates as a catchable JavaScript `Error`.
pub fn Runtime::new_function(
  self : Runtime,
  name : String,
  handler : (CallContext) -> Unit raise,
) -> Value raise HermesError {
  let cb_id = alloc_callback(Host(handler))
  defer keep_alive_rt(self.0)
  let vbox = mbt_hermes_create_function(
    self.0,
    name,
    cb_id,
    fn(id, sh, ctx, argc) { host_invoke_trampoline(id, sh, ctx, argc) },
    fn(id) { drop_callback_trampoline(id) },
  )
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Install a table of named host methods on `globalThis.<ns>` (or `target.<ns>`)
/// dispatching by integer `(slot, ordinal)` in O(1) without per-call string decoding.
pub fn Runtime::install_namespace(
  self : Runtime,
  ns : String,
  ops : ArrayView[String],
  slot~ : Int32 = 0,
  target? : Value,
  handler : (Int32, Int32, CallContext) -> Unit raise,
) -> Unit raise HermesError {
  if ns == "" {
    raise InvalidArgument(message="namespace name must not be empty")
  }
  let packed = pack_nul_separated_ops(ops)
  let cb_id = alloc_callback(Namespace(handler))
  defer keep_alive_rt(self.0)
  let rc = match target {
    None =>
      mbt_hermes_install_global_namespace(
        self.0,
        ns,
        packed,
        ops.length(),
        slot,
        cb_id,
        fn(id, sl, ord, sh, ctx, argc) {
          ns_invoke_trampoline(id, sl, ord, sh, ctx, argc)
        },
        fn(id) { drop_callback_trampoline(id) },
      )
    Some(t) => {
      defer keep_alive_val(t.box)
      mbt_hermes_install_target_namespace(
        self.0,
        t.box,
        ns,
        packed,
        ops.length(),
        slot,
        cb_id,
        fn(id, sl, ord, sh, ctx, argc) {
          ns_invoke_trampoline(id, sl, ord, sh, ctx, argc)
        },
        fn(id) { drop_callback_trampoline(id) },
      )
    }
  }
  check_status(self.0, rc)
}

///|
/// Install a zero-allocation scalar integer method namespace `globalThis.<ns>.<op>(a0, a1, a2, a3) -> Int`,
/// bypassing `Value` handle allocation completely.
pub fn Runtime::install_integers(
  self : Runtime,
  ns : String,
  ops : ArrayView[String],
  slot~ : Int32 = 0,
  handler : (Int32, Int32, Int32, Int32, Int32, Int32) -> Int32,
) -> Unit raise HermesError {
  if ns == "" {
    raise InvalidArgument(message="integer namespace name must not be empty")
  }
  let packed = pack_nul_separated_ops(ops)
  let cb_id = alloc_int_callback(handler)
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_install_integers(
    self.0,
    ns,
    packed,
    ops.length(),
    slot,
    cb_id,
    fn(id, sl, ord, a0, a1, a2, a3) {
      int_invoke_trampoline(id, sl, ord, a0, a1, a2, a3)
    },
    fn(id) { drop_int_callback_trampoline(id) },
  )
  check_status(self.0, rc)
}

///|
fn lazy_init_trampoline(
  cb_id : Int32,
  shell_addr : UInt64,
  ctx_raw : UInt64,
) -> Int32 {
  if cb_id < 0 || cb_id >= callback_slots.length() {
    mbt_hermes_lazy_ctx_set_error(ctx_raw, "stale lazy property callback slot")
    return 2
  }
  match callback_slots[cb_id] {
    Some(LazyInit(init)) => {
      let rt = Runtime(mbt_hermes_retain_shell(shell_addr))
      let val = init(rt) catch {
        err => {
          mbt_hermes_lazy_ctx_set_error(ctx_raw, error_to_js_message(err))
          return 2
        }
      }
      let rc = mbt_hermes_lazy_ctx_set_result(ctx_raw, val.box)
      keep_alive_val(val.box)
      if rc != 0 {
        mbt_hermes_lazy_ctx_set_error(
          ctx_raw, "lazy property initializer returned invalid Value",
        )
        return rc
      }
      0
    }
    _ => {
      mbt_hermes_lazy_ctx_set_error(
        ctx_raw, "invalid lazy property callback kind",
      )
      2
    }
  }
}

///|
/// Define a property directly on `target` (default `globalThis`) using N-API `napi_define_properties`
/// with explicit `writable`, `enumerable`, and `configurable` descriptor attributes.
pub fn Runtime::define_data_property(
  self : Runtime,
  target? : Value,
  name : String,
  value : Value,
  writable~ : Bool = true,
  enumerable~ : Bool = false,
  configurable~ : Bool = true,
) -> Unit raise HermesError {
  let (tbox, has_target) = match target {
    Some(t) => (t.box, 1)
    None => (value.box, 0)
  }
  defer keep_alive_rt(self.0)
  defer keep_alive_val(tbox)
  defer keep_alive_val(value.box)
  let rc = mbt_hermes_define_data_property(
    self.0,
    tbox,
    has_target,
    name,
    value.box,
    if writable {
      1
    } else {
      0
    },
    if enumerable {
      1
    } else {
      0
    },
    if configurable {
      1
    } else {
      0
    },
  )
  check_status(self.0, rc)
}

///|
/// Define a native lazy accessor property on `target` (default `globalThis`) without JS `eval`.
/// On first JS read of `target[name]`, invokes `init(rt)` and replaces the accessor in-place
/// with a writable/configurable data property holding the returned value (bypassing the getter on
/// subsequent reads). Guards against recursive reads inside `init` and converts raised errors to
/// JS exceptions without corrupting the unmaterialized property.
pub fn Runtime::define_lazy_property(
  self : Runtime,
  target? : Value,
  name : String,
  enumerable~ : Bool = false,
  init : (Runtime) -> Value raise,
) -> Unit raise HermesError {
  let cb_id = alloc_callback(LazyInit(init))
  let enum_flag = if enumerable { 1 } else { 0 }
  defer keep_alive_rt(self.0)
  let rc = match target {
    None =>
      mbt_hermes_define_global_lazy_property(
        self.0,
        name,
        enum_flag,
        cb_id,
        fn(id, sh, ctx) { lazy_init_trampoline(id, sh, ctx) },
        fn(id) { drop_callback_trampoline(id) },
      )
    Some(t) => {
      defer keep_alive_val(t.box)
      mbt_hermes_define_target_lazy_property(
        self.0,
        t.box,
        name,
        enum_flag,
        cb_id,
        fn(id, sh, ctx) { lazy_init_trampoline(id, sh, ctx) },
        fn(id) { drop_callback_trampoline(id) },
      )
    }
  }
  check_status(self.0, rc)
}
