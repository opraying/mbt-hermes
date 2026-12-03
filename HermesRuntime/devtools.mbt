// Heap Telemetry, Statistical CPU Sampling Profiler, & Folly-Free Chrome DevTools Protocol (`CDPAgent`).

///|
/// Instantaneous Hermes GC & heap telemetry snapshot (`jsi::Instrumentation::getHeapInfo`).
#derive(Eq, Debug)
pub(all) struct HeapInfo {
  allocated_bytes : UInt64
  heap_size_bytes : UInt64
  total_allocated_bytes : UInt64
  peak_allocated_bytes : UInt64
  peak_live_after_gc_bytes : UInt64
  external_bytes : UInt64
  malloc_size_estimate : UInt64
  num_collections : UInt64
}

///|
pub extend HeapInfo with Eq::{equal, not_equal}

///|
pub extend HeapInfo with @debug.Debug::{to_repr}

///|
let persistent_hooks : Array[(() -> Unit)?] = []

///|
let free_persistent_ids : Array[Int32] = []

///|
fn alloc_persistent_hook(f : () -> Unit) -> Int32 {
  match free_persistent_ids.pop() {
    Some(id) => {
      persistent_hooks[id] = Some(f)
      id
    }
    None => {
      let id = persistent_hooks.length()
      persistent_hooks.push(Some(f))
      id
    }
  }
}

///|
fn invoke_persistent_hook(id : Int32) -> Unit {
  if id >= 0 && id < persistent_hooks.length() {
    if persistent_hooks[id] is Some(f) {
      f()
    }
  }
}

///|
fn drop_persistent_hook(id : Int32) -> Unit {
  if id >= 0 && id < persistent_hooks.length() {
    if persistent_hooks[id] is Some(_) {
      persistent_hooks[id] = None
      free_persistent_ids.push(id)
    }
  }
}

///|
/// Register a thread-safe wakeup notification callback invoked whenever a background
/// `napi_async_work` worker, `napi_threadsafe_function`, Hermes `Worker`, built-in timer,
/// or `CdpSession` enqueues tasks for `Runtime::drain_platform_tasks()`.
pub fn Runtime::set_wakeup_hook(
  self : Runtime,
  hook : () -> Unit,
) -> Unit raise HermesError {
  let id = alloc_persistent_hook(hook)
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_set_wakeup_hook(
    self.0,
    id,
    fn(i) { invoke_persistent_hook(i) },
    fn(i) { drop_persistent_hook(i) },
  )
  check_status(self.0, rc)
}

///|
/// Clear all armed built-in `setTimeout` / `setInterval` / `setImmediate` timers on this `Runtime`
/// (ideal for Dev HMR boundary resets without restarting the VM!).
pub fn Runtime::clear_timers(self : Runtime) -> Unit raise HermesError {
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_clear_timers(self.0)
  check_status(self.0, rc)
}

///|
/// Severity level of a guest `console.*` call.
#derive(Eq, Debug)
pub(all) enum ConsoleLevel {
  Log
  Info
  Warn
  Error
  Debug
}

///|
pub extend ConsoleLevel with Eq::{equal, not_equal}

///|
pub extend ConsoleLevel with @debug.Debug::{to_repr}

///|
let console_hooks : Array[((ConsoleLevel, String) -> Unit)?] = []

///|
let free_console_ids : Array[Int32] = []

///|
fn alloc_console_hook(f : (ConsoleLevel, String) -> Unit) -> Int32 {
  match free_console_ids.pop() {
    Some(id) => {
      console_hooks[id] = Some(f)
      id
    }
    None => {
      let id = console_hooks.length()
      console_hooks.push(Some(f))
      id
    }
  }
}

///|
fn invoke_console_hook(
  id : Int32,
  level : Int32,
  u16_ptr : UInt64,
  u16_len : Int32,
) -> Unit {
  if id >= 0 && id < console_hooks.length() {
    if console_hooks[id] is Some(f) {
      let lv = match level {
        1 => Info
        2 => Warn
        3 => Error
        4 => Debug
        _ => Log
      }
      f(lv, mbt_hermes_string_from_u16_raw(u16_ptr, u16_len))
    }
  }
}

