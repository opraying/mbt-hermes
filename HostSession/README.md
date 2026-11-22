# `opraying/hermes/HostSession`

Multi-platform Two-Tier Runner coordinator unifying:

1. **Dual-Track `GuestPayload` (`Session::boot_guest`)**:
   - **Tier 1 Zero-Compiler `.hbc` Runners**: `FileMmap` (`NSBundle`), `FileSliceMmap`, `FdSliceMmap` (Android APK STORED `AAsset_openFileDescriptor64`), `ForeignPtr` (`AAsset_getBuffer`), and `Trailer` (`HOLTHBC1` single-file PE/ELF/Mach-O tail bundle).
   - **Tier 2 Static Hermes AOT (`--aot`)**: `StaticUnit(creator_ptr~)` (`shermes -emit-c` `SHUnitCreator`) for native machine-code execution on JIT-less `iOS`, `visionOS`, and `watchOS`.
2. **Typed MoonBit Capabilities (`Session::install_cap` & `Session::install_integers`)**:
   - `OutputArgs` (`outputs[op]` skip-decode + in-place `Uint8Array` writes), strict zero-coercion `HostArg` admission, transactional `Setup` -> `Live` / `Revoked` + `rollback`, and deferred reentrant `close()`.
3. **Unified Node-API (`N-API v10`) Plugin Pipeline**:
   - `Session::register_napi_addon(name, path)` (Tier 1 lazy `dlopen` of `.node` plugins written in **MoonBit + `NapiAddon`**, **Rust `napi-rs`**, or C/C++) and `Session::register_napi_module(name, init_fn_addr)` (Tier 2 static registration) behind one guest `requireNativeModule(name)`.
4. **Deterministic Turn & Lock-Order Scheduling (`Session::tick`)**:
   - Drains `enqueue_task` callbacks -> drains Hermes Promise microtasks (`drain_microtasks`) -> commits native UI `MountBatch` (`set_flush_hook`) once per turn.
