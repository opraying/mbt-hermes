///|
/// Structured JS exception raised by a MoonBit Node-API addon handler.
pub(all) suberror AddonError {
  TypeError(message~ : String)
  Error(message~ : String)
}

///|
#borrow(name_utf8)
extern "C" fn c_def_fn(
  env_u : UInt64,
  exports_u : UInt64,
  name_utf8 : Bytes,
  cb_id : Int,
  invoke : FuncRef[(Int, UInt64, UInt64, Int, UInt64, FixedArray[UInt64]) -> Unit],
  drop_cb : FuncRef[(Int) -> Unit],
) -> Int = "mbt_napi_addon_def_fn"

///|
#borrow(key_utf8, val_u16)
extern "C" fn c_set_string(
  env_u : UInt64,
  obj_u : UInt64,
  key_utf8 : Bytes,
  val_u16 : String,
) -> Int = "mbt_napi_addon_set_string"

///|
#borrow(key_utf8)
extern "C" fn c_set_int(
  env_u : UInt64,
  obj_u : UInt64,
  key_utf8 : Bytes,
  v : Int,
) -> Int = "mbt_napi_addon_set_int"

///|
#borrow(ok_out)
extern "C" fn c_arg_int(
  env_u : UInt64,
  argv_u : UInt64,
  idx : Int,
  ok_out : FixedArray[Int],
) -> Int = "mbt_napi_addon_arg_int"

///|
#borrow(ok_out)
extern "C" fn c_arg_double(
  env_u : UInt64,
  argv_u : UInt64,
  idx : Int,
  ok_out : FixedArray[Int],
) -> Double = "mbt_napi_addon_arg_double"

///|
#borrow(ok_out)
extern "C" fn c_arg_string(
  env_u : UInt64,
  argv_u : UInt64,
  idx : Int,
  ok_out : FixedArray[Int],
) -> String = "mbt_napi_addon_arg_string"

///|
#borrow(ok_out)
extern "C" fn c_arg_bytes(
  env_u : UInt64,
  argv_u : UInt64,
  idx : Int,
  ok_out : FixedArray[Int],
) -> Bytes = "mbt_napi_addon_arg_bytes"

///|
extern "C" fn c_mk_int(env_u : UInt64, v : Int) -> UInt64 = "mbt_napi_addon_mk_int"

///|
extern "C" fn c_mk_double(env_u : UInt64, v : Double) -> UInt64 = "mbt_napi_addon_mk_double"

///|
extern "C" fn c_mk_bool(env_u : UInt64, v : Int) -> UInt64 = "mbt_napi_addon_mk_bool"

///|
#borrow(s)
extern "C" fn c_mk_string(env_u : UInt64, s : String) -> UInt64 = "mbt_napi_addon_mk_string"

///|
#borrow(b)
extern "C" fn c_mk_bytes(env_u : UInt64, b : Bytes) -> UInt64 = "mbt_napi_addon_mk_bytes"

///|
extern "C" fn c_mk_resolved_promise(env_u : UInt64, val_u : UInt64) -> UInt64 = "mbt_napi_addon_mk_resolved_promise"

///|
#borrow(msg_utf8)
extern "C" fn c_throw(env_u : UInt64, is_type_err : Int, msg_utf8 : Bytes) -> Unit = "mbt_napi_addon_throw"

///|
extern "C" fn c_set_plugin_entry(
  cb_id : Int,
  setup_fn : FuncRef[(Int, UInt64, UInt64) -> UInt64],
) -> Unit = "mbt_napi_addon_set_plugin_entry"

///|
pub struct CallInfo {
  priv env : UInt64
  priv argc : Int
  priv argv : UInt64
  priv mut ret_val : UInt64
}

///|
pub fn CallInfo::argc(self : CallInfo) -> Int {
  self.argc
}

///|
pub fn CallInfo::arg_int(self : CallInfo, index : Int) -> Int raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing integer argument at index \{index}")
  }
  let ok : FixedArray[Int] = [0]
  let v = c_arg_int(self.env, self.argv, index, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected integer at argument \{index}")
  }
  v
}

///|
pub fn CallInfo::arg_double(self : CallInfo, index : Int) -> Double raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing number argument at index \{index}")
  }
  let ok : FixedArray[Int] = [0]
  let v = c_arg_double(self.env, self.argv, index, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected number at argument \{index}")
  }
  v
}

///|
pub fn CallInfo::arg_string(self : CallInfo, index : Int) -> String raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing string argument at index \{index}")
  }
  let ok : FixedArray[Int] = [0]
  let s = c_arg_string(self.env, self.argv, index, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected string at argument \{index}")
  }
  s
}