///|
fn drop_console_hook(id : Int32) -> Unit {
  if id >= 0 && id < console_hooks.length() {
    if console_hooks[id] is Some(_) {
      console_hooks[id] = None
      free_console_ids.push(id)
    }
  }
}

///|
/// Attach a zero-transcode UTF-16LE sink for built-in `console.{log, info, warn, error, debug, trace}`.
pub fn Runtime::set_console_hook(
  self : Runtime,
  hook : (ConsoleLevel, String) -> Unit,
) -> Unit raise HermesError {
  let id = alloc_console_hook(hook)
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_set_console_hook(
    self.0,
    id,
    fn(i, lv, p, n) { invoke_console_hook(i, lv, p, n) },
    fn(i) { drop_console_hook(i) },
  )
  check_status(self.0, rc)
}

///|
/// Thread-safe, cross-Runtime structured-clone payload (`facebook::jsi::Serialized`).
/// - When created without `transfer`, can be deserialized **multiple times** across any
///   number of `Runtime`s / threads!
/// - When created with non-empty `transfer` (e.g. `ArrayBuffer`s), detaches those buffers
///   from the source `Runtime` zero-copy and transfers ownership once into the target `Runtime`!
struct SerializedValue(SerializedBox)

///|
pub fn Runtime::serialize(
  self : Runtime,
  value : Value,
  transfer~ : ArrayView[Value] = [],
) -> SerializedValue raise HermesError {
  let n = transfer.length()
  let tr_boxes : FixedArray[ValueBox] = if n == 0 {
    []
  } else {
    FixedArray::makei(n, fn(i) { transfer[i].box })
  }
  defer keep_alive_rt(self.0)
  defer keep_alive_val(value.box)
  defer keep_alive_vals(tr_boxes)
  let sbox = mbt_hermes_val_serialize(self.0, value.box, tr_boxes, n)
  check_status(self.0, mbt_hermes_last_status(self.0))
  SerializedValue(sbox)
}

///|
pub fn Runtime::deserialize(
  self : Runtime,
  data : SerializedValue,
) -> Value raise HermesError {
  defer keep_alive_rt(self.0)
  defer keep_alive_ser(data.0)
  let vbox = mbt_hermes_val_deserialize(self.0, data.0)
  check_status(self.0, mbt_hermes_last_status(self.0))
  { rt: self.0, box: vbox, }
}

///|
/// Read structured Hermes heap & GC counters (`include_expensive = true` also walks native `malloc` size estimates).
pub fn Runtime::heap_info(
  self : Runtime,
  include_expensive~ : Bool = false,
) -> HeapInfo raise HermesError {
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_heap_info(self.0, if include_expensive { 1 } else { 0 })
  check_status(self.0, rc)
  {
    allocated_bytes: mbt_hermes_tls_u64_at(0),
    heap_size_bytes: mbt_hermes_tls_u64_at(1),
    total_allocated_bytes: mbt_hermes_tls_u64_at(2),
    peak_allocated_bytes: mbt_hermes_tls_u64_at(3),
    peak_live_after_gc_bytes: mbt_hermes_tls_u64_at(4),
    external_bytes: mbt_hermes_tls_u64_at(5),
    malloc_size_estimate: mbt_hermes_tls_u64_at(6),
    num_collections: mbt_hermes_tls_u64_at(7),
  }
}

///|
/// Return all Hermes `getHeapInfo` counters (including generation pause metrics) serialized as a JSON object string.
pub fn Runtime::heap_info_json(
  self : Runtime,
  include_expensive~ : Bool = false,
) -> String raise HermesError {
  defer keep_alive_rt(self.0)
  let raw = mbt_hermes_heap_info_json(
    self.0,
    if include_expensive {
      1
    } else {
      0
    },
  )
  check_status(self.0, mbt_hermes_last_status(self.0))
  @utf8.decode_lossy(raw[:])
}

///|
/// Write a Chrome DevTools `.heapsnapshot` file directly to disk (requires `-dbg` memory-instrumented slice).
pub fn Runtime::create_heap_snapshot_file(
  self : Runtime,
  path : String,
  capture_numeric~ : Bool = false,
) -> Unit raise HermesError {
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_heap_snapshot_file(
    self.0,
    @utf8.encode(path),
    if capture_numeric {
      1
    } else {
      0
    },
  )
  check_status(self.0, rc)
}

