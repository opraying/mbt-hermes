# `opraying/hermes/HostSession`

Multi-platform Two-Tier Runner & event-loop session coordinator unifying:

1. **Dual-Track `GuestPayload` (`Session::boot_guest`)**:
   - **Tier 1 Zero-Compiler `.hbc` & `.jsbundle` Runners**: `Bytecode`, `BytecodeView` (zero-copy `BytesView` slice), `FileMmap` (`NSBundle`), `FileSliceMmap`, `FdSliceMmap` (Android APK STORED `AAsset_openFileDescriptor64`), `ForeignPtr` (`AAsset_getBuffer`), `Trailer` (16KB-aligned single-file PE/ELF/Mach-O tail bundle), `Source`, and `Utf8Source` (zero-copy `BytesView` JS/TS).
   - **Tier 2 Static Hermes AOT (`--aot`)**: `StaticUnit(creator_ptr~)` (`shermes -emit-c` `SHUnitCreator`) for native machine-code execution on JIT-less `iOS`, `visionOS`, and `watchOS`.
2. **Typed MoonBit Capabilities & Retryable Teardown (`Session::install_cap`, `install_integers`, `try_close`)**:
   - Mounts onto `globalThis.<root_name>.<ns>` (default `root_name = "__host"`, customizable per host).
   - `OutputArgs` (`outputs[op]` skip-decode + in-place `Uint8Array` writes), strict zero-coercion `HostArg` admission (`arg_is_strict_value`), transactional `Setup` -> `Live` / `Revoked` + `rollback`, fallible pre-close gate (`set_before_close` + `try_close`), and deferred reentrant `close()`.
3. **Unified Node-API (`N-API v10`) Plugin Pipeline**:
   - `Session::register_napi_addon(name, path)` (Tier 1 lazy `dlopen`/`LoadLibraryW` of `.node` plugins written in **MoonBit + `NapiAddon`**, **Rust `napi-rs`**, or C/C++) and `Session::register_napi_module(name, init_fn_addr)` (Tier 2 static registration) behind one guest `requireNativeModule(name)`.
4. **Deterministic Turn & Async Platform Task Orchestration (`Session::tick`)**:
   - `Session::set_wakeup_hook` wires OS RunLoop wakeups to `Session::enqueue_task`, `Session::request_reload`, and background `napi_async_work` / `napi_threadsafe_function` / `CdpSession` tasks, while `Session::tick()` drains `queued_tasks` + `drain_platform_tasks()` -> `drain_microtasks()` -> `flush_hook()` and `has_function` / `call_json` invoke guest entrypoints cleanly.
5. **Transactional Engine Restart / LiveReload & Dev HMR Toolkit**:
   - **In-Place Transactional Reload (`Session::reload`, `request_reload`, `reload_with_cdp`)**: Builds and boots the candidate `Runtime` (replaying all `CapService`s, `install_integers`, N-API modules, and optional `preserve_globals` JSON state) *before* tearing down the current VM — so broken dev saves leave the running guest unharmed! `generation()` + `enqueue_for_generation()` fence out stale async callbacks, `on_before_reload` cleans up host view/GPU state, `active_call_depth()` blocks unsafe synchronous self-reload while `request_reload()` schedules safe turn-boundary reloads from inside JS callbacks, and `reload_with_cdp` migrates `CdpState` breakpoints seamlessly across reloads.
   - **In-Place Dev HMR (`Session::eval_hmr_patch`, `eval_hmr_source_map`, `install_cap(replace=true)`, `evict_napi_module`, `clear_queued_tasks`, `clear_timers`) & Scoped Module Factories (`Runtime::compile_module_function`)**: Evaluates pure-JS/TS `(module, exports, require, hot)` factories (1:1 line-preserving, non-persistent GC-reclaimable) or ephemeral HMR bytecode deltas, maps edited `.ts`/`.tsx` stacks via v3 SourceMaps, clears active JS timers, and hot-updates host capabilities or versioned `.node` addons without restarting the VM.
