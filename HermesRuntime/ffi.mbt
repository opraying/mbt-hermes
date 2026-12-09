// Managed Perceus RC external object shells & borrowed C FFI declarations.
// Invariant: `RuntimeBox`, `ValueBox`, and `HbcBox` are allocated via
// `moonbit_make_external_object` and MUST NEVER be marked `#external`.

///|
priv type RuntimeBox

///|
priv type ValueBox

///|
priv type HbcBox

///|
priv type CdpBox

///|
priv type CdpStateBox

///|
priv type SerializedBox

///|
extern "C" fn mbt_hermes_c_abi_probe_size() -> Int32 = "mbt_hermes_c_abi_probe_size"

///|
#borrow(obj)
extern "C" fn keep_alive_rt(obj : RuntimeBox) -> Unit = "mbt_hermes_keep_alive"

///|
#borrow(obj)
extern "C" fn keep_alive_val(obj : ValueBox) -> Unit = "mbt_hermes_keep_alive"

///|
#borrow(obj)
extern "C" fn keep_alive_vals(obj : FixedArray[ValueBox]) -> Unit = "mbt_hermes_keep_alive"

///|
#borrow(obj)
extern "C" fn keep_alive_hbc(obj : HbcBox) -> Unit = "mbt_hermes_keep_alive"

///|
#borrow(obj)
extern "C" fn keep_alive_bytes(obj : Bytes) -> Unit = "mbt_hermes_keep_alive"

///|
#borrow(obj)
extern "C" fn keep_alive_cdp(obj : CdpBox) -> Unit = "mbt_hermes_keep_alive"

///|
#borrow(obj)
extern "C" fn keep_alive_cdp_state(obj : CdpStateBox) -> Unit = "mbt_hermes_keep_alive"

///|
#borrow(obj)
extern "C" fn keep_alive_ser(obj : SerializedBox) -> Unit = "mbt_hermes_keep_alive"

///|
extern "C" fn mbt_hermes_abi_version() -> UInt32 = "mbt_hermes_abi_version"

///|
extern "C" fn mbt_hermes_hbc_version() -> UInt32 = "mbt_hermes_hbc_version"

///|
extern "C" fn mbt_hermes_jit_compiled_in() -> Int32 = "mbt_hermes_jit_compiled_in"

///|
extern "C" fn mbt_hermes_debugger_compiled_in() -> Int32 = "mbt_hermes_debugger_compiled_in"

///|
extern "C" fn mbt_hermes_sampling_profiler_compiled_in() -> Int32 = "mbt_hermes_sampling_profiler_compiled_in"

///|
extern "C" fn mbt_hermes_runtime_new(
  enable_jit : Int32,
  jit_threshold : UInt32,
  enable_async_gen : Int32,
  enable_microtask : Int32,
  enable_block_scoping : Int32,
  init_heap : UInt64,
  max_heap : UInt64,
  jit_mem : UInt64,
  release_unused_mode : UInt32,
  hardened : Int32,
  enable_eval : Int32,
  bytecode_warmup_percent : UInt32,
) -> RuntimeBox = "mbt_hermes_runtime_new"

///|
extern "C" fn mbt_hermes_retain_shell(shell_addr : UInt64) -> RuntimeBox = "mbt_hermes_retain_shell"

///|
#borrow(rt)
extern "C" fn mbt_hermes_runtime_valid(rt : RuntimeBox) -> Int32 = "mbt_hermes_runtime_valid"

///|
#borrow(rt)
extern "C" fn mbt_hermes_runtime_close(rt : RuntimeBox) -> Unit = "mbt_hermes_runtime_close"

///|
#borrow(rt)
extern "C" fn mbt_hermes_runtime_is_closed(rt : RuntimeBox) -> Int32 = "mbt_hermes_runtime_is_closed"

///|
#borrow(rt)
extern "C" fn mbt_hermes_active_calls(rt : RuntimeBox) -> Int32 = "mbt_hermes_active_calls"

///|
#borrow(rt)
extern "C" fn mbt_hermes_runtime_check_owner(rt : RuntimeBox) -> Int32 = "mbt_hermes_runtime_check_owner"

///|
#borrow(rt)
extern "C" fn mbt_hermes_last_status(rt : RuntimeBox) -> Int32 = "mbt_hermes_last_status"

///|
extern "C" fn mbt_hermes_tls_aux_status() -> Int32 = "mbt_hermes_tls_aux_status"

///|
extern "C" fn mbt_hermes_tls_raw_ptr() -> UInt64 = "mbt_hermes_tls_raw_ptr"

///|
extern "C" fn mbt_hermes_tls_u64_at(idx : Int32) -> UInt64 = "mbt_hermes_tls_u64_at"

///|
extern "C" fn mbt_hermes_tls_i64_at(idx : Int32) -> Int64 = "mbt_hermes_tls_i64_at"

///|
#borrow(rt)
extern "C" fn mbt_hermes_last_error_code(rt : RuntimeBox) -> Int32 = "mbt_hermes_last_error_code"

///|
#borrow(rt)
extern "C" fn mbt_hermes_last_error_string(rt : RuntimeBox) -> String = "mbt_hermes_last_error_string"

///|
#borrow(rt)
extern "C" fn mbt_hermes_drain_microtasks(
  rt : RuntimeBox,
  max_hint : Int32,
) -> Int32 = "mbt_hermes_drain_microtasks"

///|
#borrow(rt)
extern "C" fn mbt_hermes_collect_garbage(rt : RuntimeBox) -> Int32 = "mbt_hermes_collect_garbage"

///|
#borrow(rt)
extern "C" fn mbt_hermes_watch_time_limit(
  rt : RuntimeBox,
  timeout_ms : UInt32,
) -> Unit = "mbt_hermes_watch_time_limit"

///|
#borrow(rt)
extern "C" fn mbt_hermes_unwatch_time_limit(rt : RuntimeBox) -> Unit = "mbt_hermes_unwatch_time_limit"

///|
#borrow(rt)
extern "C" fn mbt_hermes_trigger_async_timeout(rt : RuntimeBox) -> Unit = "mbt_hermes_trigger_async_timeout"

