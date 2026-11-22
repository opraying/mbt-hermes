///|
/// Hermes VM configuration options.
///
/// On platforms compiled without baseline JIT (`ios`, `visionos`, `watchos`),
/// `enable_jit = true` is safely ignored by the VM.
#derive(Eq, Debug)
pub(all) struct Config {
  enable_jit : Bool
  jit_threshold : UInt
  enable_async_generators : Bool
  enable_microtask_queue : Bool
  enable_block_scoping : Bool
  init_heap_bytes : UInt64
  max_heap_bytes : UInt64
  jit_memory_limit_bytes : UInt64
}

///|
pub extend Config with Eq::{equal, not_equal}

///|
pub extend Config with @debug.Debug::{to_repr}

///|
pub impl Show for Config with output(self, logger) {
  logger.write_string(
    "Config(enable_jit=\{self.enable_jit}, jit_threshold=\{self.jit_threshold}, max_heap_bytes=\{self.max_heap_bytes})",
  )
}

///|
pub extend Config with Show::{output, to_string}

///|
/// Default production configuration (JIT enabled when compiled in, 32 MiB initial / 512 MiB max heap).
pub fn Config::default() -> Config {
  {
    enable_jit: true,
    jit_threshold: 32U,
    enable_async_generators: true,
    enable_microtask_queue: true,
    enable_block_scoping: true,
    init_heap_bytes: 33554432UL,
    max_heap_bytes: 536870912UL,
    jit_memory_limit_bytes: 33554432UL,
  }
}

///|
/// Compact memory profile suitable for constrained devices such as Apple watchOS (4 MiB initial / 48 MiB max heap, JIT off).
pub fn Config::watchos() -> Config {
  {
    enable_jit: false,
    jit_threshold: 0U,
    enable_async_generators: true,
    enable_microtask_queue: true,
    enable_block_scoping: true,
    init_heap_bytes: 4194304UL,
    max_heap_bytes: 50331648UL,
    jit_memory_limit_bytes: 0UL,
  }
}

///|
/// Owned Hermes JavaScript / TypeScript / HBC / Static-Hermes VM instance.
///
/// Managed by MoonBit Perceus RC via `moonbit_make_external_object`, with
/// deterministic `Runtime::close()` for immediate VM teardown.
pub struct Runtime {
  priv box : RuntimeBox
}

///|
/// Precompiled Hermes Bytecode (`.hbc`) buffer with atomic reference counting
/// so multiple `eval_bytecode` runs share the buffer zero-copy.
pub struct Bytecode {
  priv box : HbcBox
}

///|
/// Return the pure-C99 ABI version of the linked `hermes-kit`.
pub fn abi_version() -> UInt {
  mbt_hermes_abi_version()
}

///|
/// Return the plain-C11 `_Static_assert` struct probe size (`sizeof(hk_config) == 48`).
pub fn c_abi_probe_size() -> Int {
  mbt_hermes_c_abi_probe_size()
}

///|
/// Return the Hermes Bytecode (`.hbc`) format version supported by this kit.
pub fn hbc_bytecode_version() -> UInt {
  mbt_hermes_hbc_version()
}

///|
/// Return `true` if baseline native JIT (`arm64` / `x86_64` SysV) is compiled into the linked kit.
pub fn is_jit_available() -> Bool {
  mbt_hermes_jit_compiled_in() != 0
}

///|
fn check_status(rt : RuntimeBox, rc : Int) -> Unit raise HermesError {
  if rc != 0 {
    let code = if mbt_hermes_last_error_code(rt) != 0 {
      mbt_hermes_last_error_code(rt)
    } else {
      rc
    }
    let msg = mbt_hermes_last_error_string(rt)
    keep_alive_rt(rt)
    raise status_to_error(code, if msg == "" { "Hermes status \{rc}" } else { msg })
  }
}

///|
fn eval_flags(typescript : Bool, strict : Bool, optimize : Bool, async_break : Bool) -> UInt {
  let mut f = 0U
  if typescript {
    f = f | 1U
  }
  if strict {
    f = f | 2U
  }
  if optimize {
    f = f | 4U
  }
  if async_break {
    f = f | 8U
  }
  f
}

///|
/// Create a new isolated Hermes VM + Node-API v10 environment on the calling thread.
pub fn Runtime::new(config? : Config = Config::default()) -> Runtime raise HermesError {
  let box = mbt_hermes_runtime_new(
    if config.enable_jit { 1 } else { 0 },
    config.jit_threshold,
    if config.enable_async_generators { 1 } else { 0 },
    if config.enable_microtask_queue { 1 } else { 0 },
    if config.enable_block_scoping { 1 } else { 0 },
    config.init_heap_bytes,
    config.max_heap_bytes,
    config.jit_memory_limit_bytes,
  )
  if mbt_hermes_runtime_valid(box) == 0 {
    raise OutOfMemory(message="failed to initialize Hermes runtime")
  }
  { box, }
}

