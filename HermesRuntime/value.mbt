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
pub impl Show for ValueType with fn output(self, logger) {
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
fn code_to_value_type(code : Int32) -> ValueType {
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
pub impl Eq for Value with fn equal(self, other) {
  defer keep_alive_val(self.box)
  defer keep_alive_val(other.box)
  let eq = mbt_hermes_val_strict_equals(self.rt, self.box, other.box)
  mbt_hermes_last_status(self.rt) == 0 && eq != 0
}

///|
pub extend Value with Eq::{equal, not_equal}

///|
pub impl Show for Value with fn output(self, logger) {
  let s = try {
    match self.value_type() {
      Undefined => "undefined"
      Null => "null"
      Bool => if self.to_bool() { "true" } else { "false" }
      Number => self.to_double().to_string()
      String => self.to_string_strict()
      BigInt => "\{self.to_int64()}n"
      Symbol => "<Symbol>"
      Function => "<Function>"
      External => "<External>"
      Object => {
        let js = self.json_stringify()
        if js == "" {
          "<Object>"
        } else {
          js
        }
      }
    }
  } catch {
    _ => "<HermesValue>"
  }
  logger.write_string(s)
}

///|
pub extend Value with Show::{output, to_string}

///|
pub impl @debug.Debug for Value with fn to_repr(self) {
  @debug.Repr(self.to_string())
}

///|
pub extend Value with @debug.Debug::{to_repr}

///|
pub fn Value::undefined(rt : Runtime) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_undefined(rt.0)
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
pub fn Value::null(rt : Runtime) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_null(rt.0)
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
pub fn Value::from_bool(rt : Runtime, v : Bool) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_bool(rt.0, if v { 1 } else { 0 })
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
pub fn Value::from_double(rt : Runtime, v : Double) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_f64(rt.0, v)
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
pub fn Value::from_int(rt : Runtime, v : Int32) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_i32(rt.0, v)
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
/// Create a JavaScript `BigInt` from a 64-bit signed integer.
pub fn Value::from_int64(rt : Runtime, v : Int64) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_i64(rt.0, v)
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
/// Create a JavaScript string directly from MoonBit's native UTF-16LE `String` with zero UTF-8 transcoding.
pub fn Value::from_string(rt : Runtime, s : String) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_string(rt.0, s)
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
/// Create a new JavaScript `ArrayBuffer` owning a copy of `bytes`.
pub fn Value::from_bytes(
  rt : Runtime,
  bytes : Bytes,
) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_bytes(rt.0, bytes)
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
/// Create a zero-copy external JavaScript `ArrayBuffer` backed directly by MoonBit `Bytes`
/// (`moonbit_incref` pinned until Hermes GC / `Runtime::close()` runs the finalizer under the MoonBit GIL).
pub fn Value::from_external_bytes(
  rt : Runtime,
  bytes : Bytes,
) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_external_bytes(rt.0, bytes)
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
/// Create an independent `Value` root pointing to the same JS value (survives `self.release()`).
pub fn Value::clone(self : Value) -> Value raise HermesError {
  defer keep_alive_val(self.box)
  let b = mbt_hermes_val_clone(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  { rt: self.rt, box: b, }
}

///|
/// Deterministically release the underlying JS root on the owner thread (invalidates MoonBit aliases of `self`).
pub fn Value::release(self : Value) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  let rc = mbt_hermes_val_release(self.rt, self.box)
  check_status(self.rt, rc)
}

///|
pub fn Value::is_valid(self : Value) -> Bool {
  defer keep_alive_val(self.box)
  mbt_hermes_val_is_valid(self.box) != 0
}

///|
/// Native ECMAScript strict equality (`self === other`) via `napi_strict_equals`
/// with zero `eval`, zero `.hbc` compilation, and zero heap allocation (safe under `HERMES_LEAN=1`).
pub fn Value::strict_equals(
  self : Value,
  other : Value,
) -> Bool raise HermesError {
  defer keep_alive_val(self.box)
  defer keep_alive_val(other.box)
  let eq = mbt_hermes_val_strict_equals(self.rt, self.box, other.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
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
  defer keep_alive_rt(self.0)
  defer keep_alive_val(a.box)
  defer keep_alive_val(b.box)
  let eq = mbt_hermes_val_strict_equals(self.0, a.box, b.box)
  check_status(self.0, mbt_hermes_last_status(self.0))
  eq != 0
}

///|
pub fn Value::value_type(self : Value) -> ValueType raise HermesError {
  defer keep_alive_val(self.box)
  let code = mbt_hermes_val_typeof(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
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
  defer keep_alive_val(self.box)
  let r = mbt_hermes_val_is_array(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  r != 0
}

///|
/// Return `true` if `self` is an `ArrayBuffer`, `TypedArray` (`Uint8Array`, `Float32Array`, …), or `DataView`.
pub fn Value::is_bytes_view(self : Value) -> Bool raise HermesError {
  defer keep_alive_val(self.box)
  let r = mbt_hermes_val_is_bytes_view(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  r != 0
}

///|
pub fn Value::to_bool(self : Value) -> Bool raise HermesError {
  defer keep_alive_val(self.box)
  let b = mbt_hermes_val_to_bool(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  b != 0
}

///|
pub fn Value::to_double(self : Value) -> Double raise HermesError {
  defer keep_alive_val(self.box)
  let d = mbt_hermes_val_to_f64(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  d
}

///|
pub fn Value::to_int(self : Value) -> Int32 raise HermesError {
  defer keep_alive_val(self.box)
  let i = mbt_hermes_val_to_i32(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  i
}

///|
pub fn Value::to_int64(self : Value) -> Int64 raise HermesError {
  defer keep_alive_val(self.box)
  let i = mbt_hermes_val_to_i64(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  i
}

///|
/// Copy a JavaScript string directly into a MoonBit UTF-16LE `String` with zero UTF-8 transcoding.
pub fn Value::to_string_strict(self : Value) -> String raise HermesError {
  defer keep_alive_val(self.box)
  let s = mbt_hermes_val_to_string(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  s
}

///|
/// Copy the exact byte slice `[byteOffset .. byteOffset + byteLength)` of an
/// `ArrayBuffer`, `TypedArray`, or `DataView` into MoonBit `Bytes`.
pub fn Value::to_bytes(self : Value) -> Bytes raise HermesError {
  defer keep_alive_val(self.box)
  let b = mbt_hermes_val_to_bytes(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  b
}

///|
fn check_bytes_view_rc(
  rt : RuntimeBox,
  rc : Int32,
  invalid_msg : String,
) -> Unit raise HermesError {
  if rc == 0 {
    return
  }
  if rc == 1 {
    raise InvalidArgument(message=invalid_msg)
  }
  check_status(rt, rc)
}

///|
fn resolve_array_slice(
  total_len : Int32,
  offset : Int32,
  count : Int32,
) -> Int32 raise HermesError {
  if offset < 0 || offset > total_len {
    raise InvalidArgument(
      message="array offset \{offset} out of bounds (length \{total_len})",
    )
  }
  let resolved = if count < 0 { total_len - offset } else { count }
  if resolved < 0 || resolved > total_len - offset {
    raise InvalidArgument(
      message="array slice length \{resolved} out of bounds at offset \{offset} (length \{total_len})",
    )
  }
  resolved
}

///|
/// Return the byte length of an `ArrayBuffer`, `TypedArray`, or `DataView` (honoring `byteOffset`).
pub fn Value::byte_length(self : Value) -> Int32 raise HermesError {
  defer keep_alive_val(self.box)
  let rc = mbt_hermes_val_bytes_raw_view(self.rt, self.box)
  let len = mbt_hermes_tls_aux_status()
  check_bytes_view_rc(self.rt, rc, "byte_length overflow")
  len
}

///|
/// Inspect the live `(raw_data_ptr, byte_length)` of an `ArrayBuffer`, `TypedArray`, or `DataView`
/// (honoring `byteOffset`) with zero copy. Valid only while the JS backing store remains alive and un-detached.
pub fn Value::bytes_raw_view(self : Value) -> (UInt64, Int32) raise HermesError {
  defer keep_alive_val(self.box)
  let rc = mbt_hermes_val_bytes_raw_view(self.rt, self.box)
  let ptr = mbt_hermes_tls_raw_ptr()
  let len = mbt_hermes_tls_aux_status()
  check_bytes_view_rc(self.rt, rc, "bytes_raw_view overflow")
  (ptr, len)
}

///|
/// Write `src` (`BytesView`) directly in-place into a JS `ArrayBuffer` / `TypedArray` / `DataView`
/// at `dst_offset` with zero intermediate `Bytes` allocation.
pub fn Value::write_into_bytes(
  self : Value,
  src : BytesView,
  dst_offset~ : Int32 = 0,
) -> Int32 raise HermesError {
  if dst_offset < 0 {
    raise InvalidArgument(
      message="write_into_bytes negative dst_offset: \{dst_offset}",
    )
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
  dst_offset~ : Int32 = 0,
  src_offset~ : Int32 = 0,
  byte_len~ : Int32 = -1,
) -> Int32 raise HermesError {
  if src_offset < 0 {
    raise InvalidArgument(
      message="read_bytes_into negative src_offset: \{src_offset}",
    )
  }
  let n = resolve_array_slice(dst.length(), dst_offset, byte_len)
  let rc = mbt_hermes_val_read_bytes_into(
    self.rt,
    self.box,
    src_offset,
    dst,
    dst_offset,
    n,
  )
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
  dst_offset~ : Int32 = 0,
  src_byte_offset~ : Int32 = 0,
  count~ : Int32 = -1,
) -> Int32 raise HermesError {
  if src_byte_offset < 0 {
    raise InvalidArgument(
      message="read_f32_into negative src_byte_offset: \{src_byte_offset}",
    )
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
  src_offset~ : Int32 = 0,
  count~ : Int32 = -1,
  dst_byte_offset~ : Int32 = 0,
) -> Int32 raise HermesError {
  if dst_byte_offset < 0 {
    raise InvalidArgument(
      message="write_f32_into negative dst_byte_offset: \{dst_byte_offset}",
    )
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
  defer keep_alive_rt(self.0)
  let b = mbt_hermes_global(self.0)
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: b, }
}

///|
pub fn Runtime::new_object(self : Runtime) -> Value raise HermesError {
  defer keep_alive_rt(self.0)
  let b = mbt_hermes_new_object(self.0)
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: b, }
}

///|
pub fn Runtime::new_array(
  self : Runtime,
  length~ : Int32 = 0,
) -> Value raise HermesError {
  defer keep_alive_rt(self.0)
  let b = mbt_hermes_new_array(self.0, length)
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: b, }
}

///|
#derive(Eq, Debug)
pub(all) enum JsView {
  Undefined
  Null
  Bool(Bool)
  Number(Double)
  String(String)
  Array(Value)
  Function(Value)
  Object(Value)
  Symbol(Value)
  BigInt(Int64)
  External(Value)
}

///|
pub extend JsView with Eq::{equal, not_equal}

///|
pub extend JsView with @debug.Debug::{to_repr}

///|
pub impl Show for JsView with fn output(self, logger) {
  let s = match self {
    Undefined => "undefined"
    Null => "null"
    Bool(b) => if b { "true" } else { "false" }
    Number(n) => n.to_string()
    String(str) => str
    Array(v) | Function(v) | Object(v) | Symbol(v) | External(v) =>
      v.to_string()
    BigInt(n) => "\{n}n"
  }
  logger.write_string(s)
}

///|
pub extend JsView with Show::{output, to_string}

///|
pub fn Value::classify(self : Value) -> JsView raise HermesError {
  match self.value_type() {
    Undefined => Undefined
    Null => Null
    Bool => Bool(self.to_bool())
    Number => Number(self.to_double())
    String => String(self.to_string_strict())
    Symbol => Symbol(self)
    Function => Function(self)
    BigInt => BigInt(self.to_int64())
    External => External(self)
    Object => if self.is_array() { Array(self) } else { Object(self) }
  }
}

///|
/// Copy a `BytesView` slice into a newly allocated JavaScript `ArrayBuffer` without intermediate `Bytes`.
pub fn Value::from_bytes_view(
  rt : Runtime,
  view : BytesView,
) -> Value raise HermesError {
  let data = view.data()
  defer keep_alive_rt(rt.0)
  defer keep_alive_bytes(data)
  let b = mbt_hermes_val_bytes_slice(
    rt.0,
    data,
    view.start_offset(),
    view.length(),
  )
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
/// Ergonomic conversion into a `Value` within a `Runtime`.
pub(open) trait ToJsValue {
  fn to_js_value(Self, Runtime) -> Value raise HermesError
}

///|
pub impl ToJsValue for Value with fn to_js_value(self, _rt) {
  self
}

///|
pub extend Value with ToJsValue::{to_js_value}

///|
pub impl ToJsValue for Int32 with fn to_js_value(self, rt) {
  Value::from_int(rt, self)
}

///|
pub impl ToJsValue for UInt32 with fn to_js_value(self, rt) {
  Value::from_double(rt, self.to_double())
}

///|
pub impl ToJsValue for Int64 with fn to_js_value(self, rt) {
  Value::from_int64(rt, self)
}

///|
pub impl ToJsValue for Float with fn to_js_value(self, rt) {
  Value::from_double(rt, self.to_double())
}

///|
pub impl ToJsValue for Double with fn to_js_value(self, rt) {
  Value::from_double(rt, self)
}

///|
pub impl ToJsValue for Bool with fn to_js_value(self, rt) {
  Value::from_bool(rt, self)
}

///|
pub impl ToJsValue for String with fn to_js_value(self, rt) {
  Value::from_string(rt, self)
}

///|
pub impl ToJsValue for StringView with fn to_js_value(self, rt) {
  Value::from_string(rt, self.to_owned())
}

///|
pub impl ToJsValue for Bytes with fn to_js_value(self, rt) {
  Value::from_bytes(rt, self)
}

///|
pub impl ToJsValue for BytesView with fn to_js_value(self, rt) {
  Value::from_bytes_view(rt, self)
}

///|
pub impl[T : ToJsValue] ToJsValue for T? with fn to_js_value(self, rt) {
  match self {
    None => Value::null(rt)
    Some(v) => v.to_js_value(rt)
  }
}

///|
pub impl[T : ToJsValue] ToJsValue for ArrayView[T] with fn to_js_value(self, rt) {
  rt.array_of(self)
}

///|
pub impl[T : ToJsValue] ToJsValue for Array[T] with fn to_js_value(self, rt) {
  rt.array_of(self[:])
}

///|
/// Construct a JavaScript `Array` from any MoonBit slice whose elements implement `ToJsValue`.
pub fn[T : ToJsValue] Runtime::array_of(
  self : Runtime,
  items : ArrayView[T],
) -> Value raise HermesError {
  let n = items.length()
  let arr = self.new_array(length=n)
  for i in 0..<n {
    arr.set_index(i, items[i])
  }
  arr
}

///|
/// Construct a JavaScript object from `(key, value)` pairs whose values implement `ToJsValue`.
pub fn[T : ToJsValue] Runtime::object_of(
  self : Runtime,
  entries : ArrayView[(String, T)],
) -> Value raise HermesError {
  let obj = self.new_object()
  for pair in entries {
    obj.set(pair.0, pair.1)
  }
  obj
}

///|
/// Ergonomic decoding from a JavaScript `Value` into a MoonBit type.
pub(open) trait FromJsValue {
  fn from_js_value(Value) -> Self raise HermesError
}

///|
pub impl FromJsValue for Value with fn from_js_value(v) {
  v
}

///|
pub extend Value with FromJsValue::{from_js_value}

///|
pub impl FromJsValue for Bool with fn from_js_value(v) {
  v.to_bool()
}

///|
pub impl FromJsValue for Int32 with fn from_js_value(v) {
  v.to_int()
}

///|
pub impl FromJsValue for Int64 with fn from_js_value(v) {
  v.to_int64()
}

///|
pub impl FromJsValue for Double with fn from_js_value(v) {
  v.to_double()
}

///|
pub impl FromJsValue for String with fn from_js_value(v) {
  v.to_string_strict()
}

///|
pub impl FromJsValue for Bytes with fn from_js_value(v) {
  v.to_bytes()
}

///|
pub impl[T : FromJsValue] FromJsValue for T? with fn from_js_value(v) {
  if v.is_nullish() {
    None
  } else {
    Some(T::from_js_value(v))
  }
}

///|
pub impl[T : FromJsValue] FromJsValue for Array[T] with fn from_js_value(v) {
  if !v.is_array() {
    raise TypeError(message="expected JS Array")
  }
  let n = v.array_length()
  let out : Array[T] = Array(capacity=n)
  for i in 0..<n {
    out.push(T::from_js_value(v.get_index(i)))
  }
  out
}

///|
pub fn[T : FromJsValue] Value::decode(self : Value) -> T raise HermesError {
  T::from_js_value(self)
}

///|
pub fn[T : FromJsValue] Value::get_as(
  self : Value,
  key : String,
) -> T raise HermesError {
  T::from_js_value(self.get(key))
}

///|
/// Return own enumerable string property keys of `self` (`Object.keys(self)` semantics, without `eval`).
pub fn Value::keys(self : Value) -> Array[String] raise HermesError {
  defer keep_alive_val(self.box)
  let arr_box = mbt_hermes_val_own_keys(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  let arr : Value = { rt: self.rt, box: arr_box, }
  let n = arr.array_length()
  let out : Array[String] = Array(capacity=n)
  for i in 0..<n {
    out.push(arr.get_index(i).to_string_strict())
  }
  out
}

///|
/// Return own enumerable `(key, Value)` pairs of `self`.
pub fn Value::entries(self : Value) -> Array[(String, Value)] raise HermesError {
  let ks = self.keys()
  let out : Array[(String, Value)] = Array(capacity=ks.length())
  for k in ks {
    out.push((k, self.get(k)))
  }
  out
}

///|
/// Snapshot elements of a JS Array `self` and return a MoonBit `Iter[Value]`.
pub fn Value::iter_array(self : Value) -> Iter[Value] raise HermesError {
  if !self.is_array() {
    raise TypeError(message="expected JS Array")
  }
  let n = self.array_length()
  let out : Array[Value] = Array(capacity=n)
  for i in 0..<n {
    out.push(self.get_index(i))
  }
  out.iter()
}

///|
#alias("_[_]")
pub fn Value::get(self : Value, key : String) -> Value raise HermesError {
  defer keep_alive_val(self.box)
  let b = mbt_hermes_get_prop(self.rt, self.box, key)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  { rt: self.rt, box: b, }
}

///|
#alias("_[_]=_")
pub fn[V : ToJsValue] Value::set(
  self : Value,
  key : String,
  value : V,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  let jv = value.to_js_value(Runtime(self.rt))
  defer keep_alive_val(jv.box)
  let rc = mbt_hermes_set_prop(self.rt, self.box, key, jv.box)
  check_status(self.rt, rc)
}

///|
pub fn Value::has(self : Value, key : String) -> Bool raise HermesError {
  defer keep_alive_val(self.box)
  let r = mbt_hermes_has_prop(self.rt, self.box, key)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  r != 0
}

///|
pub fn Value::delete(self : Value, key : String) -> Bool raise HermesError {
  defer keep_alive_val(self.box)
  let r = mbt_hermes_delete_prop(self.rt, self.box, key)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  r != 0
}

///|
pub fn Value::array_length(self : Value) -> Int32 raise HermesError {
  defer keep_alive_val(self.box)
  let n = mbt_hermes_array_len(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  n
}

///|
pub fn Value::get_index(self : Value, index : Int32) -> Value raise HermesError {
  defer keep_alive_val(self.box)
  let b = mbt_hermes_get_elem(self.rt, self.box, index.reinterpret_as_uint())
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  { rt: self.rt, box: b, }
}

///|
pub fn[V : ToJsValue] Value::set_index(
  self : Value,
  index : Int32,
  value : V,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  let jv = value.to_js_value(Runtime(self.rt))
  defer keep_alive_val(jv.box)
  let rc = mbt_hermes_set_elem(
    self.rt,
    self.box,
    index.reinterpret_as_uint(),
    jv.box,
  )
  check_status(self.rt, rc)
}

///|
/// Invoke a JavaScript function `Value` with optional `this_` receiver and arguments.
pub fn Value::call(
  self : Value,
  args~ : ArrayView[Value] = [],
  this_? : Value,
) -> Value raise HermesError {
  let (recv_box, has_this) = match this_ {
    Some(t) => (t.box, 1)
    None => (self.box, 0)
  }
  defer keep_alive_val(recv_box)
  defer keep_alive_val(self.box)
  let n = args.length()
  let out = match n {
    0 => mbt_hermes_call_0(self.rt, self.box, recv_box, has_this)
    1 => {
      let a0 = args[0].box
      defer keep_alive_val(a0)
      mbt_hermes_call_1(self.rt, self.box, recv_box, has_this, a0)
    }
    2 => {
      let a0 = args[0].box
      let a1 = args[1].box
      defer keep_alive_val(a0)
      defer keep_alive_val(a1)
      mbt_hermes_call_2(self.rt, self.box, recv_box, has_this, a0, a1)
    }
    3 => {
      let a0 = args[0].box
      let a1 = args[1].box
      let a2 = args[2].box
      defer keep_alive_val(a0)
      defer keep_alive_val(a1)
      defer keep_alive_val(a2)
      mbt_hermes_call_3(self.rt, self.box, recv_box, has_this, a0, a1, a2)
    }
    _ => {
      let raw_argv = FixedArray::makei(n, fn(i) { args[i].box })
      defer keep_alive_vals(raw_argv)
      mbt_hermes_call(self.rt, self.box, recv_box, has_this, raw_argv, n)
    }
  }
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  { rt: self.rt, box: out, }
}

///|
/// Invoke a JavaScript function `Value` and discard its return value without
/// creating a `napi_ref`, `hk_value`, or MoonBit `Value` handle (and without
/// allocating a `FixedArray` for 0..4 arguments).
pub fn Value::call_void(
  self : Value,
  args~ : ArrayView[Value] = [],
  this_? : Value,
) -> Unit raise HermesError {
  let (recv_box, has_this) = match this_ {
    Some(t) => (t.box, 1)
    None => (self.box, 0)
  }
  defer keep_alive_val(recv_box)
  defer keep_alive_val(self.box)
  let n = args.length()
  match n {
    0 => mbt_hermes_call_void_0(self.rt, self.box, recv_box, has_this)
    1 => {
      let a0 = args[0].box
      defer keep_alive_val(a0)
      mbt_hermes_call_void_1(self.rt, self.box, recv_box, has_this, a0)
    }
    2 => {
      let a0 = args[0].box
      let a1 = args[1].box
      defer keep_alive_val(a0)
      defer keep_alive_val(a1)
      mbt_hermes_call_void_2(self.rt, self.box, recv_box, has_this, a0, a1)
    }
    3 => {
      let a0 = args[0].box
      let a1 = args[1].box
      let a2 = args[2].box
      defer keep_alive_val(a0)
      defer keep_alive_val(a1)
      defer keep_alive_val(a2)
      mbt_hermes_call_void_3(self.rt, self.box, recv_box, has_this, a0, a1, a2)
    }
    4 => {
      let a0 = args[0].box
      let a1 = args[1].box
      let a2 = args[2].box
      let a3 = args[3].box
      defer keep_alive_val(a0)
      defer keep_alive_val(a1)
      defer keep_alive_val(a2)
      defer keep_alive_val(a3)
      mbt_hermes_call_void_4(
        self.rt,
        self.box,
        recv_box,
        has_this,
        a0,
        a1,
        a2,
        a3,
      )
    }
    _ => {
      let raw_argv = FixedArray::makei(n, fn(i) { args[i].box })
      defer keep_alive_vals(raw_argv)
      mbt_hermes_call_void(self.rt, self.box, recv_box, has_this, raw_argv, n)
    }
  }
  check_status(self.rt, mbt_hermes_last_status(self.rt))
}

///|
/// `self[key] = v` with a JS number, created inside one C `napi_handle_scope`:
/// no `hk_value`, `napi_ref`, `ValueShell` or MoonBit `Value` is allocated.
/// A throwing setter / frozen-object failure raises like `Value::set`.
pub fn Value::set_double(
  self : Value,
  key : String,
  v : Double,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  check_status(self.rt, mbt_hermes_set_prop_f64(self.rt, self.box, key, v))
}

///|
/// Zero-box `self[key] = v` with a JS (int32) number. See `Value::set_double`.
pub fn Value::set_int(
  self : Value,
  key : String,
  v : Int32,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  check_status(self.rt, mbt_hermes_set_prop_i32(self.rt, self.box, key, v))
}

///|
/// Zero-box `self[key] = v` with a JS boolean. See `Value::set_double`.
pub fn Value::set_bool(
  self : Value,
  key : String,
  v : Bool,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  check_status(
    self.rt,
    mbt_hermes_set_prop_bool(self.rt, self.box, key, if v { 1 } else { 0 }),
  )
}

///|
/// Zero-box `self[key] = v` with a JS string copied straight from the MoonBit
/// UTF-16 buffer. See `Value::set_double`.
pub fn Value::set_string(
  self : Value,
  key : String,
  v : String,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  check_status(self.rt, mbt_hermes_set_prop_str(self.rt, self.box, key, v))
}

///|
/// Zero-box `self[key] = null`. See `Value::set_double`.
pub fn Value::set_null(self : Value, key : String) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  check_status(self.rt, mbt_hermes_set_prop_null(self.rt, self.box, key))
}

///|
/// Zero-box `self[key]` read: the JS number, or `fallback` when the property
/// is not a number, `self` is not an object / was released, the runtime is
/// closed, or a getter throws (the exception is cleared, never raised).
pub fn Value::get_double_or(
  self : Value,
  key : String,
  fallback : Double,
) -> Double {
  defer keep_alive_val(self.box)
  mbt_hermes_get_prop_f64_or(self.rt, self.box, key, fallback)
}

///|
/// Zero-box `self[key]` read as int32 (same conversion as `Value::to_int`),
/// or `fallback` under the conditions documented on `Value::get_double_or`.
pub fn Value::get_int_or(self : Value, key : String, fallback : Int32) -> Int32 {
  defer keep_alive_val(self.box)
  mbt_hermes_get_prop_i32_or(self.rt, self.box, key, fallback)
}

///|
/// `self(a0, a1)` with two JS numbers and `this = undefined`, discarding the
/// result. Arguments are created inside one C `napi_handle_scope` with no
/// `hk_value` / `napi_ref` / `ValueShell` / `FixedArray` allocation.
pub fn Value::call_void_f64_2(
  self : Value,
  a0 : Double,
  a1 : Double,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  mbt_hermes_call_void_f64_2(self.rt, self.box, a0, a1)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
}

///|
/// `self(a0, a1, a2, a3)` with two JS numbers followed by two existing values,
/// `this = undefined`, result discarded. See `Value::call_void_f64_2`.
pub fn Value::call_void_f64_2_val_2(
  self : Value,
  a0 : Double,
  a1 : Double,
  a2 : Value,
  a3 : Value,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  defer keep_alive_val(a2.box)
  defer keep_alive_val(a3.box)
  mbt_hermes_call_void_f64_2_val_2(self.rt, self.box, a0, a1, a2.box, a3.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
}

///|
/// `self(a0)` with a JS string, `this = undefined`, result discarded.
/// See `Value::call_void_f64_2`.
pub fn Value::call_void_str_1(
  self : Value,
  a0 : String,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  mbt_hermes_call_void_str_1(self.rt, self.box, a0)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
}

///|
/// `self(a0, a1)` with two JS strings, `this = undefined`, result discarded.
/// See `Value::call_void_f64_2`.
pub fn Value::call_void_str_2(
  self : Value,
  a0 : String,
  a1 : String,
) -> Unit raise HermesError {
  defer keep_alive_val(self.box)
  mbt_hermes_call_void_str_2(self.rt, self.box, a0, a1)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
}

///|
/// Invoke `globalThis[name](...args)` directly without allocating an intermediate function handle.
pub fn Runtime::call_global(
  self : Runtime,
  name : String,
  args~ : ArrayView[Value] = [],
) -> Value raise HermesError {
  defer keep_alive_rt(self.0)
  let n = args.length()
  let out = match n {
    0 => mbt_hermes_call_global_0(self.0, name)
    1 => {
      let a0 = args[0].box
      defer keep_alive_val(a0)
      mbt_hermes_call_global_1(self.0, name, a0)
    }
    2 => {
      let a0 = args[0].box
      let a1 = args[1].box
      defer keep_alive_val(a0)
      defer keep_alive_val(a1)
      mbt_hermes_call_global_2(self.0, name, a0, a1)
    }
    3 => {
      let a0 = args[0].box
      let a1 = args[1].box
      let a2 = args[2].box
      defer keep_alive_val(a0)
      defer keep_alive_val(a1)
      defer keep_alive_val(a2)
      mbt_hermes_call_global_3(self.0, name, a0, a1, a2)
    }
    _ => {
      let raw_argv = FixedArray::makei(n, fn(i) { args[i].box })
      defer keep_alive_vals(raw_argv)
      mbt_hermes_call_global(self.0, name, raw_argv, n)
    }
  }
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: out, }
}

///|
/// Create a JavaScript `Array` of `number`s from `FixedArray[Double]` without JSON encoding.
pub fn Value::from_number_array(
  rt : Runtime,
  values : FixedArray[Double],
) -> Value raise HermesError {
  defer keep_alive_rt(rt.0)
  let b = mbt_hermes_val_f64_array(rt.0, values, values.length())
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  { rt: rt.0, box: b, }
}

///|
/// Zero-box Host -> JS `(Int, Int) -> Int` invocation.
pub fn Value::call_int2(
  self : Value,
  a : Int32,
  b : Int32,
) -> Int32 raise HermesError {
  defer keep_alive_val(self.box)
  let out = mbt_hermes_call_i32_2(self.rt, self.box, a, b)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  out
}

///|
/// Zero-box Host -> JS `(Int, Int) -> Int` invocation returning `fallback` on failure without raising.
pub fn Value::call_int2_or(
  self : Value,
  a : Int32,
  b : Int32,
  fallback : Int32,
) -> Int32 {
  defer keep_alive_val(self.box)
  let out = mbt_hermes_call_i32_2(self.rt, self.box, a, b)
  if mbt_hermes_last_status(self.rt) == 0 {
    out
  } else {
    fallback
  }
}

///|
pub fn Value::json_stringify(self : Value) -> String raise HermesError {
  defer keep_alive_val(self.box)
  let s = mbt_hermes_json_stringify(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  s
}

///|
/// Serialize `self` using `JSON.stringify(val, null, indent)` with configurable indentation.
pub fn Value::to_json_pretty(
  self : Value,
  indent~ : Int32 = 2,
) -> String raise HermesError {
  fn release_quiet(v : Value) {
    v.release() catch {
      _ => ()
    }
  }
  defer keep_alive_val(self.box)
  let rt = Runtime(self.rt)
  let g = rt.global()
  defer release_quiet(g)
  let json_obj = g.get("JSON")
  defer release_quiet(json_obj)
  let stringify_fn = json_obj.get("stringify")
  defer release_quiet(stringify_fn)
  let null_v = Value::null(rt)
  defer release_quiet(null_v)
  let indent_v = Value::from_int(rt, indent)
  defer release_quiet(indent_v)
  let out = stringify_fn.call(this_=json_obj, args=[self, null_v, indent_v])
  defer release_quiet(out)
  if out.is_undefined() {
    ""
  } else {
    out.to_string_strict()
  }
}

///|
pub fn Runtime::json_parse(
  self : Runtime,
  json : String,
) -> Value raise HermesError {
  defer keep_alive_rt(self.0)
  let b = mbt_hermes_json_parse(self.0, json)
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: b, }
}