///|
#borrow(rt)
extern "C" fn mbt_hermes_live_values(rt : RuntimeBox) -> UInt64 = "mbt_hermes_live_values"

///|
#borrow(rt, src_utf8, url_utf8)
extern "C" fn mbt_hermes_compile_hbc(
  rt : RuntimeBox,
  src_utf8 : Bytes,
  url_utf8 : Bytes,
  flags : UInt32,
) -> HbcBox = "mbt_hermes_compile_hbc"

///|
#borrow(bytes)
extern "C" fn mbt_hermes_hbc_from_bytes(bytes : Bytes) -> HbcBox = "mbt_hermes_hbc_from_bytes"

///|
#borrow(bytes)
extern "C" fn mbt_hermes_hbc_from_bytes_slice(
  bytes : Bytes,
  offset : Int32,
  slice_len : Int32,
) -> HbcBox = "mbt_hermes_hbc_from_bytes_slice"

///|
#borrow(hbc)
extern "C" fn mbt_hermes_hbc_to_bytes(hbc : HbcBox) -> Bytes = "mbt_hermes_hbc_to_bytes"

///|
#borrow(hbc)
extern "C" fn mbt_hermes_hbc_size(hbc : HbcBox) -> Int32 = "mbt_hermes_hbc_size"

///|
#borrow(hbc, path_utf8)
extern "C" fn mbt_hermes_hbc_write_file(
  hbc : HbcBox,
  path_utf8 : Bytes,
) -> Int32 = "mbt_hermes_hbc_write_file"

///|
#borrow(rt, src_utf8, url_utf8)
extern "C" fn mbt_hermes_eval_utf8(
  rt : RuntimeBox,
  src_utf8 : Bytes,
  url_utf8 : Bytes,
  flags : UInt32,
) -> ValueBox = "mbt_hermes_eval_utf8"

///|
#borrow(rt, bytes, url_utf8)
extern "C" fn mbt_hermes_eval_utf8_slice(
  rt : RuntimeBox,
  bytes : Bytes,
  offset : Int32,
  slice_len : Int32,
  url_utf8 : Bytes,
  flags : UInt32,
) -> ValueBox = "mbt_hermes_eval_utf8_slice"

///|
#borrow(rt, bytes, url_utf8)
extern "C" fn mbt_hermes_compile_module_func_slice(
  rt : RuntimeBox,
  bytes : Bytes,
  offset : Int32,
  slice_len : Int32,
  url_utf8 : Bytes,
  flags : UInt32,
) -> ValueBox = "mbt_hermes_compile_module_func_slice"

///|
#borrow(rt, hbc, url_utf8)
extern "C" fn mbt_hermes_eval_hbc(
  rt : RuntimeBox,
  hbc : HbcBox,
  url_utf8 : Bytes,
  persistent : Int32,
) -> ValueBox = "mbt_hermes_eval_hbc"

///|
#borrow(rt, bytes, url_utf8)
extern "C" fn mbt_hermes_eval_hbc_bytes_slice(
  rt : RuntimeBox,
  bytes : Bytes,
  offset : Int32,
  slice_len : Int32,
  url_utf8 : Bytes,
  persistent : Int32,
) -> ValueBox = "mbt_hermes_eval_hbc_bytes_slice"

///|
#borrow(rt, path_utf8, url_utf8)
extern "C" fn mbt_hermes_eval_hbc_file_mmap(
  rt : RuntimeBox,
  path_utf8 : Bytes,
  url_utf8 : Bytes,
) -> ValueBox = "mbt_hermes_eval_hbc_file_mmap"

///|
#borrow(rt, path_utf8, url_utf8)
extern "C" fn mbt_hermes_eval_hbc_file_slice_mmap(
  rt : RuntimeBox,
  path_utf8 : Bytes,
  offset : Int64,
  slice_len : Int64,
  url_utf8 : Bytes,
) -> ValueBox = "mbt_hermes_eval_hbc_file_slice_mmap"

///|
#borrow(rt, url_utf8)
extern "C" fn mbt_hermes_eval_hbc_fd_slice_mmap(
  rt : RuntimeBox,
  fd : Int32,
  offset : Int64,
  slice_len : Int64,
  close_fd : Int32,
  url_utf8 : Bytes,
) -> ValueBox = "mbt_hermes_eval_hbc_fd_slice_mmap"

///|
#borrow(rt, url_utf8)
extern "C" fn mbt_hermes_eval_hbc_foreign_ptr(
  rt : RuntimeBox,
  data_ptr : UInt64,
  byte_len : Int32,
  cb_id : Int32,
  invoke_release : FuncRef[(Int32) -> Unit],
  url_utf8 : Bytes,
) -> ValueBox = "mbt_hermes_eval_hbc_foreign_ptr"

///|
extern "C" fn mbt_hermes_self_exe_path() -> Bytes = "mbt_hermes_self_exe_path"

///|
extern "C" fn mbt_hermes_temp_dir() -> Bytes = "mbt_hermes_temp_dir"

///|
#borrow(path_utf8)
extern "C" fn mbt_hermes_pread_slice(
  path_utf8 : Bytes,
  offset : Int64,
  len : Int32,
) -> Bytes = "mbt_hermes_pread_slice"

///|
#borrow(path_utf8, magic_bytes)
extern "C" fn mbt_hermes_inspect_trailer_fast(
  path_utf8 : Bytes,
  trailer_end_or_neg1 : Int64,
  magic_bytes : Bytes,
) -> Int32 = "mbt_hermes_inspect_trailer_fast"

///|
#borrow(rt, name, args_json)
extern "C" fn mbt_hermes_call_global_json(
  rt : RuntimeBox,
  name : String,
  args_json : String,
) -> Int32 = "mbt_hermes_call_global_json"

///|
#borrow(src_path_utf8, dst_path_utf8, manifest_bytes, hbc_bytes, magic_bytes)
extern "C" fn mbt_hermes_pack_trailer_file(
  src_path_utf8 : Bytes,
  dst_path_utf8 : Bytes,
  manifest_bytes : Bytes,
  hbc_bytes : Bytes,
  magic_bytes : Bytes,
) -> Int32 = "mbt_hermes_pack_trailer_file"

