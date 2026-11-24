///|
/// JavaScript `typeof` classification in Hermes (`NAPI_VERSION = 10`).
#derive(Eq, Debug)
pub(all) enum ValueType {
  Undefined
  Null
  Bool
  Number
  String
  Symbol
  Object
  Function
  BigInt
  External
}

///|
pub extend ValueType with Eq::{equal, not_equal}

///|
pub extend ValueType with @debug.Debug::{to_repr}

///|
pub impl Show for ValueType with output(self, logger) {
  let s = match self {
    Undefined => "undefined"
    Null => "null"
    Bool => "boolean"
    Number => "number"
    String => "string"
    Symbol => "symbol"
    Object => "object"
    Function => "function"
    BigInt => "bigint"
    External => "external"
  }
  logger.write_string(s)
}

///|
pub extend ValueType with Show::{output, to_string}

///|
fn code_to_value_type(code : Int) -> ValueType {
  match code {
    0 => Undefined
    1 => Null
    2 => Bool
    3 => Number
    4 => String
    5 => Symbol
    6 => Object
    7 => Function
    8 => BigInt
    9 => External
    _ => Undefined
  }
}

///|
/// Persistent GC-rooted JavaScript value handle tied to a `Runtime`.
///
/// Dropping a `Value` in MoonBit (even from a worker thread or after `rt.close()`)
/// enqueues lock-safe retirement without touching the Hermes VM off-thread.
/// Calling `Value::release()` on the owner thread deterministically invalidates
/// the underlying handle immediately.
pub struct Value {
  priv rt : RuntimeBox
  priv box : ValueBox
}

