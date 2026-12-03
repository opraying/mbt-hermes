// Complete, Zero-Copy, Deterministic Node-API (N-API v10) Producer SDK for MoonBit.
// Supports dynamic `.node` (`.dylib`/`.so`/`.dll`) plugins & static App Store modules
// with Scoped Plugin GIL, Zero-Copy External/In-Place Buffers, Type-Tagged `WrapKey[T]`,
// `JsRef`, `HandleScope`, background `spawn_async` (`napi_async_work`), and multi-thread
// `ThreadsafeFunction[T]` (`napi_threadsafe_function`).

///|
/// - **Overlay**: c-procedural

///|
/// Structured JS exception raised by a MoonBit Node-API addon handler.
#derive(Eq, Debug)
pub(all) suberror AddonError {
  TypeError(message~ : String)
  RangeError(message~ : String)
  Error(message~ : String)
}

///|
pub extend AddonError with Eq::{equal, not_equal}

///|
pub extend AddonError with @debug.Debug::{to_repr}

///|
pub fn AddonError::message(self : AddonError) -> String {
  match self {
    TypeError(message~) | RangeError(message~) | Error(message~) => message
  }
}

///|
pub fn AddonError::domain(self : AddonError) -> String {
  ignore(self)
  "NapiAddon"
}

///|
pub fn AddonError::code(self : AddonError) -> Int32 {
  match self {
    TypeError(_) => 1
    RangeError(_) => 2
    Error(_) => 3
  }
}

///|
pub impl Show for AddonError with fn output(self, logger) {
  let prefix = match self {
    TypeError(_) => "TypeError: "
    RangeError(_) => "RangeError: "
    Error(_) => "Error: "
  }
  logger.write_string(prefix)
  logger.write_string(self.message())
}

///|
pub extend AddonError with Show::{output, to_string}

///|
/// Standard Node-API `napi_valuetype` classification.
#derive(Eq, Debug)
pub(all) enum NapiValType {
  Undefined
  Null
  Boolean
  Number
  String
  Symbol
  Object
  Function
  External
  BigInt
}

///|
pub extend NapiValType with Eq::{equal, not_equal}

///|
pub extend NapiValType with @debug.Debug::{to_repr}

///|
pub impl Show for NapiValType with fn output(self, logger) {
  let s = match self {
    Undefined => "undefined"
    Null => "null"
    Boolean => "boolean"
    Number => "number"
    String => "string"
    Symbol => "symbol"
    Object => "object"
    Function => "function"
    External => "external"
    BigInt => "bigint"
  }
  logger.write_string(s)
}

///|
pub extend NapiValType with Show::{output, to_string}

///|
#borrow(obj)
extern "C" fn c_keep_alive_bytes(obj : Bytes) -> Unit = "mbt_napi_addon_keep_alive"