///|
/// Deterministically destroy the Hermes VM and invalidate all live `Value` handles.
/// Safe to call multiple times (idempotent).
pub fn Runtime::close(self : Runtime) -> Unit {
  mbt_hermes_runtime_close(self.box)
  keep_alive_rt(self.box)
}

///|
pub fn Runtime::is_closed(self : Runtime) -> Bool {
  let closed = mbt_hermes_runtime_is_closed(self.box) != 0
  keep_alive_rt(self.box)
  closed
}

///|
/// Return the underlying Node-API `napi_env` pointer (`0UL` if closed) so
/// native C / Swift / JNI bridges can attach directly to this VM.
pub fn Runtime::raw_napi_env(self : Runtime) -> UInt64 {
  let p = mbt_hermes_raw_napi_env(self.box)
  keep_alive_rt(self.box)
  p
}

///|
/// Verify the caller is on the thread that created this `Runtime`.
pub fn Runtime::check_owner(self : Runtime) -> Unit raise HermesError {
  let rc = mbt_hermes_runtime_check_owner(self.box)
  if rc != 0 {
    raise status_to_error(rc, "Hermes runtime accessed from non-owner thread")
  }
  keep_alive_rt(self.box)
}

///|
/// Drain queued Promise microtasks. Pass `-1` (default) to drain until empty.
pub fn Runtime::drain_microtasks(self : Runtime, max_hint? : Int = -1) -> Unit raise HermesError {
  let rc = mbt_hermes_drain_microtasks(self.box, max_hint)
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Request a full synchronous garbage collection cycle inside the Hermes VM.
pub fn Runtime::collect_garbage(self : Runtime) -> Unit raise HermesError {
  let rc = mbt_hermes_collect_garbage(self.box)
  check_status(self.box, rc)
  keep_alive_rt(self.box)
}

///|
/// Register this runtime with Hermes's background execution time-limit watcher.
pub fn Runtime::watch_time_limit(self : Runtime, timeout_ms : UInt) -> Unit {
  mbt_hermes_watch_time_limit(self.box, timeout_ms)
  keep_alive_rt(self.box)
}

///|
pub fn Runtime::unwatch_time_limit(self : Runtime) -> Unit {
  mbt_hermes_unwatch_time_limit(self.box)
  keep_alive_rt(self.box)
}

///|
/// Thread-safe asynchronous execution interrupt trigger (`IHermes::asyncTriggerTimeout`).
pub fn Runtime::trigger_async_timeout(self : Runtime) -> Unit {
  mbt_hermes_trigger_async_timeout(self.box)
  keep_alive_rt(self.box)
}

///|
/// Number of currently live, un-released `Value` handles rooted in this `Runtime`.
pub fn Runtime::live_value_count(self : Runtime) -> UInt64 {
  let n = mbt_hermes_live_values(self.box)
  keep_alive_rt(self.box)
  n
}

///|
/// Compile JavaScript or TypeScript source into reusable `.hbc` Hermes Bytecode in-process.
pub fn Runtime::compile_bytecode(
  self : Runtime,
  source : String,
  source_url? : String = "<eval>",
  typescript? : Bool = false,
  strict? : Bool = false,
  optimize? : Bool = true,
  async_break? : Bool = false,
) -> Bytecode raise HermesError {
  let st : FixedArray[Int] = [0]
  let src_bytes = @utf8.encode(source)
  let url_bytes = @utf8.encode(source_url)
  let flags = eval_flags(typescript, strict, optimize, async_break)
  let hbc = mbt_hermes_compile_hbc(self.box, src_bytes, url_bytes, flags, st)
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { box: hbc }
}

///|
/// Wrap raw `.hbc` bytes (e.g. produced offline by `hermesc -emit-binary`) zero-copy as a `Bytecode` buffer.
pub fn Bytecode::from_bytes(bytes : Bytes) -> Bytecode {
  { box: mbt_hermes_hbc_from_bytes(bytes) }
}

///|
/// Wrap a `.hbc` `BytesView` slice (e.g. `AdmittedGuest::hbc()` inside a multi-section `.jsbundle`)
/// without slicing into a separate `Bytes` allocation. When `view.start_offset()` is 8-byte aligned,
/// `view.data()` is pinned zero-copy via Perceus RC until Hermes releases the bytecode buffer.
pub fn Bytecode::from_bytes_view(view : BytesView) -> Bytecode {
  {
    box: mbt_hermes_hbc_from_bytes_slice(
      view.data(),
      view.start_offset(),
      view.length(),
    ),
  }
}

///|
/// Copy the `.hbc` bytecode payload into a MoonBit `Bytes` buffer.
pub fn Bytecode::to_bytes(self : Bytecode) -> Bytes {
  mbt_hermes_hbc_to_bytes(self.box)
}

///|
/// Size in bytes of the `.hbc` bytecode payload.
pub fn Bytecode::byte_length(self : Bytecode) -> Int {
  mbt_hermes_hbc_size(self.box)
}

///|
/// Write the `.hbc` bytecode payload directly to a file path on disk.
pub fn Bytecode::save_to_file(self : Bytecode, path : String) -> Unit raise HermesError {
  let rc = mbt_hermes_write_file(@utf8.encode(path), self.to_bytes())
  if rc != 0 {
    raise InvalidArgument(message="failed to write bytecode file: \{path}")
  }
}

///|
/// Evaluate JavaScript or TypeScript source code directly (`typescript = true` strips TS types natively in Hermes).
pub fn Runtime::eval(
  self : Runtime,
  source : String,
  source_url? : String = "<eval>",
  typescript? : Bool = false,
  strict? : Bool = false,
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let src_bytes = @utf8.encode(source)
  let url_bytes = @utf8.encode(source_url)
  let flags = eval_flags(typescript, strict, false, false)
  let vbox = mbt_hermes_eval_utf8(self.box, src_bytes, url_bytes, flags, st)
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Evaluate a UTF-8 JavaScript or TypeScript `BytesView` slice directly (e.g. `AdmittedGuest::js()`)
/// with zero `Bytes` copy and zero UTF-8 -> UTF-16 `String` -> UTF-8 double transcoding.
pub fn Runtime::eval_utf8_bytes(
  self : Runtime,
  source_utf8 : BytesView,
  source_url? : String = "<eval>",
  typescript? : Bool = false,
  strict? : Bool = false,
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let url_bytes = @utf8.encode(source_url)
  let flags = eval_flags(typescript, strict, false, false)
  let vbox = mbt_hermes_eval_utf8_slice(
    self.box,
    source_utf8.data(),
    source_utf8.start_offset(),
    source_utf8.length(),
    url_bytes,
    flags,
    st,
  )
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Execute precompiled `.hbc` bytecode zero-copy without reparsing JS/TS source.
pub fn Runtime::eval_bytecode(
  self : Runtime,
  bytecode : Bytecode,
  source_url? : String = "<bytecode>",
  persistent? : Bool = true,
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let url_bytes = @utf8.encode(source_url)
  let vbox = mbt_hermes_eval_hbc(
    self.box,
    bytecode.box,
    url_bytes,
    if persistent { 1 } else { 0 },
    st,
  )
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Execute a `.hbc` `BytesView` slice (e.g. `AdmittedGuest::hbc()`) directly without
/// copying into an intermediate `Bytes` buffer.
pub fn Runtime::eval_bytecode_view(
  self : Runtime,
  view : BytesView,
  source_url? : String = "<bytecode>",
  persistent? : Bool = true,
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let url_bytes = @utf8.encode(source_url)
  let vbox = mbt_hermes_eval_hbc_bytes_slice(
    self.box,
    view.data(),
    view.start_offset(),
    view.length(),
    url_bytes,
    if persistent { 1 } else { 0 },
    st,
  )
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Memory-map (`mmap`) an `.hbc` file read-only and execute it zero-copy.
/// Useful on mobile (`ios`, `watchos`, `visionos`, `android`) so bytecode pages stay clean/pageable.
pub fn Runtime::eval_bytecode_file_mmap(
  self : Runtime,
  path : String,
  source_url? : String = "",
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let path_bytes = @utf8.encode(path)
  let actual_url = if source_url == "" { path } else { source_url }
  let url_bytes = @utf8.encode(actual_url)
  let vbox = mbt_hermes_eval_hbc_file_mmap(self.box, path_bytes, url_bytes, st)
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}

///|
/// Initialize and execute a Static Hermes (`shermes -emit-c`) AOT native unit (`SHUnitCreator` function pointer).
/// Provides native C execution speed on JIT-less platforms (`iOS`, `visionOS`, `watchOS`).
pub fn Runtime::eval_sh_unit_ptr(
  self : Runtime,
  creator_addr : UInt64,
) -> Value raise HermesError {
  let st : FixedArray[Int] = [0]
  let vbox = mbt_hermes_eval_sh_unit_ptr(self.box, creator_addr, st)
  check_status(self.box, st[0])
  keep_alive_rt(self.box)
  { rt: self.box, box: vbox }
}