///|
/// Capture a Chrome DevTools `.heapsnapshot` JSON string in memory (requires `-dbg` memory-instrumented slice).
pub fn Runtime::create_heap_snapshot(
  self : Runtime,
  capture_numeric~ : Bool = false,
) -> String raise HermesError {
  defer keep_alive_rt(self.0)
  let raw = mbt_hermes_heap_snapshot_bytes(
    self.0,
    if capture_numeric {
      1
    } else {
      0
    },
  )
  check_status(self.0, mbt_hermes_last_status(self.0))
  @utf8.decode_lossy(raw[:])
}

///|
/// Start Hermes's statistical CPU Sampling Profiler on this runtime (works in release & JIT builds!).
pub fn Runtime::enable_sampling_profiler(
  self : Runtime,
  mean_hz~ : Double = 100.0,
) -> Unit raise HermesError {
  defer keep_alive_rt(self.0)
  let rc = mbt_hermes_sampling_profiler_enable(self.0, mean_hz)
  check_status(self.0, rc)
}

///|
/// Stop the statistical CPU Sampling Profiler and return a Chrome DevTools `Profiler.Profile` (`.cpuprofile`) JSON string.
pub fn Runtime::disable_sampling_profiler_and_dump(
  self : Runtime,
) -> String raise HermesError {
  defer keep_alive_rt(self.0)
  let raw = mbt_hermes_sampling_profiler_disable_and_dump(self.0)
  check_status(self.0, mbt_hermes_last_status(self.0))
  @utf8.decode_lossy(raw[:])
}

///|
priv struct CdpBridgeState {
  mut on_message : ((String) -> Unit)?
  mut queue_enabled : Bool
  outbound_buf : Array[String]
  mut outbound_head : Int32
  mut auto_hbc_source_map : Bool
  source_map_urls : Map[String, String]
}

///|
let cdp_bridge_slots : Array[CdpBridgeState?] = []

///|
let free_cdp_msg_ids : Array[Int32] = []

///|
fn alloc_cdp_bridge_slot(st : CdpBridgeState) -> Int32 {
  match free_cdp_msg_ids.pop() {
    Some(id) => {
      cdp_bridge_slots[id] = Some(st)
      id
    }
    Option::None => {
      let id = cdp_bridge_slots.length()
      cdp_bridge_slots.push(Some(st))
      id
    }
  }
}

///|
fn cdp_escape_json_str(s : String) -> String {
  let sb = StringBuilder()
  let mut run_start = 0
  let n = s.length()
  let hex = "0123456789abcdef"
  for i in 0..<n {
    let c = s[i].to_int()
    if c == 0x22 || c == 0x5C || c < 0x20 {
      if i > run_start {
        sb.write_view(s[run_start:i])
      }
      if c == 0x22 {
        sb.write_string("\\\"")
      } else if c == 0x5C {
        sb.write_string("\\\\")
      } else if c == 0x08 {
        sb.write_string("\\b")
      } else if c == 0x0C {
        sb.write_string("\\f")
      } else if c == 0x0A {
        sb.write_string("\\n")
      } else if c == 0x0D {
        sb.write_string("\\r")
      } else if c == 0x09 {
        sb.write_string("\\t")
      } else {
        let hi = (c >> 4) & 0xF
        let lo = c & 0xF
        sb.write_string("\\u00")
        sb.write_view(hex[hi:hi + 1])
        sb.write_view(hex[lo:lo + 1])
      }
      run_start = i + 1
    }
  }
  if n > run_start {
    sb.write_view(s[run_start:n])
  }
  sb.to_string()
}