///|
#borrow(name_utf8)
extern "C" fn c_new_fn(
  env_u : UInt64,
  name_utf8 : Bytes,
  cb_id : Int32,
  invoke : FuncRef[(Int32, UInt64, UInt64, Int32, UInt64) -> UInt64],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> UInt64 = "mbt_napi_addon_new_fn"

///|
#borrow(name_utf8)
extern "C" fn c_def_fn(
  env_u : UInt64,
  exports_u : UInt64,
  name_utf8 : Bytes,
  cb_id : Int32,
  invoke : FuncRef[(Int32, UInt64, UInt64, Int32, UInt64) -> UInt64],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_napi_addon_def_fn"

///|
extern "C" fn c_open_scope(env_u : UInt64) -> UInt64 = "mbt_napi_addon_open_scope"

///|
extern "C" fn c_close_scope(env_u : UInt64, sc_u : UInt64) -> Unit = "mbt_napi_addon_close_scope"

///|
extern "C" fn c_global(env_u : UInt64) -> UInt64 = "mbt_napi_addon_global"

///|
extern "C" fn c_undefined(env_u : UInt64) -> UInt64 = "mbt_napi_addon_undefined"

///|
extern "C" fn c_null(env_u : UInt64) -> UInt64 = "mbt_napi_addon_null"

///|
extern "C" fn c_mk_int(env_u : UInt64, v : Int32) -> UInt64 = "mbt_napi_addon_mk_int"

///|
extern "C" fn c_mk_uint(env_u : UInt64, v : UInt32) -> UInt64 = "mbt_napi_addon_mk_uint"

///|
extern "C" fn c_mk_int64(env_u : UInt64, v : Int64) -> UInt64 = "mbt_napi_addon_mk_int64"

///|
extern "C" fn c_mk_double(env_u : UInt64, v : Double) -> UInt64 = "mbt_napi_addon_mk_double"

///|
extern "C" fn c_mk_bool(env_u : UInt64, v : Int32) -> UInt64 = "mbt_napi_addon_mk_bool"

///|
extern "C" fn c_mk_bigint_i64(env_u : UInt64, v : Int64) -> UInt64 = "mbt_napi_addon_mk_bigint_i64"

///|
extern "C" fn c_mk_bigint_u64(env_u : UInt64, v : UInt64) -> UInt64 = "mbt_napi_addon_mk_bigint_u64"

///|
extern "C" fn c_mk_date(env_u : UInt64, time_ms : Double) -> UInt64 = "mbt_napi_addon_mk_date"

///|
extern "C" fn c_mk_object(env_u : UInt64) -> UInt64 = "mbt_napi_addon_mk_object"

///|
extern "C" fn c_mk_array(env_u : UInt64, len : Int32) -> UInt64 = "mbt_napi_addon_mk_array"

///|
#borrow(s)
extern "C" fn c_mk_string(env_u : UInt64, s : String) -> UInt64 = "mbt_napi_addon_mk_string"

///|
#borrow(b)
extern "C" fn c_mk_bytes(env_u : UInt64, b : Bytes) -> UInt64 = "mbt_napi_addon_mk_bytes"

///|
#borrow(b)
extern "C" fn c_mk_bytes_slice(
  env_u : UInt64,
  b : Bytes,
  offset : Int32,
  slice_len : Int32,
) -> UInt64 = "mbt_napi_addon_mk_bytes_slice"

///|
#borrow(ptr_out)
extern "C" fn c_alloc_ab(
  env_u : UInt64,
  byte_len : Int32,
  ptr_out : FixedArray[UInt64],
) -> UInt64 = "mbt_napi_addon_alloc_ab"

///|
#borrow(ptr_out)
extern "C" fn c_alloc_u8(
  env_u : UInt64,
  byte_len : Int32,
  ptr_out : FixedArray[UInt64],
) -> UInt64 = "mbt_napi_addon_alloc_u8"

///|
#borrow(b)
extern "C" fn c_mk_ext_ab(env_u : UInt64, b : Bytes) -> UInt64 = "mbt_napi_addon_mk_ext_ab"

///|
#borrow(b)
extern "C" fn c_mk_ext_u8(env_u : UInt64, b : Bytes) -> UInt64 = "mbt_napi_addon_mk_ext_u8"

///|
extern "C" fn c_typeof(env_u : UInt64, val_u : UInt64) -> Int32 = "mbt_napi_addon_typeof"

///|
extern "C" fn c_check_kind(
  env_u : UInt64,
  val_u : UInt64,
  kind : Int32,
) -> Int32 = "mbt_napi_addon_check_kind"

///|
extern "C" fn c_strict_equals(
  env_u : UInt64,
  a_u : UInt64,
  b_u : UInt64,
) -> Int32 = "mbt_napi_addon_strict_equals"

///|
#borrow(ok_out)
extern "C" fn c_val_bool(
  env_u : UInt64,
  val_u : UInt64,
  ok_out : FixedArray[Int32],
) -> Int32 = "mbt_napi_addon_val_bool"

///|
#borrow(ok_out)
extern "C" fn c_val_int(
  env_u : UInt64,
  val_u : UInt64,
  ok_out : FixedArray[Int32],
) -> Int32 = "mbt_napi_addon_val_int"

///|
#borrow(ok_out)
extern "C" fn c_val_uint(
  env_u : UInt64,
  val_u : UInt64,
  ok_out : FixedArray[Int32],
) -> UInt32 = "mbt_napi_addon_val_uint"

///|
#borrow(ok_out)
extern "C" fn c_val_int64(
  env_u : UInt64,
  val_u : UInt64,
  ok_out : FixedArray[Int32],
) -> Int64 = "mbt_napi_addon_val_int64"

///|
#borrow(ok_out)
extern "C" fn c_val_double(
  env_u : UInt64,
  val_u : UInt64,
  ok_out : FixedArray[Int32],
) -> Double = "mbt_napi_addon_val_double"

///|
#borrow(ok_out)
extern "C" fn c_val_date(
  env_u : UInt64,
  val_u : UInt64,
  ok_out : FixedArray[Int32],
) -> Double = "mbt_napi_addon_val_date"

///|
#borrow(ll_out, ok_out)
extern "C" fn c_val_bigint_i64(
  env_u : UInt64,
  val_u : UInt64,
  ll_out : FixedArray[Int32],
  ok_out : FixedArray[Int32],
) -> Int64 = "mbt_napi_addon_val_bigint_i64"

///|
#borrow(ll_out, ok_out)
extern "C" fn c_val_bigint_u64(
  env_u : UInt64,
  val_u : UInt64,
  ll_out : FixedArray[Int32],
  ok_out : FixedArray[Int32],
) -> UInt64 = "mbt_napi_addon_val_bigint_u64"

///|
#borrow(ok_out)
extern "C" fn c_val_string(
  env_u : UInt64,
  val_u : UInt64,
  ok_out : FixedArray[Int32],
) -> String = "mbt_napi_addon_val_string"

///|
#borrow(ok_out)
extern "C" fn c_val_bytes(
  env_u : UInt64,
  val_u : UInt64,
  ok_out : FixedArray[Int32],
) -> Bytes = "mbt_napi_addon_val_bytes"

///|
#borrow(ptr_out, len_out)
extern "C" fn c_bytes_view(
  env_u : UInt64,
  val_u : UInt64,
  ptr_out : FixedArray[UInt64],
  len_out : FixedArray[Int32],
) -> Int32 = "mbt_napi_addon_bytes_view"

///|
#borrow(src_bytes)
extern "C" fn c_write_bytes_slice(
  env_u : UInt64,
  val_u : UInt64,
  dst_off : Int32,
  src_bytes : Bytes,
  src_off : Int32,
  src_len : Int32,
) -> Int32 = "mbt_napi_addon_write_bytes_slice"

///|
extern "C" fn c_argv_at(argv_u : UInt64, idx : Int32) -> UInt64 = "mbt_napi_addon_argv_at"

///|
#borrow(ok_out)
extern "C" fn c_arg_int(
  env_u : UInt64,
  argv_u : UInt64,
  idx : Int32,
  ok_out : FixedArray[Int32],
) -> Int32 = "mbt_napi_addon_arg_int"

///|
#borrow(ok_out)
extern "C" fn c_arg_double(
  env_u : UInt64,
  argv_u : UInt64,
  idx : Int32,
  ok_out : FixedArray[Int32],
) -> Double = "mbt_napi_addon_arg_double"

///|
#borrow(ok_out)
extern "C" fn c_arg_string(
  env_u : UInt64,
  argv_u : UInt64,
  idx : Int32,
  ok_out : FixedArray[Int32],
) -> String = "mbt_napi_addon_arg_string"

///|
#borrow(ok_out)
extern "C" fn c_arg_bytes(
  env_u : UInt64,
  argv_u : UInt64,
  idx : Int32,
  ok_out : FixedArray[Int32],
) -> Bytes = "mbt_napi_addon_arg_bytes"

///|
#borrow(key_u16, val_u16)
extern "C" fn c_set_string(
  env_u : UInt64,
  obj_u : UInt64,
  key_u16 : String,
  val_u16 : String,
) -> Int32 = "mbt_napi_addon_set_string"

///|
#borrow(key_u16)
extern "C" fn c_set_int(
  env_u : UInt64,
  obj_u : UInt64,
  key_u16 : String,
  v : Int32,
) -> Int32 = "mbt_napi_addon_set_int"

///|
#borrow(key_u16, ok_out)
extern "C" fn c_get_prop_u16(
  env_u : UInt64,
  obj_u : UInt64,
  key_u16 : String,
  ok_out : FixedArray[Int32],
) -> UInt64 = "mbt_napi_addon_get_prop_u16"

///|
#borrow(key_u16)
extern "C" fn c_set_prop_u16(
  env_u : UInt64,
  obj_u : UInt64,
  key_u16 : String,
  val_u : UInt64,
) -> Int32 = "mbt_napi_addon_set_prop_u16"

///|
#borrow(key_u16)
extern "C" fn c_has_prop_u16(
  env_u : UInt64,
  obj_u : UInt64,
  key_u16 : String,
  own_only : Int32,
) -> Int32 = "mbt_napi_addon_has_prop_u16"

///|
#borrow(key_u16)
extern "C" fn c_del_prop_u16(
  env_u : UInt64,
  obj_u : UInt64,
  key_u16 : String,
) -> Int32 = "mbt_napi_addon_del_prop_u16"

///|
#borrow(ok_out)
extern "C" fn c_prop_names(
  env_u : UInt64,
  obj_u : UInt64,
  ok_out : FixedArray[Int32],
) -> UInt64 = "mbt_napi_addon_prop_names"

///|
extern "C" fn c_array_len(env_u : UInt64, arr_u : UInt64) -> Int32 = "mbt_napi_addon_array_len"

///|
#borrow(ok_out)
extern "C" fn c_get_elem(
  env_u : UInt64,
  arr_u : UInt64,
  idx : Int32,
  ok_out : FixedArray[Int32],
) -> UInt64 = "mbt_napi_addon_get_elem"

///|
extern "C" fn c_set_elem(
  env_u : UInt64,
  arr_u : UInt64,
  idx : Int32,
  val_u : UInt64,
) -> Int32 = "mbt_napi_addon_set_elem"

///|
#borrow(argv_raw, ok_out)
extern "C" fn c_call_fn(
  env_u : UInt64,
  recv_u : UInt64,
  fn_u : UInt64,
  argv_raw : FixedArray[UInt64],
  argc : Int32,
  ok_out : FixedArray[Int32],
) -> UInt64 = "mbt_napi_addon_call_fn"

///|
#borrow(argv_raw, ok_out)
extern "C" fn c_new_instance(
  env_u : UInt64,
  ctor_u : UInt64,
  argv_raw : FixedArray[UInt64],
  argc : Int32,
  ok_out : FixedArray[Int32],
) -> UInt64 = "mbt_napi_addon_new_instance"

///|
extern "C" fn c_ref_new(
  env_u : UInt64,
  val_u : UInt64,
  init_rc : Int32,
) -> UInt64 = "mbt_napi_addon_ref_new"

///|
extern "C" fn c_ref_get(env_u : UInt64, ref_u : UInt64) -> UInt64 = "mbt_napi_addon_ref_get"

///|
extern "C" fn c_ref_inc(env_u : UInt64, ref_u : UInt64) -> Int32 = "mbt_napi_addon_ref_inc"

///|
extern "C" fn c_ref_dec(env_u : UInt64, ref_u : UInt64) -> Int32 = "mbt_napi_addon_ref_dec"

///|
extern "C" fn c_ref_free(env_u : UInt64, ref_u : UInt64) -> Unit = "mbt_napi_addon_ref_free"

///|
extern "C" fn c_wrap(
  env_u : UInt64,
  obj_u : UInt64,
  tag_lo : UInt64,
  tag_hi : UInt64,
  key_id : Int32,
  slot_id : Int32,
  drop_cb : FuncRef[(Int32, Int32) -> Unit],
) -> Int32 = "mbt_napi_addon_wrap"

///|
#borrow(slot_out)
extern "C" fn c_unwrap(
  env_u : UInt64,
  obj_u : UInt64,
  tag_lo : UInt64,
  tag_hi : UInt64,
  expected_key_id : Int32,
  slot_out : FixedArray[Int32],
) -> Int32 = "mbt_napi_addon_unwrap"

///|
#borrow(slot_out)
extern "C" fn c_remove_wrap(
  env_u : UInt64,
  obj_u : UInt64,
  tag_lo : UInt64,
  tag_hi : UInt64,
  expected_key_id : Int32,
  slot_out : FixedArray[Int32],
) -> Int32 = "mbt_napi_addon_remove_wrap"

///|
#borrow(msg_u16)
extern "C" fn c_mk_error(
  env_u : UInt64,
  kind : Int32,
  msg_u16 : String,
) -> UInt64 = "mbt_napi_addon_mk_error"

///|
#borrow(msg_u16)
extern "C" fn c_throw(env_u : UInt64, kind : Int32, msg_u16 : String) -> Unit = "mbt_napi_addon_throw"

///|
#borrow(def_out)
extern "C" fn c_promise_new(
  env_u : UInt64,
  def_out : FixedArray[UInt64],
) -> UInt64 = "mbt_napi_addon_promise_new"

///|
extern "C" fn c_promise_settle(
  env_u : UInt64,
  def_u : UInt64,
  val_u : UInt64,
  is_resolve : Int32,
) -> Int32 = "mbt_napi_addon_promise_settle"

///|
extern "C" fn c_mk_resolved_promise(env_u : UInt64, val_u : UInt64) -> UInt64 = "mbt_napi_addon_mk_resolved_promise"

///|
#borrow(name_utf8)
extern "C" fn c_spawn_async(
  env_u : UInt64,
  name_utf8 : Bytes,
  job_id : Int32,
  exec_fn : FuncRef[(Int32) -> Unit],
  comp_fn : FuncRef[(Int32, UInt64, UInt64, Int32) -> Unit],
) -> UInt64 = "mbt_napi_addon_spawn_async"

///|
#borrow(name_utf8)
extern "C" fn c_tsfn_new(
  env_u : UInt64,
  name_utf8 : Bytes,
  cb_val_u : UInt64,
  max_queue_size : Int32,
  tsfn_id : Int32,
  call_js_fn : FuncRef[(Int32, UInt64, UInt64, Int32) -> Unit],
  drop_fn : FuncRef[(Int32) -> Unit],
) -> UInt64 = "mbt_napi_addon_tsfn_new"

///|
extern "C" fn c_tsfn_call(
  tsfn_u : UInt64,
  item_id : Int32,
  blocking : Int32,
) -> Int32 = "mbt_napi_addon_tsfn_call"

///|
extern "C" fn c_tsfn_acquire(tsfn_u : UInt64) -> Int32 = "mbt_napi_addon_tsfn_acquire"

///|
extern "C" fn c_tsfn_ref(
  env_u : UInt64,
  tsfn_u : UInt64,
  is_ref : Int32,
) -> Int32 = "mbt_napi_addon_tsfn_ref"

///|
extern "C" fn c_tsfn_release(tsfn_u : UInt64, is_abort : Int32) -> Int32 = "mbt_napi_addon_tsfn_release"

///|
extern "C" fn c_gil_enter_mt() -> Int32 = "mbt_napi_addon_gil_enter_mt"

///|
extern "C" fn c_gil_exit_mt(acq : Int32) -> Unit = "mbt_napi_addon_gil_exit_mt"

///|
extern "C" fn c_set_plugin_entry(
  cb_id : Int32,
  setup_fn : FuncRef[(Int32, UInt64, UInt64) -> UInt64],
) -> Unit = "mbt_napi_addon_set_plugin_entry"

///|
extern "C" fn c_on_cleanup(
  env_u : UInt64,
  cb_id : Int32,
  run_and_drop : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_napi_addon_on_cleanup"

///|
fn throw_addon_error(env_u : UInt64, err : AddonError) -> Unit {
  match err {
    TypeError(message~) => c_throw(env_u, 1, message)
    RangeError(message~) => c_throw(env_u, 2, message)
    Error(message~) => c_throw(env_u, 0, message)
  }
}

///|
fn make_addon_error_val(env_u : UInt64, err : AddonError) -> UInt64 {
  match err {
    TypeError(message~) => c_mk_error(env_u, 1, message)
    RangeError(message~) => c_mk_error(env_u, 2, message)
    Error(message~) => c_mk_error(env_u, 0, message)
  }
}

///|
/// Node-API environment handle (`napi_env`), valid for the duration of a synchronous
/// callback, `AsyncWork` completion handler, or `ThreadsafeFunction` main-thread delivery.
struct Env(UInt64)

///|
/// Stack-scoped Node-API value handle (`napi_value`). To retain across turns, wrap in `JsRef`.
struct JsValue(UInt64)

///|
pub fn Env::raw_ptr(self : Env) -> UInt64 {
  self.0
}

///|
pub fn Env::from_raw(raw : UInt64) -> Env {
  Env(raw)
}

///|
pub fn JsValue::raw_ptr(self : JsValue) -> UInt64 {
  self.0
}

///|
pub fn JsValue::from_raw(raw : UInt64) -> JsValue {
  JsValue(raw)
}

///|
/// Execute `f` inside a fresh `napi_handle_scope`, reclaiming all temporary `JsValue`
/// handles deterministically when the scope exits (essential for large loops!).
pub fn[T] Env::with_handle_scope(self : Env, f : () -> T raise?) -> T raise? {
  let sc = c_open_scope(self.0)
  if sc == 0UL {
    abort("napi_open_handle_scope failed")
  }
  defer c_close_scope(self.0, sc)
  f()
}

///|
pub fn Env::global(self : Env) -> JsValue {
  JsValue(c_global(self.0))
}

///|
pub fn Env::undefined(self : Env) -> JsValue {
  JsValue(c_undefined(self.0))
}

///|
pub fn Env::null(self : Env) -> JsValue {
  JsValue(c_null(self.0))
}

///|
pub fn Env::bool(self : Env, v : Bool) -> JsValue {
  JsValue(c_mk_bool(self.0, if v { 1 } else { 0 }))
}

///|
pub fn Env::int(self : Env, v : Int32) -> JsValue {
  JsValue(c_mk_int(self.0, v))
}

///|
pub fn Env::uint(self : Env, v : UInt32) -> JsValue {
  JsValue(c_mk_uint(self.0, v))
}

///|
pub fn Env::int64(self : Env, v : Int64) -> JsValue {
  JsValue(c_mk_int64(self.0, v))
}

///|
pub fn Env::double(self : Env, v : Double) -> JsValue {
  JsValue(c_mk_double(self.0, v))
}

///|
pub fn Env::bigint_int64(self : Env, v : Int64) -> JsValue {
  JsValue(c_mk_bigint_i64(self.0, v))
}

///|
pub fn Env::bigint_uint64(self : Env, v : UInt64) -> JsValue {
  JsValue(c_mk_bigint_u64(self.0, v))
}

///|
pub fn Env::date(self : Env, epoch_ms : Double) -> JsValue {
  JsValue(c_mk_date(self.0, epoch_ms))
}

///|
pub fn Env::string(self : Env, s : String) -> JsValue {
  JsValue(c_mk_string(self.0, s))
}

///|
pub fn Env::new_object(self : Env) -> JsValue {
  JsValue(c_mk_object(self.0))
}

///|
pub fn Env::new_array(self : Env, length~ : Int32 = 0) -> JsValue {
  JsValue(c_mk_array(self.0, length))
}

///|
/// Copy `bytes` into a newly allocated JS `Uint8Array`.
pub fn Env::bytes_copy(self : Env, bytes : Bytes) -> JsValue {
  JsValue(c_mk_bytes(self.0, bytes))
}

///|
/// Copy a `BytesView` slice into a newly allocated JS `Uint8Array` without intermediate `Bytes`.
pub fn Env::bytes_copy_view(self : Env, view : BytesView) -> JsValue {
  let data = view.data()
  defer c_keep_alive_bytes(data)
  JsValue(c_mk_bytes_slice(self.0, data, view.start_offset(), view.length()))
}

///|
/// Allocate an `ArrayBuffer` of `byte_len` directly inside Hermes and return `(ab, raw_data_ptr)`
/// so native C/OS calls can write into JS memory with **zero intermediate copies**!
pub fn Env::alloc_arraybuffer(
  self : Env,
  byte_len : Int32,
) -> (JsValue, UInt64) raise AddonError {
  let ptr : FixedArray[UInt64] = [0UL]
  let ab = c_alloc_ab(self.0, byte_len, ptr)
  if ab == 0UL {
    raise Error(message="napi_create_arraybuffer failed (len=\{byte_len})")
  }
  (JsValue(ab), ptr[0])
}

///|
/// Allocate a `Uint8Array` of `byte_len` directly inside Hermes and return `(u8_view, raw_data_ptr)`.
pub fn Env::alloc_uint8array(
  self : Env,
  byte_len : Int32,
) -> (JsValue, UInt64) raise AddonError {
  let ptr : FixedArray[UInt64] = [0UL]
  let u8 = c_alloc_u8(self.0, byte_len, ptr)
  if u8 == 0UL {
    raise Error(message="napi_create_typedarray failed (len=\{byte_len})")
  }
  (JsValue(u8), ptr[0])
}

///|
/// Expose MoonBit `Bytes` to JS as an `ArrayBuffer` with **0-byte copy**: pins `bytes` via
/// Perceus RC (`moonbit_incref`) until Hermes GC finalizes the `ArrayBuffer`.
pub fn Env::external_arraybuffer(
  self : Env,
  bytes : Bytes,
) -> JsValue raise AddonError {
  let ab = c_mk_ext_ab(self.0, bytes)
  if ab == 0UL {
    raise Error(message="napi_create_external_arraybuffer failed")
  }
  JsValue(ab)
}

///|
/// Expose MoonBit `Bytes` to JS as a `Uint8Array` with **0-byte copy**!
pub fn Env::external_uint8array(
  self : Env,
  bytes : Bytes,
) -> JsValue raise AddonError {
  let u8 = c_mk_ext_u8(self.0, bytes)
  if u8 == 0UL {
    raise Error(message="external Uint8Array creation failed")
  }
  JsValue(u8)
}

///|
pub fn JsValue::typeof_(self : JsValue, env : Env) -> NapiValType {
  match c_typeof(env.0, self.0) {
    1 => Null
    2 => Boolean
    3 => Number
    4 => String
    5 => Symbol
    6 => Object
    7 => Function
    8 => External
    9 => BigInt
    _ => Undefined
  }
}

///|
pub fn JsValue::is_undefined(self : JsValue, env : Env) -> Bool {
  self.0 == 0UL || c_typeof(env.0, self.0) == 0
}

///|
pub fn JsValue::is_null(self : JsValue, env : Env) -> Bool {
  c_typeof(env.0, self.0) == 1
}

///|
pub fn JsValue::is_null_or_undefined(self : JsValue, env : Env) -> Bool {
  let t = c_typeof(env.0, self.0)
  self.0 == 0UL || t == 0 || t == 1
}

///|
pub fn JsValue::is_array(self : JsValue, env : Env) -> Bool {
  c_check_kind(env.0, self.0, 0) != 0
}

///|
pub fn JsValue::is_typedarray(self : JsValue, env : Env) -> Bool {
  c_check_kind(env.0, self.0, 1) != 0
}

///|
pub fn JsValue::is_arraybuffer(self : JsValue, env : Env) -> Bool {
  c_check_kind(env.0, self.0, 2) != 0
}

///|
pub fn JsValue::is_dataview(self : JsValue, env : Env) -> Bool {
  c_check_kind(env.0, self.0, 3) != 0
}

///|
pub fn JsValue::is_bytes_view(self : JsValue, env : Env) -> Bool {
  let p : FixedArray[UInt64] = [0UL]
  let l : FixedArray[Int32] = [0]
  c_bytes_view(env.0, self.0, p, l) != 0
}

///|
pub fn JsValue::is_date(self : JsValue, env : Env) -> Bool {
  c_check_kind(env.0, self.0, 4) != 0
}

///|
pub fn JsValue::is_promise(self : JsValue, env : Env) -> Bool {
  c_check_kind(env.0, self.0, 5) != 0
}

///|
pub fn JsValue::is_error(self : JsValue, env : Env) -> Bool {
  c_check_kind(env.0, self.0, 6) != 0
}

///|
pub fn JsValue::strict_equals(
  self : JsValue,
  env : Env,
  other : JsValue,
) -> Bool {
  c_strict_equals(env.0, self.0, other.0) != 0
}

///|
pub fn JsValue::to_bool(self : JsValue, env : Env) -> Bool raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let v = c_val_bool(env.0, self.0, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected boolean")
  }
  v != 0
}

///|
pub fn JsValue::to_int(self : JsValue, env : Env) -> Int32 raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let v = c_val_int(env.0, self.0, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected int32")
  }
  v
}

///|
pub fn JsValue::to_uint(self : JsValue, env : Env) -> UInt32 raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let v = c_val_uint(env.0, self.0, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected uint32")
  }
  v
}