///|
#borrow(rt)
extern "C" fn mbt_hermes_eval_sh_unit_ptr(
  rt : RuntimeBox,
  creator_addr : UInt64,
) -> ValueBox = "mbt_hermes_eval_sh_unit_ptr"

///|
#borrow(name_utf8)
extern "C" fn mbt_hermes_register_sh_unit_utf8(
  name_utf8 : Bytes,
  creator_addr : UInt64,
) -> Unit = "mbt_hermes_register_sh_unit_utf8"

///|
#borrow(name_utf8)
extern "C" fn mbt_hermes_has_sh_unit_utf8(name_utf8 : Bytes) -> Int32 = "mbt_hermes_has_sh_unit_utf8"

///|
extern "C" fn mbt_hermes_sh_unit_count() -> Int32 = "mbt_hermes_sh_unit_count"

///|
#borrow(rt)
extern "C" fn mbt_hermes_set_wakeup_raw(
  rt : RuntimeBox,
  fn_ptr : UInt64,
  user_data : UInt64,
) -> Int32 = "mbt_hermes_set_wakeup_raw"

///|
extern "C" fn mbt_hermes_gil_sources_count() -> Int64 = "mbt_hermes_gil_sources_count"

///|
extern "C" fn mbt_hermes_gil_stats_reset() -> Unit = "mbt_hermes_gil_stats_reset"

///|
extern "C" fn mbt_hermes_gil_stat_locks() -> Int64 = "mbt_hermes_gil_stat_locks"

///|
extern "C" fn mbt_hermes_gil_stat_unlocks() -> Int64 = "mbt_hermes_gil_stat_unlocks"

///|
extern "C" fn mbt_hermes_gil_stat_releases() -> Int64 = "mbt_hermes_gil_stat_releases"

///|
extern "C" fn mbt_hermes_gil_stat_leaf_releases() -> Int64 = "mbt_hermes_gil_stat_leaf_releases"

///|
extern "C" fn mbt_hermes_gil_stat_contentions() -> Int64 = "mbt_hermes_gil_stat_contentions"

///|
extern "C" fn mbt_hermes_safepoint_queued() -> Int64 = "mbt_hermes_safepoint_queued"

///|
extern "C" fn mbt_hermes_frame_enter() -> Unit = "mbt_hermes_frame_enter"

///|
extern "C" fn mbt_hermes_frame_exit() -> Unit = "mbt_hermes_frame_exit"

///|
extern "C" fn mbt_hermes_gil_park() -> Int32 = "mbt_hermes_gil_park"

///|
extern "C" fn mbt_hermes_gil_unpark(tok : Int32) -> Unit = "mbt_hermes_gil_unpark"

///|
extern "C" fn mbt_hermes_has_pending_wake() -> Int32 = "mbt_hermes_has_pending_wake"

///|
extern "C" fn mbt_hermes_consume_pending_wake() -> Int32 = "mbt_hermes_consume_pending_wake"

///|
extern "C" fn mbt_hermes_test_gil_is_unlocked() -> Int32 = "mbt_hermes_test_gil_is_unlocked"

///|
extern "C" fn mbt_hermes_sh_unit_name_at(index : Int32) -> Bytes = "mbt_hermes_sh_unit_name_at"

///|
#borrow(rt, name_utf8)
extern "C" fn mbt_hermes_eval_sh_unit_utf8(
  rt : RuntimeBox,
  name_utf8 : Bytes,
) -> ValueBox = "mbt_hermes_eval_sh_unit_utf8"

///|
#borrow(rt)
extern "C" fn mbt_hermes_val_undefined(rt : RuntimeBox) -> ValueBox = "mbt_hermes_val_undefined"

///|
#borrow(rt)
extern "C" fn mbt_hermes_val_null(rt : RuntimeBox) -> ValueBox = "mbt_hermes_val_null"

///|
#borrow(rt)
extern "C" fn mbt_hermes_val_bool(rt : RuntimeBox, b : Int32) -> ValueBox = "mbt_hermes_val_bool"

///|
#borrow(rt)
extern "C" fn mbt_hermes_val_f64(rt : RuntimeBox, n : Double) -> ValueBox = "mbt_hermes_val_f64"

///|
#borrow(rt)
extern "C" fn mbt_hermes_val_i32(rt : RuntimeBox, n : Int32) -> ValueBox = "mbt_hermes_val_i32"

///|
#borrow(rt)
extern "C" fn mbt_hermes_val_i64(rt : RuntimeBox, n : Int64) -> ValueBox = "mbt_hermes_val_i64"

///|
#borrow(rt, str)
extern "C" fn mbt_hermes_val_string(rt : RuntimeBox, str : String) -> ValueBox = "mbt_hermes_val_string"

///|
#borrow(rt, bytes)
extern "C" fn mbt_hermes_val_bytes(rt : RuntimeBox, bytes : Bytes) -> ValueBox = "mbt_hermes_val_bytes"

///|
#borrow(rt, bytes)
extern "C" fn mbt_hermes_val_bytes_slice(
  rt : RuntimeBox,
  bytes : Bytes,
  offset : Int32,
  slice_len : Int32,
) -> ValueBox = "mbt_hermes_val_bytes_slice"

///|
#borrow(rt, bytes)
extern "C" fn mbt_hermes_val_external_bytes(
  rt : RuntimeBox,
  bytes : Bytes,
) -> ValueBox = "mbt_hermes_val_external_bytes"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_clone(rt : RuntimeBox, v : ValueBox) -> ValueBox = "mbt_hermes_val_clone"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_release(rt : RuntimeBox, v : ValueBox) -> Int32 = "mbt_hermes_val_release"

///|
#borrow(v)
extern "C" fn mbt_hermes_val_is_valid(v : ValueBox) -> Int32 = "mbt_hermes_val_is_valid"