///|
fn cdp_extract_script_parsed_url(json : String) -> String? {
  let marker = "\"url\":\""
  guard json.find(marker) is Some(idx) else { return Option::None }
  let rest = json[idx + marker.length():].to_owned()
  let rbytes = @utf8.encode(rest)
  let n = rbytes.length()
  let sb = StringBuilder()
  let mut i = 0
  let mut run_start = 0
  while i < n {
    let b = rbytes[i].to_int()
    if b == 0x22 {
      if i > run_start {
        sb.write_string(@utf8.decode_lossy(rbytes[run_start:i]))
      }
      return Some(sb.to_string())
    }
    if b == 0x5C && i + 1 < n {
      if i > run_start {
        sb.write_string(@utf8.decode_lossy(rbytes[run_start:i]))
      }
      let esc = rbytes[i + 1].to_int()
      match esc {
        0x22 => sb.write_char('"')
        0x5C => sb.write_char('\\')
        0x2F => sb.write_char('/')
        _ => sb.write_string(@utf8.decode_lossy(rbytes[i:i + 2]))
      }
      i += 2
      run_start = i
      continue
    }
    i += 1
  }
  Option::None
}

///|
fn cdp_resolve_source_map_url(
  st : CdpBridgeState,
  script_url : String,
) -> String? {
  if script_url == "" {
    return Option::None
  }
  if st.source_map_urls.get(script_url) is Some(exact) {
    if exact != "" {
      return Some(exact)
    }
  }
  let base_no_query = match script_url.find("?") {
    Some(qi) => script_url[:qi].to_owned()
    Option::None =>
      match script_url.find("#") {
        Some(hi) => script_url[:hi].to_owned()
        Option::None => script_url
      }
  }
  if base_no_query != script_url {
    if st.source_map_urls.get(base_no_query) is Some(m) && m != "" {
      return Some(m)
    }
  }
  for k, v in st.source_map_urls {
    if v != "" &&
      !k.contains("/") &&
      (base_no_query == k || base_no_query.has_suffix("/" + k)) {
      return Some(v)
    }
  }
  if st.auto_hbc_source_map && base_no_query.has_suffix(".hbc") {
    let suffix = script_url[base_no_query.length():].to_owned()
    return Some("\{base_no_query}.map\{suffix}")
  }
  Option::None
}

///|
fn cdp_maybe_inject_source_map_url(
  st : CdpBridgeState,
  json : String,
) -> String {
  if !json.contains("\"Debugger.scriptParsed\"") ||
    json.contains("\"sourceMapURL\":") {
    return json
  }
  guard cdp_extract_script_parsed_url(json) is Some(script_url) else {
    return json
  }
  guard cdp_resolve_source_map_url(st, script_url) is Some(map_url) else {
    return json
  }
  let params_marker = "\"params\":{"
  guard json.find(params_marker) is Some(pidx) else { return json }
  let insert_at = pidx + params_marker.length()
  let prefix = json[:insert_at].to_owned()
  let suffix = json[insert_at:].to_owned()
  let escaped = cdp_escape_json_str(map_url)
  "\{prefix}\"sourceMapURL\":\"\{escaped}\",\{suffix}"
}

///|
fn invoke_cdp_msg_hook(id : Int32, ptr : UInt64, len : Int32) -> Unit {
  if id >= 0 && id < cdp_bridge_slots.length() {
    if cdp_bridge_slots[id] is Some(st) {
      let json_bytes = mbt_hermes_bytes_from_raw(ptr, len)
      let raw_json = @utf8.decode_lossy(json_bytes[:])
      let final_json = cdp_maybe_inject_source_map_url(st, raw_json)
      if st.queue_enabled {
        st.outbound_buf.push(final_json)
      }
      if st.on_message is Some(f) {
        f(final_json)
      }
    }
  }
}

///|
fn drop_cdp_msg_hook(id : Int32) -> Unit {
  if id >= 0 && id < cdp_bridge_slots.length() {
    if cdp_bridge_slots[id] is Some(_) {
      cdp_bridge_slots[id] = Option::None
      free_cdp_msg_ids.push(id)
    }
  }
}

///|
/// Serializable CDP session state (`facebook::hermes::cdp::State`) preserving breakpoints
/// and enabled domains across hot-reload `Runtime` recreation.
struct CdpState(CdpStateBox)