///|
pub fn JsValue::to_int64(self : JsValue, env : Env) -> Int64 raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let v = c_val_int64(env.0, self.0, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected int64 number")
  }
  v
}

///|
pub fn JsValue::to_double(self : JsValue, env : Env) -> Double raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let v = c_val_double(env.0, self.0, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected number")
  }
  v
}

///|
pub fn JsValue::to_date(self : JsValue, env : Env) -> Double raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let v = c_val_date(env.0, self.0, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected Date")
  }
  v
}

///|
pub fn JsValue::to_bigint_int64(
  self : JsValue,
  env : Env,
) -> (Int64, Bool) raise AddonError {
  let ll : FixedArray[Int32] = [0]
  let ok : FixedArray[Int32] = [0]
  let v = c_val_bigint_i64(env.0, self.0, ll, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected BigInt")
  }
  (v, ll[0] != 0)
}

///|
pub fn JsValue::to_bigint_uint64(
  self : JsValue,
  env : Env,
) -> (UInt64, Bool) raise AddonError {
  let ll : FixedArray[Int32] = [0]
  let ok : FixedArray[Int32] = [0]
  let v = c_val_bigint_u64(env.0, self.0, ll, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected BigInt")
  }
  (v, ll[0] != 0)
}