///|
#borrow(rt, a, b)
extern "C" fn mbt_hermes_val_strict_equals(
  rt : RuntimeBox,
  a : ValueBox,
  b : ValueBox,
) -> Int32 = "mbt_hermes_val_strict_equals"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_typeof(rt : RuntimeBox, v : ValueBox) -> Int32 = "mbt_hermes_val_typeof"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_is_array(rt : RuntimeBox, v : ValueBox) -> Int32 = "mbt_hermes_val_is_array"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_is_bytes_view(
  rt : RuntimeBox,
  v : ValueBox,
) -> Int32 = "mbt_hermes_val_is_bytes_view"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_to_bool(rt : RuntimeBox, v : ValueBox) -> Int32 = "mbt_hermes_val_to_bool"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_to_f64(rt : RuntimeBox, v : ValueBox) -> Double = "mbt_hermes_val_to_f64"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_to_i32(rt : RuntimeBox, v : ValueBox) -> Int32 = "mbt_hermes_val_to_i32"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_to_i64(rt : RuntimeBox, v : ValueBox) -> Int64 = "mbt_hermes_val_to_i64"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_to_string(rt : RuntimeBox, v : ValueBox) -> String = "mbt_hermes_val_to_string"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_to_bytes(rt : RuntimeBox, v : ValueBox) -> Bytes = "mbt_hermes_val_to_bytes"

///|
#borrow(rt, v)
extern "C" fn mbt_hermes_val_bytes_raw_view(
  rt : RuntimeBox,
  v : ValueBox,
) -> Int32 = "mbt_hermes_val_bytes_raw_view"

///|
#borrow(rt, v, src)
extern "C" fn mbt_hermes_val_write_bytes_slice(
  rt : RuntimeBox,
  v : ValueBox,
  dst_offset : Int32,
  src : Bytes,
  src_offset : Int32,
  byte_len : Int32,
) -> Int32 = "mbt_hermes_val_write_bytes_slice"

///|
#borrow(rt, v, dst)
extern "C" fn mbt_hermes_val_read_bytes_into(
  rt : RuntimeBox,
  v : ValueBox,
  src_offset : Int32,
  dst : FixedArray[Byte],
  dst_offset : Int32,
  byte_len : Int32,
) -> Int32 = "mbt_hermes_val_read_bytes_into"

///|
#borrow(rt, v, dst)
extern "C" fn mbt_hermes_val_read_f32_into(
  rt : RuntimeBox,
  v : ValueBox,
  src_byte_offset : Int32,
  dst : FixedArray[Float],
  dst_offset : Int32,
  count : Int32,
) -> Int32 = "mbt_hermes_val_read_f32_into"

///|
#borrow(rt, v, src)
extern "C" fn mbt_hermes_val_write_f32_into(
  rt : RuntimeBox,
  v : ValueBox,
  dst_byte_offset : Int32,
  src : FixedArray[Float],
  src_offset : Int32,
  count : Int32,
) -> Int32 = "mbt_hermes_val_write_f32_into"

///|
#borrow(rt)
extern "C" fn mbt_hermes_global(rt : RuntimeBox) -> ValueBox = "mbt_hermes_global"

///|
#borrow(rt)
extern "C" fn mbt_hermes_new_object(rt : RuntimeBox) -> ValueBox = "mbt_hermes_new_object"

///|
#borrow(rt)
extern "C" fn mbt_hermes_new_array(rt : RuntimeBox, len : Int32) -> ValueBox = "mbt_hermes_new_array"

///|
#borrow(rt, obj)
extern "C" fn mbt_hermes_val_own_keys(
  rt : RuntimeBox,
  obj : ValueBox,
) -> ValueBox = "mbt_hermes_val_own_keys"

///|
#borrow(rt, obj, key)
extern "C" fn mbt_hermes_get_prop(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
) -> ValueBox = "mbt_hermes_get_prop"

///|
#borrow(rt, obj, key, val)
extern "C" fn mbt_hermes_set_prop(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
  val : ValueBox,
) -> Int32 = "mbt_hermes_set_prop"

///|
#borrow(rt, obj, key)
extern "C" fn mbt_hermes_has_prop(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
) -> Int32 = "mbt_hermes_has_prop"

///|
#borrow(rt, obj, key)
extern "C" fn mbt_hermes_delete_prop(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
) -> Int32 = "mbt_hermes_delete_prop"

///|
#borrow(rt, arr)
extern "C" fn mbt_hermes_array_len(rt : RuntimeBox, arr : ValueBox) -> Int32 = "mbt_hermes_array_len"

///|
#borrow(rt, arr)
extern "C" fn mbt_hermes_get_elem(
  rt : RuntimeBox,
  arr : ValueBox,
  idx : UInt32,
) -> ValueBox = "mbt_hermes_get_elem"

///|
#borrow(rt, arr, val)
extern "C" fn mbt_hermes_set_elem(
  rt : RuntimeBox,
  arr : ValueBox,
  idx : UInt32,
  val : ValueBox,
) -> Int32 = "mbt_hermes_set_elem"

///|
#borrow(rt, fn_val, this_val, argv)
extern "C" fn mbt_hermes_call(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
  argv : FixedArray[ValueBox],
  argc : Int32,
) -> ValueBox = "mbt_hermes_call"

///|
#borrow(rt, fn_val, this_val)
extern "C" fn mbt_hermes_call_0(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
) -> ValueBox = "mbt_hermes_call_0"

///|
#borrow(rt, fn_val, this_val, a0)
extern "C" fn mbt_hermes_call_1(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
  a0 : ValueBox,
) -> ValueBox = "mbt_hermes_call_1"

///|
#borrow(rt, fn_val, this_val, a0, a1)
extern "C" fn mbt_hermes_call_2(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
  a0 : ValueBox,
  a1 : ValueBox,
) -> ValueBox = "mbt_hermes_call_2"

///|
#borrow(rt, fn_val, this_val, a0, a1, a2)
extern "C" fn mbt_hermes_call_3(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
  a0 : ValueBox,
  a1 : ValueBox,
  a2 : ValueBox,
) -> ValueBox = "mbt_hermes_call_3"

///|
#borrow(rt, fn_val, this_val, argv)
extern "C" fn mbt_hermes_call_void(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
  argv : FixedArray[ValueBox],
  argc : Int32,
) -> Unit = "mbt_hermes_call_void"

///|
#borrow(rt, fn_val, this_val)
extern "C" fn mbt_hermes_call_void_0(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
) -> Unit = "mbt_hermes_call_void_0"