///|
/// Zero-socket, Folly-free in-memory Chrome DevTools Protocol (`CDPAgent`) session
/// supporting the standard `Runtime`, `Debugger`, `Profiler`, and `HeapProfiler` domains,
/// non-blocking outbound WebSocket polling (`poll_outbound` / `drain_outbound`), and
/// automatic `.hbc.map` `sourceMapURL` association on `Debugger.scriptParsed`.
///
/// Requires linking a `-dbg` slice (`HERMES_DEBUGGER=1`); raises `HermesError::Unsupported`
/// on release slices.
pub struct CdpSession {
  priv rt : RuntimeBox
  priv box : CdpBox
  priv bridge : CdpBridgeState
}

///|
fn create_cdp_session_internal(
  rt : Runtime,
  on_message : ((String) -> Unit)?,
  queue_enabled : Bool,
  context_id : Int32,
  state : CdpState?,
  auto_enable_domains : Bool,
  auto_hbc_source_map : Bool,
  source_map_urls : Map[String, String],
) -> CdpSession raise HermesError {
  let bridge : CdpBridgeState = {
    on_message,
    queue_enabled,
    outbound_buf: [],
    outbound_head: 0,
    auto_hbc_source_map,
    source_map_urls: source_map_urls.copy(),
  }
  let cb_id = alloc_cdp_bridge_slot(bridge)
  let (st_box, has_st) = match state {
    Some(s) => (s.0, 1)
    Option::None => (mbt_hermes_cdp_state_null_box(), 0)
  }
  defer keep_alive_rt(rt.0)
  defer keep_alive_cdp_state(st_box)
  let cbox = mbt_hermes_cdp_new(
    rt.0,
    context_id,
    st_box,
    has_st,
    cb_id,
    fn(id, ptr, len) { invoke_cdp_msg_hook(id, ptr, len) },
    fn(id) { drop_cdp_msg_hook(id) },
  )
  check_status(rt.0, mbt_hermes_last_status(rt.0))
  let sess : CdpSession = { rt: rt.0, box: cbox, bridge, }
  if auto_enable_domains {
    sess.enable_runtime_domain()
    sess.enable_debugger_domain()
    ignore(sess.service_tasks())
  }
  sess
}

///|
/// Attach an in-memory `CDPAgent` to `rt`. Outbound CDP JSON responses and events are
/// delivered to `on_message` (and automatically associate `<url>.hbc.map` on `.hbc` scripts).
/// Automatically triggers both `rt`'s wakeup hook (idle loop) and
/// `AsyncDebuggerAPI::triggerInterrupt_TS` (when paused inside a breakpoint!).
pub fn CdpSession::new(
  rt : Runtime,
  on_message : (String) -> Unit,
  context_id~ : Int32 = 1,
  state? : CdpState,
  auto_enable_domains~ : Bool = true,
) -> CdpSession raise HermesError {
  create_cdp_session_internal(
    rt,
    Some(on_message),
    false,
    context_id,
    state,
    auto_enable_domains,
    true,
    {},
  )
}

///|
/// Create a WebSocket-friendly `CdpSession` with built-in non-blocking outbound buffering
/// (`poll_outbound` / `drain_outbound`), optional push `on_message`, and pre-populated
/// `source_map_urls` applied immediately during initial `Debugger.scriptParsed` emission.
pub fn CdpSession::new_buffered(
  rt : Runtime,
  on_message? : (String) -> Unit,
  context_id~ : Int32 = 1,
  state? : CdpState,
  auto_enable_domains~ : Bool = true,
  auto_hbc_source_map~ : Bool = true,
  source_map_urls~ : Map[String, String] = {},
) -> CdpSession raise HermesError {
  create_cdp_session_internal(
    rt, on_message, true, context_id, state, auto_enable_domains, auto_hbc_source_map,
    source_map_urls,
  )
}

///|
/// Feed a UTF-8 RFC-8259 CDP command JSON object (e.g. `{"id":1,"method":"Runtime.evaluate",...}`)
/// into the agent. Safe to call from any thread!
pub fn CdpSession::handle_command(
  self : CdpSession,
  json : String,
) -> Unit raise HermesError {
  defer keep_alive_cdp(self.box)
  let rc = mbt_hermes_cdp_handle_command(self.box, @utf8.encode(json))
  if rc != 0 {
    raise status_to_error(rc, "CDP handle_command failed")
  }
}