///|
pub fn JsValue::to_string(self : JsValue, env : Env) -> String raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let s = c_val_string(env.0, self.0, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected string")
  }
  s
}

///|
pub fn JsValue::to_bytes(self : JsValue, env : Env) -> Bytes raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let b = c_val_bytes(env.0, self.0, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected TypedArray, ArrayBuffer, or DataView")
  }
  b
}

///|
/// Inspect the live `(raw_data_ptr, byte_length)` of a `TypedArray`, `ArrayBuffer`, or `DataView`
/// (honoring `byteOffset`) with **0-byte copy**!
pub fn JsValue::bytes_raw_view(
  self : JsValue,
  env : Env,
) -> (UInt64, Int32) raise AddonError {
  let p : FixedArray[UInt64] = [0UL]
  let l : FixedArray[Int32] = [0]
  if c_bytes_view(env.0, self.0, p, l) == 0 {
    raise TypeError(message="expected TypedArray, ArrayBuffer, or DataView")
  }
  (p[0], l[0])
}

///|
/// Write `src` (`BytesView`) directly in-place into a JS `TypedArray` / `ArrayBuffer` / `DataView`
/// at `dst_offset` with **zero intermediate buffer allocation**!
pub fn JsValue::write_into_bytes(
  self : JsValue,
  env : Env,
  src : BytesView,
  dst_offset~ : Int32 = 0,
) -> Int32 raise AddonError {
  let n = c_write_bytes_slice(
    env.0,
    self.0,
    dst_offset,
    src.data(),
    src.start_offset(),
    src.length(),
  )
  if n < 0 {
    raise RangeError(
      message="destination JS buffer is not a writable view or out of bounds",
    )
  }
  n
}

///|
pub fn JsValue::get(
  self : JsValue,
  env : Env,
  key : String,
) -> JsValue raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let v = c_get_prop_u16(env.0, self.0, key, ok)
  if ok[0] == 0 {
    raise Error(message="failed to get property '\{key}'")
  }
  JsValue(v)
}

///|
pub fn JsValue::set(
  self : JsValue,
  env : Env,
  key : String,
  val : JsValue,
) -> Unit raise AddonError {
  if c_set_prop_u16(env.0, self.0, key, val.0) != 0 {
    raise Error(message="failed to set property '\{key}'")
  }
}