///|
#borrow(rt, fn_val, this_val, a0)
extern "C" fn mbt_hermes_call_void_1(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
  a0 : ValueBox,
) -> Unit = "mbt_hermes_call_void_1"

///|
#borrow(rt, fn_val, this_val, a0, a1)
extern "C" fn mbt_hermes_call_void_2(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
  a0 : ValueBox,
  a1 : ValueBox,
) -> Unit = "mbt_hermes_call_void_2"

///|
#borrow(rt, fn_val, this_val, a0, a1, a2)
extern "C" fn mbt_hermes_call_void_3(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
  a0 : ValueBox,
  a1 : ValueBox,
  a2 : ValueBox,
) -> Unit = "mbt_hermes_call_void_3"

///|
#borrow(rt, fn_val, this_val, a0, a1, a2, a3)
extern "C" fn mbt_hermes_call_void_4(
  rt : RuntimeBox,
  fn_val : ValueBox,
  this_val : ValueBox,
  has_this : Int32,
  a0 : ValueBox,
  a1 : ValueBox,
  a2 : ValueBox,
  a3 : ValueBox,
) -> Unit = "mbt_hermes_call_void_4"

///|
#borrow(rt, fn_val)
extern "C" fn mbt_hermes_call_void_f64_2(
  rt : RuntimeBox,
  fn_val : ValueBox,
  a0 : Double,
  a1 : Double,
) -> Unit = "mbt_hermes_call_void_f64_2"

///|
#borrow(rt, fn_val, a2, a3)
extern "C" fn mbt_hermes_call_void_f64_2_val_2(
  rt : RuntimeBox,
  fn_val : ValueBox,
  a0 : Double,
  a1 : Double,
  a2 : ValueBox,
  a3 : ValueBox,
) -> Unit = "mbt_hermes_call_void_f64_2_val_2"

///|
#borrow(rt, fn_val, a0)
extern "C" fn mbt_hermes_call_void_str_1(
  rt : RuntimeBox,
  fn_val : ValueBox,
  a0 : String,
) -> Unit = "mbt_hermes_call_void_str_1"

///|
#borrow(rt, fn_val, a0, a1)
extern "C" fn mbt_hermes_call_void_str_2(
  rt : RuntimeBox,
  fn_val : ValueBox,
  a0 : String,
  a1 : String,
) -> Unit = "mbt_hermes_call_void_str_2"

///|
#borrow(rt, obj, key)
extern "C" fn mbt_hermes_set_prop_f64(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
  v : Double,
) -> Int32 = "mbt_hermes_set_prop_f64"

///|
#borrow(rt, obj, key)
extern "C" fn mbt_hermes_set_prop_i32(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
  v : Int32,
) -> Int32 = "mbt_hermes_set_prop_i32"

///|
#borrow(rt, obj, key)
extern "C" fn mbt_hermes_set_prop_bool(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
  v : Int32,
) -> Int32 = "mbt_hermes_set_prop_bool"

///|
#borrow(rt, obj, key, v)
extern "C" fn mbt_hermes_set_prop_str(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
  v : String,
) -> Int32 = "mbt_hermes_set_prop_str"

///|
#borrow(rt, obj, key)
extern "C" fn mbt_hermes_set_prop_null(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
) -> Int32 = "mbt_hermes_set_prop_null"

///|
#borrow(rt, obj, key)
extern "C" fn mbt_hermes_get_prop_f64_or(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
  fallback : Double,
) -> Double = "mbt_hermes_get_prop_f64_or"

///|
#borrow(rt, obj, key)
extern "C" fn mbt_hermes_get_prop_i32_or(
  rt : RuntimeBox,
  obj : ValueBox,
  key : String,
  fallback : Int32,
) -> Int32 = "mbt_hermes_get_prop_i32_or"

///|
#borrow(rt, name, argv)
extern "C" fn mbt_hermes_call_global(
  rt : RuntimeBox,
  name : String,
  argv : FixedArray[ValueBox],
  argc : Int32,
) -> ValueBox = "mbt_hermes_call_global"

///|
#borrow(rt, name)
extern "C" fn mbt_hermes_call_global_0(
  rt : RuntimeBox,
  name : String,
) -> ValueBox = "mbt_hermes_call_global_0"

///|
#borrow(rt, name, a0)
extern "C" fn mbt_hermes_call_global_1(
  rt : RuntimeBox,
  name : String,
  a0 : ValueBox,
) -> ValueBox = "mbt_hermes_call_global_1"

///|
#borrow(rt, name, a0, a1)
extern "C" fn mbt_hermes_call_global_2(
  rt : RuntimeBox,
  name : String,
  a0 : ValueBox,
  a1 : ValueBox,
) -> ValueBox = "mbt_hermes_call_global_2"

///|
#borrow(rt, name, a0, a1, a2)
extern "C" fn mbt_hermes_call_global_3(
  rt : RuntimeBox,
  name : String,
  a0 : ValueBox,
  a1 : ValueBox,
  a2 : ValueBox,
) -> ValueBox = "mbt_hermes_call_global_3"

///|
#borrow(rt, val)
extern "C" fn mbt_hermes_json_stringify(
  rt : RuntimeBox,
  val : ValueBox,
) -> String = "mbt_hermes_json_stringify"

///|
#borrow(rt, json)
extern "C" fn mbt_hermes_json_parse(rt : RuntimeBox, json : String) -> ValueBox = "mbt_hermes_json_parse"