///|
pub fn CdpSession::enable_runtime_domain(
  self : CdpSession,
) -> Unit raise HermesError {
  defer keep_alive_cdp(self.box)
  let rc = mbt_hermes_cdp_enable_runtime(self.box)
  if rc != 0 {
    raise status_to_error(rc, "CDP enable_runtime_domain failed")
  }
}

///|
pub fn CdpSession::enable_debugger_domain(
  self : CdpSession,
) -> Unit raise HermesError {
  defer keep_alive_cdp(self.box)
  let rc = mbt_hermes_cdp_enable_debugger(self.box)
  if rc != 0 {
    raise status_to_error(rc, "CDP enable_debugger_domain failed")
  }
}

///|
/// Drain queued CDP runtime tasks on the owner thread (`Runtime::drain_platform_tasks`
/// and `HostSession::Session::tick` also service this automatically).
pub fn CdpSession::service_tasks(self : CdpSession) -> Int32 raise HermesError {
  defer keep_alive_cdp(self.box)
  let ran = mbt_hermes_cdp_service_tasks(self.rt, self.box)
  check_status(self.rt, mbt_hermes_last_status(self.rt))
  ran
}

///|
/// Extract persistent `CdpState` (active breakpoints & domain settings) before hot-reloading a `Runtime`.
pub fn CdpSession::extract_state(
  self : CdpSession,
) -> CdpState raise HermesError {
  defer keep_alive_cdp(self.box)
  let sbox = mbt_hermes_cdp_extract_state(self.rt, self.box)
  let st = mbt_hermes_last_status(self.rt)
  if st != 0 {
    raise status_to_error(st, "CDP extract_state failed")
  }
  CdpState(sbox)
}

///|
pub fn CdpSession::is_closed(self : CdpSession) -> Bool {
  defer keep_alive_cdp(self.box)
  mbt_hermes_cdp_is_closed(self.box) != 0
}

///|
/// Feed a UTF-8 `BytesView` RFC-8259 CDP JSON-RPC command directly from a WebSocket frame
/// without intermediate `String` decoding. Safe to call from any thread!
pub fn CdpSession::handle_command_utf8(
  self : CdpSession,
  json_utf8 : BytesView,
) -> Unit raise HermesError {
  let data = json_utf8.data()
  defer keep_alive_cdp(self.box)
  defer keep_alive_bytes(data)
  let rc = mbt_hermes_cdp_handle_command_slice(
    self.box,
    data,
    json_utf8.start_offset(),
    json_utf8.length(),
  )
  if rc != 0 {
    raise status_to_error(rc, "CDP handle_command_utf8 failed")
  }
}

///|
/// Enable or disable internal FIFO queueing of outbound CDP JSON messages for `poll_outbound` / `drain_outbound`.
pub fn CdpSession::enable_outbound_queue(
  self : CdpSession,
  enabled~ : Bool = true,
) -> Unit {
  self.bridge.queue_enabled = enabled
  if !enabled {
    self.bridge.outbound_buf.clear()
    self.bridge.outbound_head = 0
  }
}

///|
/// Update or detach the push callback invoked when `CDPAgent` emits an outbound JSON frame.
pub fn CdpSession::set_message_handler(
  self : CdpSession,
  on_message : ((String) -> Unit)?,
) -> Unit {
  self.bridge.on_message = on_message
}

///|
/// Number of buffered outbound CDP JSON frames waiting to be consumed via `poll_outbound` / `drain_outbound`.
pub fn CdpSession::pending_outbound_count(self : CdpSession) -> Int32 {
  let n = self.bridge.outbound_buf.length() - self.bridge.outbound_head
  if n > 0 {
    n
  } else {
    0
  }
}