///|
pub fn JsValue::has(self : JsValue, env : Env, key : String) -> Bool {
  c_has_prop_u16(env.0, self.0, key, 0) != 0
}

///|
pub fn JsValue::has_own(self : JsValue, env : Env, key : String) -> Bool {
  c_has_prop_u16(env.0, self.0, key, 1) != 0
}

///|
pub fn JsValue::delete_prop(
  self : JsValue,
  env : Env,
  key : String,
) -> Bool raise AddonError {
  let rc = c_del_prop_u16(env.0, self.0, key)
  if rc < 0 {
    raise Error(message="failed to delete property '\{key}'")
  }
  rc != 0
}

///|
pub fn JsValue::property_names(
  self : JsValue,
  env : Env,
) -> Array[String] raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let arr_u = c_prop_names(env.0, self.0, ok)
  if ok[0] == 0 {
    raise Error(message="napi_get_property_names failed")
  }
  let arr = JsValue(arr_u)
  let n = arr.array_length(env)
  let out : Array[String] = Array(capacity=n)
  for i in 0..<n {
    out.push(arr.get_index(env, i).to_string(env))
  }
  out
}

///|
pub fn JsValue::array_length(
  self : JsValue,
  env : Env,
) -> Int32 raise AddonError {
  let n = c_array_len(env.0, self.0)
  if n < 0 {
    raise TypeError(message="expected Array")
  }
  n
}

///|
pub fn JsValue::get_index(
  self : JsValue,
  env : Env,
  index : Int32,
) -> JsValue raise AddonError {
  let ok : FixedArray[Int32] = [0]
  let v = c_get_elem(env.0, self.0, index, ok)
  if ok[0] == 0 {
    raise Error(message="failed to get array element at \{index}")
  }
  JsValue(v)
}

///|
pub fn JsValue::iter_array(
  self : JsValue,
  env : Env,
) -> Iter[JsValue] raise AddonError {
  let n = self.array_length(env)
  let out : Array[JsValue] = Array(capacity=n)
  for i in 0..<n {
    out.push(self.get_index(env, i))
  }
  out.iter()
}

///|
pub fn JsValue::set_index(
  self : JsValue,
  env : Env,
  index : Int32,
  val : JsValue,
) -> Unit raise AddonError {
  if c_set_elem(env.0, self.0, index, val.0) != 0 {
    raise Error(message="failed to set array element at \{index}")
  }
}

///|
pub fn JsValue::call(
  self : JsValue,
  env : Env,
  recv? : JsValue,
  args~ : ArrayView[JsValue] = [],
) -> JsValue raise AddonError {
  let n = args.length()
  let raw_argv : FixedArray[UInt64] = FixedArray::make(
    if n > 0 {
      n
    } else {
      1
    },
    0UL,
  )
  for i in 0..<n {
    raw_argv[i] = args[i].0
  }
  let recv_u = match recv {
    Some(r) => r.0
    None => 0UL
  }
  let ok : FixedArray[Int32] = [0]
  let out = c_call_fn(env.0, recv_u, self.0, raw_argv, n, ok)
  if ok[0] == 0 {
    raise Error(message="JS function call threw or failed")
  }
  JsValue(out)
}

///|
pub fn JsValue::new_instance(
  self : JsValue,
  env : Env,
  args~ : ArrayView[JsValue] = [],
) -> JsValue raise AddonError {
  let n = args.length()
  let raw_argv : FixedArray[UInt64] = FixedArray::make(
    if n > 0 {
      n
    } else {
      1
    },
    0UL,
  )
  for i in 0..<n {
    raw_argv[i] = args[i].0
  }
  let ok : FixedArray[Int32] = [0]
  let out = c_new_instance(env.0, self.0, raw_argv, n, ok)
  if ok[0] == 0 {
    raise Error(message="napi_new_instance failed")
  }
  JsValue(out)
}

///|
/// Call frame context passed to synchronous N-API functions.
pub struct CallInfo {
  priv env_raw : UInt64
  priv this_raw : UInt64
  priv argc : Int32
  priv argv : UInt64
  priv mut ret_val : UInt64
}

///|
pub fn CallInfo::env(self : CallInfo) -> Env {
  Env(self.env_raw)
}

///|
pub fn CallInfo::this_arg(self : CallInfo) -> JsValue {
  JsValue(self.this_raw)
}

///|
pub fn CallInfo::argc(self : CallInfo) -> Int32 {
  self.argc
}

///|
pub fn CallInfo::arg(self : CallInfo, index : Int32) -> JsValue {
  if index < 0 || index >= self.argc {
    JsValue(c_undefined(self.env_raw))
  } else {
    JsValue(c_argv_at(self.argv, index))
  }
}

///|
/// Collect all JS arguments passed to this call into an `Array[JsValue]`.
pub fn CallInfo::args(self : CallInfo) -> Array[JsValue] {
  Array::makei(self.argc, fn(i) { self.arg(i) })
}

///|
pub fn CallInfo::arg_bool(
  self : CallInfo,
  index : Int32,
) -> Bool raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing boolean argument at index \{index}")
  }
  self.arg(index).to_bool(self.env())
}

///|
pub fn CallInfo::arg_int(
  self : CallInfo,
  index : Int32,
) -> Int32 raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing integer argument at index \{index}")
  }
  let ok : FixedArray[Int32] = [0]
  let v = c_arg_int(self.env_raw, self.argv, index, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected integer at argument \{index}")
  }
  v
}

///|
pub fn CallInfo::arg_uint(
  self : CallInfo,
  index : Int32,
) -> UInt32 raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing uint32 argument at index \{index}")
  }
  self.arg(index).to_uint(self.env())
}

///|
pub fn CallInfo::arg_int64(
  self : CallInfo,
  index : Int32,
) -> Int64 raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing int64 argument at index \{index}")
  }
  self.arg(index).to_int64(self.env())
}

///|
pub fn CallInfo::arg_double(
  self : CallInfo,
  index : Int32,
) -> Double raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing number argument at index \{index}")
  }
  let ok : FixedArray[Int32] = [0]
  let v = c_arg_double(self.env_raw, self.argv, index, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected number at argument \{index}")
  }
  v
}

///|
pub fn CallInfo::arg_string(
  self : CallInfo,
  index : Int32,
) -> String raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing string argument at index \{index}")
  }
  let ok : FixedArray[Int32] = [0]
  let s = c_arg_string(self.env_raw, self.argv, index, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected string at argument \{index}")
  }
  s
}

///|
pub fn CallInfo::arg_bytes(
  self : CallInfo,
  index : Int32,
) -> Bytes raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing bytes argument at index \{index}")
  }
  let ok : FixedArray[Int32] = [0]
  let b = c_arg_bytes(self.env_raw, self.argv, index, ok)
  if ok[0] == 0 {
    raise TypeError(
      message="expected Uint8Array or ArrayBuffer at argument \{index}",
    )
  }
  b
}

///|
/// Copy binary argument `index` (`Uint8Array` / `ArrayBuffer` / `TypedArray` / `DataView`)
/// into a MoonBit `BytesView`.
pub fn CallInfo::arg_bytes_view(
  self : CallInfo,
  index : Int32,
) -> BytesView raise AddonError {
  self.arg_bytes(index)[:]
}

///|
/// Zero-copy `(raw_data_ptr, byte_length)` inspection of argument `index` (`TypedArray` / `ArrayBuffer` / `DataView`).
pub fn CallInfo::arg_bytes_raw_view(
  self : CallInfo,
  index : Int32,
) -> (UInt64, Int32) raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing buffer argument at index \{index}")
  }
  self.arg(index).bytes_raw_view(self.env())
}

///|
pub fn CallInfo::arg_byte_length(
  self : CallInfo,
  index : Int32,
) -> Int32 raise AddonError {
  let (_p, n) = self.arg_bytes_raw_view(index)
  n
}

///|
/// Zero-copy write of `src` (`BytesView`) directly into caller's preallocated JS buffer argument `index`!
pub fn CallInfo::write_into_arg_bytes(
  self : CallInfo,
  index : Int32,
  src : BytesView,
  dst_offset~ : Int32 = 0,
) -> Int32 raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing output buffer argument at index \{index}")
  }
  self.arg(index).write_into_bytes(self.env(), src, dst_offset~)
}