///|
pub fn Value::undefined(rt : Runtime) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_undefined(rt.box, st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
pub fn Value::null(rt : Runtime) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_null(rt.box, st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
pub fn Value::from_bool(rt : Runtime, v : Bool) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_bool(rt.box, if v { 1 } else { 0 }, st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
pub fn Value::from_double(rt : Runtime, v : Double) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_f64(rt.box, v, st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
pub fn Value::from_int(rt : Runtime, v : Int) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_i32(rt.box, v, st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
/// Create a JavaScript `BigInt` from a 64-bit signed integer.
pub fn Value::from_int64(rt : Runtime, v : Int64) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_i64(rt.box, v, st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
/// Create a JavaScript string directly from MoonBit's native UTF-16LE `String` with zero UTF-8 transcoding.
pub fn Value::from_string(rt : Runtime, s : String) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_string(rt.box, s, st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
/// Create a new JavaScript `ArrayBuffer` owning a copy of `bytes`.
pub fn Value::from_bytes(rt : Runtime, bytes : Bytes) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_bytes(rt.box, bytes, st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
/// Create a zero-copy external JavaScript `ArrayBuffer` backed directly by MoonBit `Bytes`
/// (`moonbit_incref` pinned until Hermes GC / `Runtime::close()` runs the finalizer under the MoonBit GIL).
pub fn Value::from_external_bytes(rt : Runtime, bytes : Bytes) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_external_bytes(rt.box, bytes, st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
/// Create an independent `Value` root pointing to the same JS value (survives `self.release()`).
pub fn Value::clone(self : Value) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_clone(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  { rt: self.rt, box: b }
}

///|
/// Deterministically release the underlying JS root on the owner thread (invalidates MoonBit aliases of `self`).
pub fn Value::release(self : Value) -> Unit raise HermesError {
  let rc = mbt_hermes_val_release(self.rt, self.box)
  check_status(self.rt, rc)
  keep_alive_val(self.box)
}

///|
pub fn Value::is_valid(self : Value) -> Bool {
  let ok = mbt_hermes_val_is_valid(self.box) != 0
  keep_alive_val(self.box)
  ok
}

///|
/// Native ECMAScript strict equality (`self === other`) via `napi_strict_equals`
/// with zero `eval`, zero `.hbc` compilation, and zero heap allocation (safe under `HERMES_LEAN=1`).
pub fn Value::strict_equals(self : Value, other : Value) -> Bool raise HermesError {
  let st : FixedArray[Int] = [0]
  let eq = mbt_hermes_val_strict_equals(self.rt, self.box, other.box, st)
  keep_alive_val(self.box)
  keep_alive_val(other.box)
  check_status(self.rt, st[0])
  eq != 0
}

///|
/// Native ECMAScript strict equality (`a === b`) within `self` via `napi_strict_equals`
/// with zero `eval`, zero `.hbc` compilation, and zero heap allocation (safe under `HERMES_LEAN=1`).
pub fn Runtime::strict_equals(
  self : Runtime,
  a : Value,
  b : Value,
) -> Bool raise HermesError {
  let st : FixedArray[Int] = [0]
  let eq = mbt_hermes_val_strict_equals(self.box, a.box, b.box, st)
  keep_alive_val(a.box)
  keep_alive_val(b.box)
  check_status(self.box, st[0])
  eq != 0
}

///|
pub fn Value::value_type(self : Value) -> ValueType raise HermesError {
  let st : FixedArray[Int] = [0]
  let code = mbt_hermes_val_typeof(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  code_to_value_type(code)
}

///|
pub fn Value::is_undefined(self : Value) -> Bool raise HermesError {
  self.value_type() == Undefined
}

///|
pub fn Value::is_null(self : Value) -> Bool raise HermesError {
  self.value_type() == Null
}

///|
pub fn Value::is_nullish(self : Value) -> Bool raise HermesError {
  match self.value_type() {
    Undefined | Null => true
    _ => false
  }
}

///|
pub fn Value::is_callable(self : Value) -> Bool raise HermesError {
  self.value_type() == Function
}

///|
pub fn Value::is_array(self : Value) -> Bool raise HermesError {
  let st : FixedArray[Int] = [0]
  let r = mbt_hermes_val_is_array(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  r != 0
}

///|
/// Return `true` if `self` is an `ArrayBuffer`, `TypedArray` (`Uint8Array`, `Float32Array`, …), or `DataView`.
pub fn Value::is_bytes_view(self : Value) -> Bool raise HermesError {
  let st : FixedArray[Int] = [0]
  let r = mbt_hermes_val_is_bytes_view(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  r != 0
}

///|
pub fn Value::to_bool(self : Value) -> Bool raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_to_bool(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  b != 0
}

///|
pub fn Value::to_double(self : Value) -> Double raise HermesError {
  let st : FixedArray[Int] = [0]
  let d = mbt_hermes_val_to_f64(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  d
}

///|
pub fn Value::to_int(self : Value) -> Int raise HermesError {
  let st : FixedArray[Int] = [0]
  let i = mbt_hermes_val_to_i32(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  i
}

///|
pub fn Value::to_int64(self : Value) -> Int64 raise HermesError {
  let st : FixedArray[Int] = [0]
  let i = mbt_hermes_val_to_i64(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  i
}

///|
/// Copy a JavaScript string directly into a MoonBit UTF-16LE `String` with zero UTF-8 transcoding.
pub fn Value::to_string_strict(self : Value) -> String raise HermesError {
  let st : FixedArray[Int] = [0]
  let s = mbt_hermes_val_to_string(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  s
}

///|
/// Copy the exact byte slice `[byteOffset .. byteOffset + byteLength)` of an
/// `ArrayBuffer`, `TypedArray`, or `DataView` into MoonBit `Bytes`.
pub fn Value::to_bytes(self : Value) -> Bytes raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_to_bytes(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  b
}

///|
fn check_bytes_view_rc(rt : RuntimeBox, rc : Int, invalid_msg : String) -> Unit raise HermesError {
  if rc == 0 {
    return
  }
  if rc == 1 {
    raise InvalidArgument(message=invalid_msg)
  }
  check_status(rt, rc)
}

///|
fn resolve_array_slice(total_len : Int, offset : Int, count : Int) -> Int raise HermesError {
  if offset < 0 || offset > total_len {
    raise InvalidArgument(message="array offset \{offset} out of bounds (length \{total_len})")
  }
  let resolved = if count < 0 { total_len - offset } else { count }
  if resolved < 0 || resolved > total_len - offset {
    raise InvalidArgument(message="array slice length \{resolved} out of bounds at offset \{offset} (length \{total_len})")
  }
  resolved
}

///|
/// Return the byte length of an `ArrayBuffer`, `TypedArray`, or `DataView` (honoring `byteOffset`).
pub fn Value::byte_length(self : Value) -> Int raise HermesError {
  let ptr_out : FixedArray[UInt64] = [0UL]
  let len_out : FixedArray[Int] = [0]
  let rc = mbt_hermes_val_bytes_raw_view(self.rt, self.box, ptr_out, len_out)
  keep_alive_val(self.box)
  check_bytes_view_rc(self.rt, rc, "byte_length overflow")
  len_out[0]
}

///|
/// Inspect the live `(raw_data_ptr, byte_length)` of an `ArrayBuffer`, `TypedArray`, or `DataView`
/// (honoring `byteOffset`) with zero copy. Valid only while the JS backing store remains alive and un-detached.
pub fn Value::bytes_raw_view(self : Value) -> (UInt64, Int) raise HermesError {
  let ptr_out : FixedArray[UInt64] = [0UL]
  let len_out : FixedArray[Int] = [0]
  let rc = mbt_hermes_val_bytes_raw_view(self.rt, self.box, ptr_out, len_out)
  keep_alive_val(self.box)
  check_bytes_view_rc(self.rt, rc, "bytes_raw_view overflow")
  (ptr_out[0], len_out[0])
}

///|
/// Write `src` (`BytesView`) directly in-place into a JS `ArrayBuffer` / `TypedArray` / `DataView`
/// at `dst_offset` with zero intermediate `Bytes` allocation.
pub fn Value::write_into_bytes(
  self : Value,
  src : BytesView,
  dst_offset? : Int = 0,
) -> Int raise HermesError {
  if dst_offset < 0 {
    raise InvalidArgument(message="write_into_bytes negative dst_offset: \{dst_offset}")
  }
  let n = src.length()
  let rc = mbt_hermes_val_write_bytes_slice(
    self.rt,
    self.box,
    dst_offset,
    src.data(),
    src.start_offset(),
    n,
  )
  keep_alive_val(self.box)
  check_bytes_view_rc(self.rt, rc, "write_into_bytes destination out of bounds")
  n
}

///|
/// Copy `byte_len` bytes from a JS `ArrayBuffer` / `TypedArray` / `DataView` at `src_offset`
/// directly into an existing reusable MoonBit `FixedArray[Byte]` (`dst` at `dst_offset`).
pub fn Value::read_bytes_into(
  self : Value,
  dst : FixedArray[Byte],
  dst_offset? : Int = 0,
  src_offset? : Int = 0,
  byte_len? : Int = -1,
) -> Int raise HermesError {
  if src_offset < 0 {
    raise InvalidArgument(message="read_bytes_into negative src_offset: \{src_offset}")
  }
  let n = resolve_array_slice(dst.length(), dst_offset, byte_len)
  let rc = mbt_hermes_val_read_bytes_into(self.rt, self.box, src_offset, dst, dst_offset, n)
  keep_alive_val(self.box)
  check_bytes_view_rc(self.rt, rc, "read_bytes_into source out of bounds")
  n
}

///|
/// Copy `count` IEEE-754 float32 elements from a JS `Float32Array` / `ArrayBuffer` / `DataView`
/// (starting at `src_byte_offset`) directly into a MoonBit `FixedArray[Float]` at `dst_offset`.
pub fn Value::read_f32_into(
  self : Value,
  dst : FixedArray[Float],
  dst_offset? : Int = 0,
  src_byte_offset? : Int = 0,
  count? : Int = -1,
) -> Int raise HermesError {
  if src_byte_offset < 0 {
    raise InvalidArgument(message="read_f32_into negative src_byte_offset: \{src_byte_offset}")
  }
  let n = resolve_array_slice(dst.length(), dst_offset, count)
  let rc = mbt_hermes_val_read_f32_into(
    self.rt,
    self.box,
    src_byte_offset,
    dst,
    dst_offset,
    n,
  )
  keep_alive_val(self.box)
  check_bytes_view_rc(self.rt, rc, "read_f32_into source out of bounds")
  n
}

///|
/// Copy `count` IEEE-754 float32 elements from a MoonBit `FixedArray[Float]` (at `src_offset`)
/// directly into a JS `Float32Array` / `ArrayBuffer` / `DataView` starting at `dst_byte_offset`.
pub fn Value::write_f32_into(
  self : Value,
  src : FixedArray[Float],
  src_offset? : Int = 0,
  count? : Int = -1,
  dst_byte_offset? : Int = 0,
) -> Int raise HermesError {
  if dst_byte_offset < 0 {
    raise InvalidArgument(message="write_f32_into negative dst_byte_offset: \{dst_byte_offset}")
  }
  let n = resolve_array_slice(src.length(), src_offset, count)
  let rc = mbt_hermes_val_write_f32_into(
    self.rt,
    self.box,
    dst_byte_offset,
    src,
    src_offset,
    n,
  )
  keep_alive_val(self.box)
  check_bytes_view_rc(self.rt, rc, "write_f32_into destination out of bounds")
  n
}

///|
/// Return `globalThis` for this `Runtime`.
pub fn Runtime::global(self : Runtime) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_global(self.box, st)
  check_status(self.box, st[0])
  { rt: self.box, box: b }
}

///|
pub fn Runtime::new_object(self : Runtime) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_new_object(self.box, st)
  check_status(self.box, st[0])
  { rt: self.box, box: b }
}

///|
pub fn Runtime::new_array(self : Runtime, length? : Int = 0) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_new_array(self.box, length, st)
  check_status(self.box, st[0])
  { rt: self.box, box: b }
}

///|
/// Ergonomic conversion into a `Value` within a `Runtime`.
pub(open) trait ToJsValue {
  to_js_value(Self, Runtime) -> Value raise HermesError
}

///|
pub impl ToJsValue for Value with to_js_value(self, _rt) {
  self
}

///|
pub extend Value with ToJsValue::{to_js_value}

///|
pub impl ToJsValue for Int with to_js_value(self, rt) {
  Value::from_int(rt, self)
}

///|
pub impl ToJsValue for Int64 with to_js_value(self, rt) {
  Value::from_int64(rt, self)
}

///|
pub impl ToJsValue for Double with to_js_value(self, rt) {
  Value::from_double(rt, self)
}

///|
pub impl ToJsValue for Bool with to_js_value(self, rt) {
  Value::from_bool(rt, self)
}

///|
pub impl ToJsValue for String with to_js_value(self, rt) {
  Value::from_string(rt, self)
}

///|
pub impl ToJsValue for Bytes with to_js_value(self, rt) {
  Value::from_bytes(rt, self)
}

///|
pub fn Value::get(self : Value, key : String) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_get_prop(self.rt, self.box, key, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  { rt: self.rt, box: b }
}

///|
pub fn[V : ToJsValue] Value::set(self : Value, key : String, value : V) -> Unit raise HermesError {
  let jv = value.to_js_value({ box: self.rt })
  let rc = mbt_hermes_set_prop(self.rt, self.box, key, jv.box)
  check_status(self.rt, rc)
  keep_alive_val(self.box)
  keep_alive_val(jv.box)
}

///|
pub fn Value::has(self : Value, key : String) -> Bool raise HermesError {
  let st : FixedArray[Int] = [0]
  let r = mbt_hermes_has_prop(self.rt, self.box, key, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  r != 0
}

///|
pub fn Value::delete(self : Value, key : String) -> Bool raise HermesError {
  let st : FixedArray[Int] = [0]
  let r = mbt_hermes_delete_prop(self.rt, self.box, key, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  r != 0
}

///|
pub fn Value::array_length(self : Value) -> Int raise HermesError {
  let st : FixedArray[Int] = [0]
  let n = mbt_hermes_array_len(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  n
}

///|
pub fn Value::get_index(self : Value, index : Int) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_get_elem(self.rt, self.box, index.reinterpret_as_uint(), st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  { rt: self.rt, box: b }
}

///|
pub fn[V : ToJsValue] Value::set_index(self : Value, index : Int, value : V) -> Unit raise HermesError {
  let jv = value.to_js_value({ box: self.rt })
  let rc = mbt_hermes_set_elem(self.rt, self.box, index.reinterpret_as_uint(), jv.box)
  check_status(self.rt, rc)
  keep_alive_val(self.box)
  keep_alive_val(jv.box)
}

///|
/// Invoke a JavaScript function `Value` with optional `this_` receiver and arguments.
pub fn Value::call(
  self : Value,
  args? : Array[Value] = [],
  this_? : Value,
) -> Value raise HermesError {
  let n = args.length()
  let raw_argv : FixedArray[ValueBox] = if n == 0 {
    []
  } else {
    FixedArray::makei(n, fn(i) { args[i].box })
  }
  let (recv_box, has_this) = match this_ {
    Some(t) => (t.box, 1)
    None => (self.box, 0)
  }
  let st : FixedArray[Int] = [0]
  let out = mbt_hermes_call(self.rt, self.box, recv_box, has_this, raw_argv, n, st)
  keep_alive_vals(raw_argv)
  keep_alive_val(recv_box)
  keep_alive_val(self.box)
  check_status(self.rt, st[0])
  { rt: self.rt, box: out }
}

///|
/// Invoke `globalThis[name](...args)` directly without allocating an intermediate function handle.
pub fn Runtime::call_global(
  self : Runtime,
  name : String,
  args? : Array[Value] = [],
) -> Value raise HermesError {
  let n = args.length()
  let raw_argv : FixedArray[ValueBox] = if n == 0 {
    []
  } else {
    FixedArray::makei(n, fn(i) { args[i].box })
  }
  let st : FixedArray[Int] = [0]
  let out = mbt_hermes_call_global(self.box, name, raw_argv, n, st)
  keep_alive_vals(raw_argv)
  check_status(self.box, st[0])
  { rt: self.box, box: out }
}

/// Create a JavaScript `Array` of `number`s from `FixedArray[Double]` without JSON encoding.
pub fn Value::from_number_array(
  rt : Runtime,
  values : FixedArray[Double],
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_val_f64_array(rt.box, values, values.length(), st)
  check_status(rt.box, st[0])
  { rt: rt.box, box: b }
}

///|
/// Zero-box Host -> JS `(Int, Int) -> Int` invocation.
pub fn Value::call_int2(
  self : Value,
  a : Int,
  b : Int,
) -> Int raise HermesError {
  let st : FixedArray[Int] = [0]
  let out = mbt_hermes_call_i32_2(self.rt, self.box, a, b, st)
  keep_alive_val(self.box)
  check_status(self.rt, st[0])
  out
}

///|
/// Zero-box Host -> JS `(Int, Int) -> Int` invocation returning `fallback` on failure without raising.
pub fn Value::call_int2_or(
  self : Value,
  a : Int,
  b : Int,
  fallback : Int,
) -> Int {
  let st : FixedArray[Int] = [0]
  let out = mbt_hermes_call_i32_2(self.rt, self.box, a, b, st)
  keep_alive_val(self.box)
  if st[0] == 0 { out } else { fallback }
}

///|
pub fn Value::json_stringify(self : Value) -> String raise HermesError {
  let st : FixedArray[Int] = [0]
  let s = mbt_hermes_json_stringify(self.rt, self.box, st)
  check_status(self.rt, st[0])
  keep_alive_val(self.box)
  s
}

///|
pub fn Runtime::json_parse(self : Runtime, json : String) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let b = mbt_hermes_json_parse(self.box, json, st)
  check_status(self.box, st[0])
  { rt: self.box, box: b }
}