///|
/// Non-blocking pop of the next outbound CDP JSON response/event frame (`None` when empty).
pub fn CdpSession::poll_outbound(self : CdpSession) -> String? {
  if self.bridge.outbound_head >= self.bridge.outbound_buf.length() {
    self.bridge.outbound_buf.clear()
    self.bridge.outbound_head = 0
    return Option::None
  }
  let msg = self.bridge.outbound_buf[self.bridge.outbound_head]
  self.bridge.outbound_head += 1
  if self.bridge.outbound_head >= self.bridge.outbound_buf.length() {
    self.bridge.outbound_buf.clear()
    self.bridge.outbound_head = 0
  } else if self.bridge.outbound_head >= 64 &&
    self.bridge.outbound_head * 2 >= self.bridge.outbound_buf.length() {
    let remaining : Array[String] = []
    for i in self.bridge.outbound_head..<self.bridge.outbound_buf.length() {
      remaining.push(self.bridge.outbound_buf[i])
    }
    self.bridge.outbound_buf.clear()
    for m in remaining {
      self.bridge.outbound_buf.push(m)
    }
    self.bridge.outbound_head = 0
  }
  Some(msg)
}

///|
/// Non-blocking drain of all buffered outbound CDP JSON frames in FIFO order.
pub fn CdpSession::drain_outbound(self : CdpSession) -> Array[String] {
  let len = self.bridge.outbound_buf.length()
  let head = self.bridge.outbound_head
  if head >= len {
    self.bridge.outbound_buf.clear()
    self.bridge.outbound_head = 0
    return []
  }
  let out : Array[String] = []
  for i in head..<len {
    out.push(self.bridge.outbound_buf[i])
  }
  self.bridge.outbound_buf.clear()
  self.bridge.outbound_head = 0
  out
}

///|
/// Associate an explicit `sourceMapURL` with `script_url` (exact URL or bare filename like `"app.hbc"`)
/// so outbound `Debugger.scriptParsed` events automatically advertise `"sourceMapURL"` to DevTools.
pub fn CdpSession::register_source_map_url(
  self : CdpSession,
  script_url : String,
  source_map_url : String,
) -> Unit {
  self.bridge.source_map_urls.set(script_url, source_map_url)
}

///|
pub fn CdpSession::source_map_urls(self : CdpSession) -> Map[String, String] {
  self.bridge.source_map_urls.copy()
}

///|
/// Toggle automatic `<url>.hbc.map` injection on `Debugger.scriptParsed` events for `.hbc` scripts
/// that do not embed an explicit `sourceMappingURL` (enabled by default).
pub fn CdpSession::set_auto_hbc_source_map(
  self : CdpSession,
  enabled : Bool,
) -> Unit {
  self.bridge.auto_hbc_source_map = enabled
}

///|
pub fn CdpSession::auto_hbc_source_map(self : CdpSession) -> Bool {
  self.bridge.auto_hbc_source_map
}

///|
/// Copy `source_map_urls`, `auto_hbc_source_map`, `queue_enabled`, and optionally any unread
/// outbound messages from `prev` into `self` (used during hot-reload `CdpSession` handoff).
pub fn CdpSession::copy_bridge_config_from(
  self : CdpSession,
  prev : CdpSession,
  preserve_queued_outbound~ : Bool = true,
) -> Unit {
  self.bridge.auto_hbc_source_map = prev.bridge.auto_hbc_source_map
  for k, v in prev.bridge.source_map_urls {
    if !self.bridge.source_map_urls.contains(k) {
      self.bridge.source_map_urls.set(k, v)
    }
  }
  if prev.bridge.queue_enabled {
    self.bridge.queue_enabled = true
  }
  if preserve_queued_outbound && prev.pending_outbound_count() > 0 {
    let earlier = prev.drain_outbound()
    let newer = self.drain_outbound()
    for m in earlier {
      self.bridge.outbound_buf.push(m)
    }
    for m in newer {
      self.bridge.outbound_buf.push(m)
    }
    self.bridge.outbound_head = 0
  }
}

///|
/// Re-prepend unread `earlier` outbound frames ahead of `newer` frames in FIFO order.
pub fn CdpSession::prepend_outbound(
  self : CdpSession,
  earlier : ArrayView[String],
) -> Unit {
  if earlier.length() == 0 {
    return
  }
  self.bridge.queue_enabled = true
  let newer = self.drain_outbound()
  for m in earlier {
    self.bridge.outbound_buf.push(m)
  }
  for m in newer {
    self.bridge.outbound_buf.push(m)
  }
  self.bridge.outbound_head = 0
}

///|
pub fn CdpSession::close(self : CdpSession) -> Unit {
  mbt_hermes_cdp_close(self.box)
  keep_alive_cdp(self.box)
}