///|
pub fn CallInfo::ret(self : CallInfo, val : JsValue) -> Unit {
  self.ret_val = val.0
}

///|
pub fn CallInfo::ret_undefined(self : CallInfo) -> Unit {
  self.ret_val = c_undefined(self.env_raw)
}

///|
pub fn CallInfo::ret_null(self : CallInfo) -> Unit {
  self.ret_val = c_null(self.env_raw)
}

///|
pub fn CallInfo::ret_int(self : CallInfo, v : Int32) -> Unit {
  self.ret_val = c_mk_int(self.env_raw, v)
}

///|
pub fn CallInfo::ret_uint(self : CallInfo, v : UInt32) -> Unit {
  self.ret_val = c_mk_uint(self.env_raw, v)
}

///|
pub fn CallInfo::ret_int64(self : CallInfo, v : Int64) -> Unit {
  self.ret_val = c_mk_int64(self.env_raw, v)
}

///|
pub fn CallInfo::ret_double(self : CallInfo, v : Double) -> Unit {
  self.ret_val = c_mk_double(self.env_raw, v)
}

///|
pub fn CallInfo::ret_bool(self : CallInfo, v : Bool) -> Unit {
  self.ret_val = c_mk_bool(self.env_raw, if v { 1 } else { 0 })
}

///|
pub fn CallInfo::ret_string(self : CallInfo, s : String) -> Unit {
  self.ret_val = c_mk_string(self.env_raw, s)
}

///|
pub fn CallInfo::ret_bytes(self : CallInfo, b : Bytes) -> Unit {
  self.ret_val = c_mk_bytes(self.env_raw, b)
}

///|
/// Copy a `BytesView` slice directly into a returned JS `Uint8Array` without intermediate `Bytes`.
pub fn CallInfo::ret_bytes_view(self : CallInfo, view : BytesView) -> Unit {
  let data = view.data()
  defer c_keep_alive_bytes(data)
  self.ret_val = c_mk_bytes_slice(
    self.env_raw,
    data,
    view.start_offset(),
    view.length(),
  )
}

///|
/// Return `bytes` to JS as a `Uint8Array` with **0-byte copy** (Perceus-pinned until GC)!
pub fn CallInfo::ret_external_bytes(
  self : CallInfo,
  b : Bytes,
) -> Unit raise AddonError {
  let u8 = self.env().external_uint8array(b)
  self.ret_val = u8.0
}

///|
pub fn CallInfo::ret_resolved_promise_string(
  self : CallInfo,
  s : String,
) -> Unit {
  let sv = c_mk_string(self.env_raw, s)
  self.ret_val = c_mk_resolved_promise(self.env_raw, sv)
}

///|
pub fn CallInfo::ret_resolved_promise_int(self : CallInfo, v : Int32) -> Unit {
  let iv = c_mk_int(self.env_raw, v)
  self.ret_val = c_mk_resolved_promise(self.env_raw, iv)
}

///|
let addon_handlers : Array[((CallInfo) -> Unit raise AddonError)?] = []

///|
let addon_free_ids : Array[Int32] = []

///|
fn register_handler(f : (CallInfo) -> Unit raise AddonError) -> Int32 {
  match addon_free_ids.pop() {
    Some(id) => {
      addon_handlers[id] = Some(f)
      id
    }
    None => {
      let id = addon_handlers.length()
      addon_handlers.push(Some(f))
      id
    }
  }
}

///|
fn drop_handler(id : Int32) -> Unit {
  if id >= 0 && id < addon_handlers.length() {
    addon_handlers[id] = None
    addon_free_ids.push(id)
  }
}

///|
fn invoke_handler(
  id : Int32,
  env_u : UInt64,
  this_u : UInt64,
  argc : Int32,
  argv_u : UInt64,
) -> UInt64 {
  if id < 0 || id >= addon_handlers.length() {
    return 0UL
  }
  if addon_handlers[id] is Some(f) {
    let call : CallInfo = {
      env_raw: env_u,
      this_raw: this_u,
      argc,
      argv: argv_u,
      ret_val: 0UL,
    }
    f(call) catch {
      err => {
        throw_addon_error(env_u, err)
        return 0UL
      }
    }
    return call.ret_val
  }
  0UL
}

///|
pub fn Env::new_function(
  self : Env,
  name : String,
  handler : (CallInfo) -> Unit raise AddonError,
) -> JsValue raise AddonError {
  let id = register_handler(handler)
  let fn_u = c_new_fn(
    self.0,
    @utf8.encode(name),
    id,
    fn(i, e, th, ac, av) { invoke_handler(i, e, th, ac, av) },
    fn(i) { drop_handler(i) },
  )
  if fn_u == 0UL {
    drop_handler(id)
    raise Error(message="failed to create N-API function '\{name}'")
  }
  JsValue(fn_u)
}

///|
/// Persistent GC reference (`napi_ref`) keeping a JS object/function alive across turns.
pub struct JsRef {
  priv mut raw : UInt64
}

///|
pub fn Env::create_ref(
  self : Env,
  val : JsValue,
  initial_refcount~ : Int32 = 1,
) -> JsRef raise AddonError {
  let r = c_ref_new(self.0, val.0, initial_refcount)
  if r == 0UL {
    raise Error(message="napi_create_reference failed")
  }
  { raw: r, }
}

///|
pub fn JsRef::get(self : JsRef, env : Env) -> JsValue? {
  if self.raw == 0UL {
    return None
  }
  let v = c_ref_get(env.0, self.raw)
  if v == 0UL {
    None
  } else {
    Some(JsValue(v))
  }
}

///|
pub fn JsRef::ref_(self : JsRef, env : Env) -> Int32 raise AddonError {
  let rc = c_ref_inc(env.0, self.raw)
  if rc < 0 {
    raise Error(message="napi_reference_ref failed")
  }
  rc
}

///|
pub fn JsRef::unref(self : JsRef, env : Env) -> Int32 raise AddonError {
  let rc = c_ref_dec(env.0, self.raw)
  if rc < 0 {
    raise Error(message="napi_reference_unref failed")
  }
  rc
}

///|
pub fn JsRef::release(self : JsRef, env : Env) -> Unit {
  if self.raw != 0UL {
    c_ref_free(env.0, self.raw)
    self.raw = 0UL
  }
}

///|
let wrap_key_Registry : Array[((Int32) -> Unit)?] = []

///|
fn dispatch_wrap_drop(key_id : Int32, slot_id : Int32) -> Unit {
  if key_id >= 0 && key_id < wrap_key_Registry.length() {
    if wrap_key_Registry[key_id] is Some(drop_slot) {
      drop_slot(slot_id)
    }
  }
}

///|
/// Type-safe, UUID-tagged (`napi_type_tag`) native handle key binding MoonBit values
/// of type `T` onto JS objects (`napi_wrap` / `napi_unwrap` / `napi_remove_wrap`) with
/// zero unsafe casts and deterministic GC / `Session::reload` finalization!
pub struct WrapKey[T] {
  priv key_id : Int32
  priv tag_lower : UInt64
  priv tag_upper : UInt64
  priv slots : Array[(T, (T) -> Unit)?]
  priv free_slots : Array[Int32]
}

///|
pub fn[T] WrapKey::new(lower~ : UInt64, upper~ : UInt64) -> WrapKey[T] {
  let slots : Array[(T, (T) -> Unit)?] = []
  let free_slots : Array[Int32] = []
  let key_id = wrap_key_Registry.length()
  wrap_key_Registry.push(
    Some(fn(slot_id) {
      if slot_id >= 0 && slot_id < slots.length() {
        if slots[slot_id] is Some((val, fin)) {
          slots[slot_id] = None
          free_slots.push(slot_id)
          fin(val)
        }
      }
    }),
  )
  { key_id, tag_lower: lower, tag_upper: upper, slots, free_slots, }
}