///|
pub fn CallInfo::arg_bytes(self : CallInfo, index : Int) -> Bytes raise AddonError {
  if index < 0 || index >= self.argc {
    raise TypeError(message="missing bytes argument at index \{index}")
  }
  let ok : FixedArray[Int] = [0]
  let b = c_arg_bytes(self.env, self.argv, index, ok)
  if ok[0] == 0 {
    raise TypeError(message="expected Uint8Array or ArrayBuffer at argument \{index}")
  }
  b
}

///|
pub fn CallInfo::ret_int(self : CallInfo, v : Int) -> Unit {
  self.ret_val = c_mk_int(self.env, v)
}

///|
pub fn CallInfo::ret_double(self : CallInfo, v : Double) -> Unit {
  self.ret_val = c_mk_double(self.env, v)
}

///|
pub fn CallInfo::ret_bool(self : CallInfo, v : Bool) -> Unit {
  self.ret_val = c_mk_bool(self.env, if v { 1 } else { 0 })
}

///|
pub fn CallInfo::ret_string(self : CallInfo, s : String) -> Unit {
  self.ret_val = c_mk_string(self.env, s)
}

///|
pub fn CallInfo::ret_bytes(self : CallInfo, b : Bytes) -> Unit {
  self.ret_val = c_mk_bytes(self.env, b)
}

///|
pub fn CallInfo::ret_resolved_promise_string(self : CallInfo, s : String) -> Unit {
  let sv = c_mk_string(self.env, s)
  self.ret_val = c_mk_resolved_promise(self.env, sv)
}

///|
pub fn CallInfo::ret_resolved_promise_int(self : CallInfo, v : Int) -> Unit {
  let iv = c_mk_int(self.env, v)
  self.ret_val = c_mk_resolved_promise(self.env, iv)
}

///|
let addon_handlers : Array[((CallInfo) -> Unit raise AddonError)?] = []

///|
let addon_free_ids : Array[Int] = []

///|
fn register_handler(f : (CallInfo) -> Unit raise AddonError) -> Int {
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
fn drop_handler(id : Int) -> Unit {
  if id >= 0 && id < addon_handlers.length() {
    addon_handlers[id] = None
    addon_free_ids.push(id)
  }
}

///|
fn invoke_handler(
  id : Int,
  env_u : UInt64,
  _info_u : UInt64,
  argc : Int,
  argv_u : UInt64,
  ret_out : FixedArray[UInt64],
) -> Unit {
  if id < 0 || id >= addon_handlers.length() {
    return
  }
  match addon_handlers[id] {
    Some(f) => {
      let call : CallInfo = { env: env_u, argc, argv: argv_u, ret_val: 0UL }
      f(call) catch {
        TypeError(message~) => c_throw(env_u, 1, @utf8.encode(message))
        Error(message~) => c_throw(env_u, 0, @utf8.encode(message))
      }
      ret_out[0] = call.ret_val
    }
    None => ()
  }
}

///|
/// Node-API module `exports` builder passed to `init_module`.
pub struct Exports {
  priv env : UInt64
  priv obj : UInt64
}

///|
pub fn Exports::def_fn(
  self : Exports,
  name : String,
  handler : (CallInfo) -> Unit raise AddonError,
) -> Unit raise AddonError {
  let id = register_handler(handler)
  let rc = c_def_fn(
    self.env,
    self.obj,
    @utf8.encode(name),
    id,
    fn(i, e, inf, ac, av, ro) { invoke_handler(i, e, inf, ac, av, ro) },
    fn(i) { drop_handler(i) },
  )
  if rc != 0 {
    drop_handler(id)
    raise Error(message="failed to define N-API function '\{name}'")
  }
}

///|
pub fn Exports::set_string(
  self : Exports,
  key : String,
  value : String,
) -> Unit raise AddonError {
  if c_set_string(self.env, self.obj, @utf8.encode(key), value) != 0 {
    raise Error(message="failed to set string property '\{key}'")
  }
}

///|
pub fn Exports::set_int(
  self : Exports,
  key : String,
  value : Int,
) -> Unit raise AddonError {
  if c_set_int(self.env, self.obj, @utf8.encode(key), value) != 0 {
    raise Error(message="failed to set int property '\{key}'")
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
  let ex : Exports = { env: env_ptr, obj: exports_ptr }
  setup(ex) catch {
    TypeError(message~) => {
      c_throw(env_ptr, 1, @utf8.encode(message))
      return 0UL
    }
    Error(message~) => {
      c_throw(env_ptr, 0, @utf8.encode(message))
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
///
/// Zero C files required: `NapiAddon` automatically exports standard
/// `napi_register_module_v1(env, exports)` for dynamic `.node` loading!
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
