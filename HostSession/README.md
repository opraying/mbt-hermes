# `opraying/hermes/HostSession`

Multi-platform Two-Tier Runner coordinator unifying:

1. **Dual-Track `GuestPayload` (`Session::boot_guest`)**:
   - **Tier 1 Zero-Compiler `.hbc` & `.jsbundle` Runners**: `Bytecode`, `BytecodeView` (zero-copy `BytesView` slice), `FileMmap` (`NSBundle`), `FileSliceMmap`, `FdSliceMmap` (Android APK STORED `AAsset_openFileDescriptor64`), `ForeignPtr` (`AAsset_getBuffer`), `Trailer` (16KB-aligned `HOLTHBC1` single-file PE/ELF/Mach-O tail bundle), `Source`, and `Utf8Source` (zero-copy `BytesView` JS/TS).
   - **Tier 2 Static Hermes AOT (`--aot`)**: `StaticUnit(creator_ptr~)` (`shermes -emit-c` `SHUnitCreator`) for native machine-code execution on JIT-less `iOS`, `visionOS`, and `watchOS`.
2. **Typed MoonBit Capabilities & Retryable Teardown (`Session::install_cap`, `install_integers`, `try_close`)**:
   - `OutputArgs` (`outputs[op]` skip-decode + in-place `Uint8Array` writes), strict zero-coercion `HostArg` admission, transactional `Setup` -> `Live` / `Revoked` + `rollback`, fallible pre-close gate (`set_before_close` + `try_close` cancelling teardown on `Err` for retry), and deferred reentrant `close()`.
3. **Unified Node-API (`N-API v10`) Plugin Pipeline**:
   - `Session::register_napi_addon(name, path)` (Tier 1 lazy `dlopen`/`LoadLibraryW` of `.node` plugins written in **MoonBit + `NapiAddon`**, **Rust `napi-rs`**, or C/C++) and `Session::register_napi_module(name, init_fn_addr)` (Tier 2 static registration) behind one guest `requireNativeModule(name)`.
4. **Deterministic Turn, Lock-Order & `GuestCalls` Frame Orchestration (`Session::tick` & `Session::frame`)**:
   - `Session::stage_frame` + `Session::frame` (`frame(b, a, touches_u32[..8], hits_i32[..8])` -> `__holtResizeViewport` -> `__holtWheel` -> `tick()`), `has_function`, `call_json`, and `tick()` (`queued_tasks` -> `drain_microtasks` -> `flush_hook`).