///|
pub fn[T] WrapKey::wrap(
  self : WrapKey[T],
  env : Env,
  js_obj : JsValue,
  value : T,
  on_finalize~ : (T) -> Unit = fn(_v) { () },
) -> Unit raise AddonError {
  let slot_id = match self.free_slots.pop() {
    Some(id) => {
      self.slots[id] = Some((value, on_finalize))
      id
    }
    None => {
      let id = self.slots.length()
      self.slots.push(Some((value, on_finalize)))
      id
    }
  }
  let rc = c_wrap(
    env.0,
    js_obj.0,
    self.tag_lower,
    self.tag_upper,
    self.key_id,
    slot_id,
    fn(kid, sid) { dispatch_wrap_drop(kid, sid) },
  )
  if rc != 0 {
    self.slots[slot_id] = None
    self.free_slots.push(slot_id)
    raise TypeError(
      message="napi_wrap / napi_type_tag_object failed on JS object",
    )
  }
}

///|
pub fn[T] WrapKey::try_unwrap(
  self : WrapKey[T],
  env : Env,
  js_obj : JsValue,
) -> T? {
  let slot_out : FixedArray[Int32] = [-1]
  let rc = c_unwrap(
    env.0,
    js_obj.0,
    self.tag_lower,
    self.tag_upper,
    self.key_id,
    slot_out,
  )
  if rc != 0 {
    return None
  }
  let sid = slot_out[0]
  if sid >= 0 && sid < self.slots.length() {
    if self.slots[sid] is Some((v, _fin)) {
      return Some(v)
    }
  }
  None
}

///|
pub fn[T] WrapKey::unwrap(
  self : WrapKey[T],
  env : Env,
  js_obj : JsValue,
) -> T raise AddonError {
  match self.try_unwrap(env, js_obj) {
    Some(v) => v
    None =>
      raise TypeError(
        message="expected wrapped native handle matching WrapKey type tag",
      )
  }
}

///|
/// Detach and return the wrapped MoonBit value early without running `on_finalize`.
pub fn[T] WrapKey::remove_wrap(
  self : WrapKey[T],
  env : Env,
  js_obj : JsValue,
) -> T? {
  let slot_out : FixedArray[Int32] = [-1]
  let rc = c_remove_wrap(
    env.0,
    js_obj.0,
    self.tag_lower,
    self.tag_upper,
    self.key_id,
    slot_out,
  )
  if rc != 0 {
    return None
  }
  let sid = slot_out[0]
  if sid >= 0 && sid < self.slots.length() {
    if self.slots[sid] is Some((v, _fin)) {
      self.slots[sid] = None
      self.free_slots.push(sid)
      return Some(v)
    }
  }
  None
}

///|
/// Explicit JS `Promise` deferred resolver (`napi_deferred`).
pub struct Deferred {
  priv mut raw : UInt64
}

///|
pub fn Env::create_promise(self : Env) -> (JsValue, Deferred) raise AddonError {
  let def_out : FixedArray[UInt64] = [0UL]
  let prom = c_promise_new(self.0, def_out)
  if prom == 0UL || def_out[0] == 0UL {
    raise Error(message="napi_create_promise failed")
  }
  (JsValue(prom), { raw: def_out[0], })
}

///|
pub fn Deferred::resolve(
  self : Deferred,
  env : Env,
  val : JsValue,
) -> Unit raise AddonError {
  if self.raw == 0UL || c_promise_settle(env.0, self.raw, val.0, 1) != 0 {
    raise Error(message="napi_resolve_deferred failed")
  }
  self.raw = 0UL
}

///|
pub fn Deferred::reject(
  self : Deferred,
  env : Env,
  reason : JsValue,
) -> Unit raise AddonError {
  if self.raw == 0UL || c_promise_settle(env.0, self.raw, reason.0, 0) != 0 {
    raise Error(message="napi_reject_deferred failed")
  }
  self.raw = 0UL
}

///|
pub fn Deferred::reject_error(
  self : Deferred,
  env : Env,
  err : AddonError,
) -> Unit raise AddonError {
  let err_val = JsValue(make_addon_error_val(env.0, err))
  self.reject(env, err_val)
}

///|
priv struct AsyncJobSlot {
  exec : () -> Unit
  comp : (Env, Deferred, Bool) -> Unit
}

///|
let async_jobs : Array[AsyncJobSlot?] = []

///|
let free_async_job_ids : Array[Int32] = []

///|
fn alloc_async_job(slot : AsyncJobSlot) -> Int32 {
  match free_async_job_ids.pop() {
    Some(id) => {
      async_jobs[id] = Some(slot)
      id
    }
    None => {
      let id = async_jobs.length()
      async_jobs.push(Some(slot))
      id
    }
  }
}

///|
fn run_async_exec(id : Int32) -> Unit {
  if id >= 0 && id < async_jobs.length() {
    if async_jobs[id] is Some(s) {
      (s.exec)()
    }
  }
}

///|
fn run_async_comp(
  id : Int32,
  env_u : UInt64,
  def_u : UInt64,
  cancelled : Int32,
) -> Unit {
  if id >= 0 && id < async_jobs.length() {
    if async_jobs[id] is Some(s) {
      async_jobs[id] = None
      free_async_job_ids.push(id)
      (s.comp)(Env(env_u), { raw: def_u, }, cancelled != 0)
    }
  }
}

///|
/// Queue `execute` onto Hermes's background worker pool (`napi_create_async_work`) and
/// return a JS `Promise` resolved/rejected on the main JS thread by `complete`!
pub fn[T] Env::spawn_async(
  self : Env,
  name~ : String = "MoonBitAsyncWork",
  execute : () -> Result[T, String],
  complete : (Env, T) -> JsValue raise AddonError,
) -> JsValue raise AddonError {
  let outcome : Ref[Result[T, String]?] = Ref(None)
  let job_id = alloc_async_job({
    exec: fn() { outcome.val = Some(execute()) },
    comp: fn(env, def, cancelled) {
      if cancelled {
        def.reject_error(env, Error(message="async work cancelled")) catch {
          _ => ()
        }
        return
      }
      match outcome.val {
        Some(Ok(v)) => {
          let js_res = complete(env, v) catch {
            err => {
              def.reject_error(env, err) catch {
                _ => ()
              }
              return
            }
          }
          def.resolve(env, js_res) catch {
            _ => ()
          }
        }
        Some(Err(msg)) =>
          def.reject_error(env, Error(message=msg)) catch {
            _ => ()
          }
        None =>
          def.reject_error(env, Error(message="async work produced no result")) catch {
            _ => ()
          }
      }
    },
  })
  let prom = c_spawn_async(
    self.0,
    @utf8.encode(name),
    job_id,
    fn(i) { run_async_exec(i) },
    fn(i, e, d, c) { run_async_comp(i, e, d, c) },
  )
  if prom == 0UL {
    async_jobs[job_id] = None
    free_async_job_ids.push(job_id)
    raise Error(message="napi_create_async_work / napi_queue_async_work failed")
  }
  JsValue(prom)
}

///|
let tsfn_dispatchers : Array[((Env, JsValue, Int32) -> Unit)?] = []

///|
let tsfn_droppers : Array[(() -> Unit)?] = []

///|
let free_tsfn_ids : Array[Int32] = []

///|
fn invoke_tsfn_js(
  id : Int32,
  env_u : UInt64,
  cb_u : UInt64,
  item_id : Int32,
) -> Unit {
  if id >= 0 && id < tsfn_dispatchers.length() {
    if tsfn_dispatchers[id] is Some(f) {
      f(Env(env_u), JsValue(cb_u), item_id)
    }
  }
}

///|
fn finalize_tsfn_slot(id : Int32) -> Unit {
  if id >= 0 && id < tsfn_dispatchers.length() {
    tsfn_dispatchers[id] = None
    if tsfn_droppers[id] is Some(d) {
      tsfn_droppers[id] = None
      d()
    }
    free_tsfn_ids.push(id)
  }
}

///|
/// Thread-safe JS callback bridge (`napi_threadsafe_function`) allowing ANY native OS
/// thread (CoreAudio, Camera, `NSURLSession`, JNI, Win32, or pthread) to push typed
/// MoonBit payloads `T` onto the main JS thread!
pub struct ThreadsafeFunction[T] {
  priv mut raw : UInt64
  priv items : Array[T?]
  priv free_items : Array[Int32]
}