///|
#borrow(rt, name)
extern "C" fn mbt_hermes_create_function(
  rt : RuntimeBox,
  name : String,
  cb_id : Int32,
  invoke : FuncRef[(Int32, UInt64, UInt64, Int32) -> Int32],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> ValueBox = "mbt_hermes_create_function"

///|
#borrow(rt, ns, ops_packed)
extern "C" fn mbt_hermes_install_global_namespace(
  rt : RuntimeBox,
  ns : String,
  ops_packed : Bytes,
  op_count : Int32,
  slot_id : Int32,
  cb_id : Int32,
  invoke : FuncRef[(Int32, Int32, Int32, UInt64, UInt64, Int32) -> Int32],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_hermes_install_global_namespace"

///|
#borrow(rt, target, ns, ops_packed)
extern "C" fn mbt_hermes_install_target_namespace(
  rt : RuntimeBox,
  target : ValueBox,
  ns : String,
  ops_packed : Bytes,
  op_count : Int32,
  slot_id : Int32,
  cb_id : Int32,
  invoke : FuncRef[(Int32, Int32, Int32, UInt64, UInt64, Int32) -> Int32],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_hermes_install_target_namespace"

///|
#borrow(rt, ns, ops_packed)
extern "C" fn mbt_hermes_install_integers(
  rt : RuntimeBox,
  ns : String,
  ops_packed : Bytes,
  op_count : Int32,
  slot_id : Int32,
  cb_id : Int32,
  invoke : FuncRef[(Int32, Int32, Int32, Int32, Int32, Int32, Int32) -> Int32],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_hermes_install_integers"

///|
extern "C" fn mbt_hermes_ctx_arg_typeof(ctx : UInt64, idx : Int32) -> Int32 = "mbt_hermes_ctx_arg_typeof"

///|
extern "C" fn mbt_hermes_ctx_arg_is_bytes_view(
  ctx : UInt64,
  idx : Int32,
) -> Int32 = "mbt_hermes_ctx_arg_is_bytes_view"

///|
extern "C" fn mbt_hermes_ctx_arg_bool(ctx : UInt64, idx : Int32) -> Int32 = "mbt_hermes_ctx_arg_bool"

///|
extern "C" fn mbt_hermes_ctx_arg_f64(ctx : UInt64, idx : Int32) -> Double = "mbt_hermes_ctx_arg_f64"

///|
extern "C" fn mbt_hermes_ctx_arg_i32(ctx : UInt64, idx : Int32) -> Int32 = "mbt_hermes_ctx_arg_i32"

///|
extern "C" fn mbt_hermes_ctx_arg_string(ctx : UInt64, idx : Int32) -> String = "mbt_hermes_ctx_arg_string"

///|
extern "C" fn mbt_hermes_ctx_arg_bytes(ctx : UInt64, idx : Int32) -> Bytes = "mbt_hermes_ctx_arg_bytes"

///|
#borrow(src)
extern "C" fn mbt_hermes_ctx_arg_copy_into(
  ctx : UInt64,
  idx : Int32,
  src : Bytes,
) -> Int32 = "mbt_hermes_ctx_arg_copy_into"

///|
extern "C" fn mbt_hermes_ctx_arg_bytes_raw_view(
  ctx : UInt64,
  idx : Int32,
) -> Int32 = "mbt_hermes_ctx_arg_bytes_raw_view"

///|
#borrow(src)
extern "C" fn mbt_hermes_ctx_arg_write_bytes_slice(
  ctx : UInt64,
  idx : Int32,
  dst_offset : Int32,
  src : Bytes,
  src_offset : Int32,
  byte_len : Int32,
) -> Int32 = "mbt_hermes_ctx_arg_write_bytes_slice"

///|
#borrow(dst)
extern "C" fn mbt_hermes_ctx_arg_read_bytes_into(
  ctx : UInt64,
  idx : Int32,
  src_offset : Int32,
  dst : FixedArray[Byte],
  dst_offset : Int32,
  byte_len : Int32,
) -> Int32 = "mbt_hermes_ctx_arg_read_bytes_into"

///|
#borrow(dst)
extern "C" fn mbt_hermes_ctx_arg_read_f32_into(
  ctx : UInt64,
  idx : Int32,
  src_byte_offset : Int32,
  dst : FixedArray[Float],
  dst_offset : Int32,
  count : Int32,
) -> Int32 = "mbt_hermes_ctx_arg_read_f32_into"

///|
#borrow(src)
extern "C" fn mbt_hermes_ctx_arg_write_f32_into(
  ctx : UInt64,
  idx : Int32,
  dst_byte_offset : Int32,
  src : FixedArray[Float],
  src_offset : Int32,
  count : Int32,
) -> Int32 = "mbt_hermes_ctx_arg_write_f32_into"

///|
extern "C" fn mbt_hermes_ctx_arg_value(ctx : UInt64, idx : Int32) -> ValueBox = "mbt_hermes_ctx_arg_value"

///|
extern "C" fn mbt_hermes_ctx_this_value(ctx : UInt64) -> ValueBox = "mbt_hermes_ctx_this_value"

///|
extern "C" fn mbt_hermes_ctx_ret_undef(ctx : UInt64) -> Unit = "mbt_hermes_ctx_ret_undef"

///|
extern "C" fn mbt_hermes_ctx_ret_null(ctx : UInt64) -> Unit = "mbt_hermes_ctx_ret_null"

///|
extern "C" fn mbt_hermes_ctx_ret_bool(ctx : UInt64, b : Int32) -> Unit = "mbt_hermes_ctx_ret_bool"

///|
extern "C" fn mbt_hermes_ctx_ret_f64(ctx : UInt64, n : Double) -> Unit = "mbt_hermes_ctx_ret_f64"

///|
extern "C" fn mbt_hermes_ctx_ret_i32(ctx : UInt64, n : Int32) -> Unit = "mbt_hermes_ctx_ret_i32"

///|
#borrow(s)
extern "C" fn mbt_hermes_ctx_ret_string(ctx : UInt64, s : String) -> Int32 = "mbt_hermes_ctx_ret_string"

///|
#borrow(b)
extern "C" fn mbt_hermes_ctx_ret_bytes(ctx : UInt64, b : Bytes) -> Int32 = "mbt_hermes_ctx_ret_bytes"

///|
#borrow(b)
extern "C" fn mbt_hermes_ctx_ret_bytes_slice(
  ctx : UInt64,
  b : Bytes,
  offset : Int32,
  slice_len : Int32,
) -> Int32 = "mbt_hermes_ctx_ret_bytes_slice"

///|
#borrow(b)
extern "C" fn mbt_hermes_ctx_ret_external_bytes(
  ctx : UInt64,
  b : Bytes,
) -> Int32 = "mbt_hermes_ctx_ret_external_bytes"

///|
#borrow(v)
extern "C" fn mbt_hermes_ctx_ret_value(ctx : UInt64, v : ValueBox) -> Int32 = "mbt_hermes_ctx_ret_value"

///|
#borrow(msg)
extern "C" fn mbt_hermes_ctx_throw(ctx : UInt64, msg : String) -> Unit = "mbt_hermes_ctx_throw"

///|
#borrow(rt)
extern "C" fn mbt_hermes_raw_napi_env(rt : RuntimeBox) -> UInt64 = "mbt_hermes_raw_napi_env"

///|
#borrow(rt)
extern "C" fn mbt_hermes_set_close_hook(
  rt : RuntimeBox,
  cb_id : Int32,
  invoke : FuncRef[(Int32) -> Unit],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_hermes_set_close_hook"

///|
#borrow(rt)
extern "C" fn mbt_hermes_load_napi_module_ptr(
  rt : RuntimeBox,
  init_fn_addr : UInt64,
) -> ValueBox = "mbt_hermes_load_napi_module_ptr"

///|
#borrow(rt, name)
extern "C" fn mbt_hermes_register_napi_module_ptr(
  rt : RuntimeBox,
  name : String,
  init_fn_addr : UInt64,
) -> Int32 = "mbt_hermes_register_napi_module_ptr"

///|
#borrow(rt, global_fn_name)
extern "C" fn mbt_hermes_install_napi_require(
  rt : RuntimeBox,
  global_fn_name : String,
) -> Int32 = "mbt_hermes_install_napi_require"

///|
#borrow(rt, path_utf8)
extern "C" fn mbt_hermes_dlopen_napi_addon(
  rt : RuntimeBox,
  path_utf8 : Bytes,
) -> ValueBox = "mbt_hermes_dlopen_napi_addon"

///|
#borrow(rt)
extern "C" fn mbt_hermes_val_foreign_bytes(
  rt : RuntimeBox,
  data_ptr : UInt64,
  byte_len : Int32,
  cb_id : Int32,
  invoke_release : FuncRef[(Int32) -> Unit],
) -> ValueBox = "mbt_hermes_val_foreign_bytes"

///|
#borrow(rt, vals)
extern "C" fn mbt_hermes_val_f64_array(
  rt : RuntimeBox,
  vals : FixedArray[Double],
  count : Int32,
) -> ValueBox = "mbt_hermes_val_f64_array"

///|
#borrow(rt, fn_val)
extern "C" fn mbt_hermes_call_i32_2(
  rt : RuntimeBox,
  fn_val : ValueBox,
  a : Int32,
  b : Int32,
) -> Int32 = "mbt_hermes_call_i32_2"

///|
extern "C" fn mbt_hermes_ctx_arg_byte_len(ctx : UInt64, idx : Int32) -> Int32 = "mbt_hermes_ctx_arg_byte_len"

///|
extern "C" fn mbt_hermes_ctx_arg_is_strict(ctx : UInt64, idx : Int32) -> Int32 = "mbt_hermes_ctx_arg_is_strict"

///|
#borrow(vals)
extern "C" fn mbt_hermes_ctx_ret_f64_array(
  ctx : UInt64,
  vals : FixedArray[Double],
  count : Int32,
) -> Int32 = "mbt_hermes_ctx_ret_f64_array"

///|
#borrow(rt)
extern "C" fn mbt_hermes_set_wakeup_hook(
  rt : RuntimeBox,
  cb_id : Int32,
  invoke : FuncRef[(Int32) -> Unit],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_hermes_set_wakeup_hook"

///|
#borrow(rt)
extern "C" fn mbt_hermes_drain_platform_tasks(
  rt : RuntimeBox,
  max_tasks : Int32,
) -> Int32 = "mbt_hermes_drain_platform_tasks"

///|
#borrow(rt)
extern "C" fn mbt_hermes_has_pending_async_work(rt : RuntimeBox) -> Int32 = "mbt_hermes_has_pending_async_work"

///|
#borrow(rt, cause_utf8)
extern "C" fn mbt_hermes_collect_garbage_cause(
  rt : RuntimeBox,
  cause_utf8 : Bytes,
) -> Int32 = "mbt_hermes_collect_garbage_cause"

///|
#borrow(rt)
extern "C" fn mbt_hermes_cancel_async_timeout(rt : RuntimeBox) -> Int32 = "mbt_hermes_cancel_async_timeout"

///|
#borrow(rt)
extern "C" fn mbt_hermes_reset_timezone_cache(rt : RuntimeBox) -> Unit = "mbt_hermes_reset_timezone_cache"

///|
#borrow(rt)
extern "C" fn mbt_hermes_clear_timers(rt : RuntimeBox) -> Int32 = "mbt_hermes_clear_timers"

///|
#borrow(rt)
extern "C" fn mbt_hermes_set_console_hook(
  rt : RuntimeBox,
  cb_id : Int32,
  invoke : FuncRef[(Int32, Int32, UInt64, Int32) -> Unit],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_hermes_set_console_hook"

///|
extern "C" fn mbt_hermes_string_from_u16_raw(
  ptr : UInt64,
  len : Int32,
) -> String = "mbt_hermes_string_from_u16_raw"

///|
#borrow(rt, val, transfers)
extern "C" fn mbt_hermes_val_serialize(
  rt : RuntimeBox,
  val : ValueBox,
  transfers : FixedArray[ValueBox],
  transfer_count : Int32,
) -> SerializedBox = "mbt_hermes_val_serialize"

///|
#borrow(rt, ser)
extern "C" fn mbt_hermes_val_deserialize(
  rt : RuntimeBox,
  ser : SerializedBox,
) -> ValueBox = "mbt_hermes_val_deserialize"

///|
#borrow(bytes)
extern "C" fn mbt_hermes_is_hbc_slice(
  bytes : Bytes,
  offset : Int32,
  slice_len : Int32,
) -> Int32 = "mbt_hermes_is_hbc_slice"

///|
#borrow(bytes)
extern "C" fn mbt_hermes_hbc_sanity_check_slice(
  bytes : Bytes,
  offset : Int32,
  slice_len : Int32,
) -> Bytes = "mbt_hermes_hbc_sanity_check_slice"

///|
#borrow(bytes)
extern "C" fn mbt_hermes_prefetch_hbc_slice(
  bytes : Bytes,
  offset : Int32,
  slice_len : Int32,
) -> Unit = "mbt_hermes_prefetch_hbc_slice"

///|
#borrow(bytes)
extern "C" fn mbt_hermes_hbc_epilogue_slice(
  bytes : Bytes,
  offset : Int32,
  slice_len : Int32,
) -> Int64 = "mbt_hermes_hbc_epilogue_slice"

///|
#borrow(rt, src_bytes, map_bytes, url_utf8)
extern "C" fn mbt_hermes_eval_utf8_with_source_map(
  rt : RuntimeBox,
  src_bytes : Bytes,
  src_off : Int32,
  src_len : Int32,
  map_bytes : Bytes,
  map_off : Int32,
  map_len : Int32,
  url_utf8 : Bytes,
) -> ValueBox = "mbt_hermes_eval_utf8_with_source_map"

///|
#borrow(rt)
extern "C" fn mbt_hermes_heap_info(
  rt : RuntimeBox,
  include_expensive : Int32,
) -> Int32 = "mbt_hermes_heap_info"

///|
#borrow(rt)
extern "C" fn mbt_hermes_heap_info_json(
  rt : RuntimeBox,
  include_expensive : Int32,
) -> Bytes = "mbt_hermes_heap_info_json"

///|
#borrow(rt, path_utf8)
extern "C" fn mbt_hermes_heap_snapshot_file(
  rt : RuntimeBox,
  path_utf8 : Bytes,
  capture_numeric : Int32,
) -> Int32 = "mbt_hermes_heap_snapshot_file"

///|
#borrow(rt)
extern "C" fn mbt_hermes_heap_snapshot_bytes(
  rt : RuntimeBox,
  capture_numeric : Int32,
) -> Bytes = "mbt_hermes_heap_snapshot_bytes"

///|
#borrow(rt)
extern "C" fn mbt_hermes_sampling_profiler_enable(
  rt : RuntimeBox,
  mean_hz : Double,
) -> Int32 = "mbt_hermes_sampling_profiler_enable"

///|
#borrow(rt)
extern "C" fn mbt_hermes_sampling_profiler_disable_and_dump(
  rt : RuntimeBox,
) -> Bytes = "mbt_hermes_sampling_profiler_disable_and_dump"

///|
extern "C" fn mbt_hermes_bytes_from_raw(ptr : UInt64, len : Int32) -> Bytes = "mbt_hermes_bytes_from_raw"

///|
extern "C" fn mbt_hermes_cdp_state_null_box() -> CdpStateBox = "mbt_hermes_cdp_state_null_box"

///|
#borrow(rt, state_opt)
extern "C" fn mbt_hermes_cdp_new(
  rt : RuntimeBox,
  context_id : Int32,
  state_opt : CdpStateBox,
  has_state : Int32,
  cb_id : Int32,
  invoke_msg : FuncRef[(Int32, UInt64, Int32) -> Unit],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> CdpBox = "mbt_hermes_cdp_new"

///|
#borrow(cdp)
extern "C" fn mbt_hermes_cdp_close(cdp : CdpBox) -> Unit = "mbt_hermes_cdp_close"

///|
#borrow(cdp)
extern "C" fn mbt_hermes_cdp_is_closed(cdp : CdpBox) -> Int32 = "mbt_hermes_cdp_is_closed"

///|
#borrow(cdp, json_utf8)
extern "C" fn mbt_hermes_cdp_handle_command(
  cdp : CdpBox,
  json_utf8 : Bytes,
) -> Int32 = "mbt_hermes_cdp_handle_command"

///|
#borrow(cdp, json_utf8)
extern "C" fn mbt_hermes_cdp_handle_command_slice(
  cdp : CdpBox,
  json_utf8 : Bytes,
  offset : Int32,
  len : Int32,
) -> Int32 = "mbt_hermes_cdp_handle_command_slice"

///|
#borrow(cdp)
extern "C" fn mbt_hermes_cdp_enable_runtime(cdp : CdpBox) -> Int32 = "mbt_hermes_cdp_enable_runtime"

///|
#borrow(cdp)
extern "C" fn mbt_hermes_cdp_enable_debugger(cdp : CdpBox) -> Int32 = "mbt_hermes_cdp_enable_debugger"

///|
#borrow(rt, cdp)
extern "C" fn mbt_hermes_cdp_service_tasks(
  rt : RuntimeBox,
  cdp : CdpBox,
) -> Int32 = "mbt_hermes_cdp_service_tasks"

///|
#borrow(rt, cdp)
extern "C" fn mbt_hermes_cdp_extract_state(
  rt : RuntimeBox,
  cdp : CdpBox,
) -> CdpStateBox = "mbt_hermes_cdp_extract_state"

///|
#borrow(rt, target, name, val)
extern "C" fn mbt_hermes_define_data_property(
  rt : RuntimeBox,
  target : ValueBox,
  has_target : Int32,
  name : String,
  val : ValueBox,
  writable : Int32,
  enumerable : Int32,
  configurable : Int32,
) -> Int32 = "mbt_hermes_define_data_property"

///|
#borrow(rt, name)
extern "C" fn mbt_hermes_define_global_lazy_property(
  rt : RuntimeBox,
  name : String,
  enumerable : Int32,
  cb_id : Int32,
  invoke : FuncRef[(Int32, UInt64, UInt64) -> Int32],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_hermes_define_global_lazy_property"

///|
#borrow(rt, target, name)
extern "C" fn mbt_hermes_define_target_lazy_property(
  rt : RuntimeBox,
  target : ValueBox,
  name : String,
  enumerable : Int32,
  cb_id : Int32,
  invoke : FuncRef[(Int32, UInt64, UInt64) -> Int32],
  drop_cb : FuncRef[(Int32) -> Unit],
) -> Int32 = "mbt_hermes_define_target_lazy_property"

///|
#borrow(val)
extern "C" fn mbt_hermes_lazy_ctx_set_result(
  ctx : UInt64,
  val : ValueBox,
) -> Int32 = "mbt_hermes_lazy_ctx_set_result"

///|
#borrow(msg)
extern "C" fn mbt_hermes_lazy_ctx_set_error(ctx : UInt64, msg : String) -> Unit = "mbt_hermes_lazy_ctx_set_error"