///|
pub fn[T] Env::create_threadsafe_function(
  self : Env,
  callback : JsValue,
  name~ : String = "MoonBitTsfn",
  max_queue_size~ : Int32 = 0,
  on_call : (Env, JsValue, T) -> Unit,
) -> ThreadsafeFunction[T] raise AddonError {
  let items : Array[T?] = []
  let free_items : Array[Int32] = []
  let disp = fn(env : Env, js_cb : JsValue, item_id : Int32) {
    if item_id >= 0 && item_id < items.length() {
      if items[item_id] is Some(payload) {
        items[item_id] = None
        free_items.push(item_id)
        if env.0 != 0UL && js_cb.0 != 0UL {
          on_call(env, js_cb, payload)
        }
      }
    }
  }
  let drop_all = fn() {
    items.clear()
    free_items.clear()
  }
  let tsfn_id = match free_tsfn_ids.pop() {
    Some(id) => {
      tsfn_dispatchers[id] = Some(disp)
      tsfn_droppers[id] = Some(drop_all)
      id
    }
    None => {
      let id = tsfn_dispatchers.length()
      tsfn_dispatchers.push(Some(disp))
      tsfn_droppers.push(Some(drop_all))
      id
    }
  }
  let raw = c_tsfn_new(
    self.0,
    @utf8.encode(name),
    callback.0,
    max_queue_size,
    tsfn_id,
    fn(i, e, cb, it) { invoke_tsfn_js(i, e, cb, it) },
    fn(i) { finalize_tsfn_slot(i) },
  )
  if raw == 0UL {
    finalize_tsfn_slot(tsfn_id)
    raise Error(message="napi_create_threadsafe_function failed")
  }
  { raw, items, free_items, }
}

///|
/// Enqueue `item` for main-thread delivery to JS. Safe to call from **any thread**!
pub fn[T] ThreadsafeFunction::call(
  self : ThreadsafeFunction[T],
  item : T,
  blocking~ : Bool = false,
) -> Bool {
  if self.raw == 0UL {
    return false
  }
  let acq = c_gil_enter_mt()
  let item_id = match self.free_items.pop() {
    Some(id) => {
      self.items[id] = Some(item)
      id
    }
    None => {
      let id = self.items.length()
      self.items.push(Some(item))
      id
    }
  }
  c_gil_exit_mt(acq)
  if c_tsfn_call(self.raw, item_id, if blocking { 1 } else { 0 }) != 0 {
    let rb_acq = c_gil_enter_mt()
    if item_id >= 0 && item_id < self.items.length() {
      self.items[item_id] = None
      self.free_items.push(item_id)
    }
    c_gil_exit_mt(rb_acq)
    return false
  }
  true
}

///|
pub fn[T] ThreadsafeFunction::acquire(self : ThreadsafeFunction[T]) -> Bool {
  self.raw != 0UL && c_tsfn_acquire(self.raw) == 0
}

///|
pub fn[T] ThreadsafeFunction::ref_env(
  self : ThreadsafeFunction[T],
  env : Env,
) -> Unit {
  ignore(c_tsfn_ref(env.0, self.raw, 1))
}

///|
pub fn[T] ThreadsafeFunction::unref_env(
  self : ThreadsafeFunction[T],
  env : Env,
) -> Unit {
  ignore(c_tsfn_ref(env.0, self.raw, 0))
}

///|
pub fn[T] ThreadsafeFunction::release(
  self : ThreadsafeFunction[T],
  abort~ : Bool = false,
) -> Unit {
  if self.raw != 0UL {
    ignore(c_tsfn_release(self.raw, if abort { 1 } else { 0 }))
    self.raw = 0UL
  }
}

///|
/// Node-API module `exports` builder passed to `init_module` / `register_plugin`.
pub struct Exports {
  priv env_raw : UInt64
  priv obj_raw : UInt64
}

///|
pub fn Exports::env(self : Exports) -> Env {
  Env(self.env_raw)
}

///|
pub fn Exports::as_value(self : Exports) -> JsValue {
  JsValue(self.obj_raw)
}

///|
pub fn Exports::set(
  self : Exports,
  key : String,
  val : JsValue,
) -> Unit raise AddonError {
  self.as_value().set(self.env(), key, val)
}

///|
pub fn Exports::def_fn(
  self : Exports,
  name : String,
  handler : (CallInfo) -> Unit raise AddonError,
) -> Unit raise AddonError {
  let id = register_handler(handler)
  let rc = c_def_fn(
    self.env_raw,
    self.obj_raw,
    @utf8.encode(name),
    id,
    fn(i, e, th, ac, av) { invoke_handler(i, e, th, ac, av) },
    fn(i) { drop_handler(i) },
  )
  if rc != 0 {
    if rc == -1 {
      drop_handler(id)
    }
    raise Error(message="failed to define N-API function '\{name}'")
  }
}

///|
pub fn Exports::set_string(
  self : Exports,
  key : String,
  value : String,
) -> Unit raise AddonError {
  if c_set_string(self.env_raw, self.obj_raw, key, value) != 0 {
    raise Error(message="failed to set string property '\{key}'")
  }
}

///|
pub fn Exports::set_int(
  self : Exports,
  key : String,
  value : Int32,
) -> Unit raise AddonError {
  if c_set_int(self.env_raw, self.obj_raw, key, value) != 0 {
    raise Error(message="failed to set int property '\{key}'")
  }
}

///|
let addon_cleanup_hooks : Array[(() -> Unit)?] = []

///|
let addon_free_cleanup_ids : Array[Int32] = []

///|
fn alloc_addon_cleanup(f : () -> Unit) -> Int32 {
  match addon_free_cleanup_ids.pop() {
    Some(id) => {
      addon_cleanup_hooks[id] = Some(f)
      id
    }
    None => {
      let id = addon_cleanup_hooks.length()
      addon_cleanup_hooks.push(Some(f))
      id
    }
  }
}

///|
fn run_and_drop_addon_cleanup(id : Int32) -> Unit {
  if id >= 0 && id < addon_cleanup_hooks.length() {
    if addon_cleanup_hooks[id] is Some(f) {
      addon_cleanup_hooks[id] = None
      addon_free_cleanup_ids.push(id)
      f()
    }
  }
}

///|
/// Register a per-VM environment cleanup hook (`napi_add_env_cleanup_hook`) that
/// executes automatically in LIFO order whenever the host closes or hot-reloads
/// this `Runtime` / `Session`!
pub fn Exports::on_cleanup(
  self : Exports,
  hook : () -> Unit,
) -> Unit raise AddonError {
  let id = alloc_addon_cleanup(hook)
  if c_on_cleanup(self.env_raw, id, fn(i) { run_and_drop_addon_cleanup(i) }) !=
    0 {
    if id >= 0 && id < addon_cleanup_hooks.length() {
      addon_cleanup_hooks[id] = None
      addon_free_cleanup_ids.push(id)
    }
    raise Error(message="failed to register napi_add_env_cleanup_hook")
  }
}

///|
/// Entry helper called from a MoonBit `.node` addon's exported `napi_register_module_v1`
/// (or static `register_napi_module` initializer).
pub fn init_module(
  env_ptr : UInt64,
  exports_ptr : UInt64,
  setup : (Exports) -> Unit raise AddonError,
) -> UInt64 {
  let ex : Exports = { env_raw: env_ptr, obj_raw: exports_ptr, }
  setup(ex) catch {
    err => {
      throw_addon_error(env_ptr, err)
      return 0UL
    }
  }
  exports_ptr
}

///|
let plugin_setups : Array[((Exports) -> Unit raise AddonError)?] = []

///|
/// Register this MoonBit `foreign_library` package's Node-API initializer inside
/// `fn init { @NapiAddon.register_plugin(ex => { ... }) }`.
pub fn register_plugin(setup : (Exports) -> Unit raise AddonError) -> Unit {
  let id = plugin_setups.length()
  plugin_setups.push(Some(setup))
  c_set_plugin_entry(id, fn(cb_id, env_ptr, exports_ptr) {
    if cb_id >= 0 && cb_id < plugin_setups.length() {
      if plugin_setups[cb_id] is Some(s) {
        return init_module(env_ptr, exports_ptr, s)
      }
    }
    0UL
  })
}
