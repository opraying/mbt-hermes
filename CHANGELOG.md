# Changelog

## [0.2.4] - 2026-12-12

_Changes since `66436770713c0c362371891df3e5c96c49f3fc20`_

### Bug Fixes

- fix(package): ship only packages and standard docs (#2) (`9f60054`)

## [0.2.3] - 2026-12-12

_Changes since `a1f15d10b4fae43f8cfeaaaddc7e79fe66193ae1`_

### Performance & Refactors

- refactor(prebuild): port prebuild hook to MoonBit (.mbtx), drop the node dependency (`bfac16b`)

## [0.2.2] - 2026-12-12

_Milestone m0: pin-update, unpublished._

All notable changes to this project are documented here. The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

## 0.2.2

- `HermesRuntime` builds with MSVC and clang-cl without compiler-rt builtins: the
  x86_64 AVX gate on `enable_jit` uses CPUID + `GetEnabledXStateFeatures` under
  `_MSC_VER` instead of `__builtin_cpu_supports` (whose `__cpu_model` lives in
  `libclang_rt.builtins`, absent from the MSVC link line).

## 0.2.1

- `HostSession.encode_host_ret` is public, so embedders that install raw `CallContext`
  callbacks reuse the same `HostRet` → JS encoding.

## 0.2.0

- **Breaking:** `HostSession.HostArg` / `HostRet` are now re-exports of the engine-neutral
  `opraying/host-value` model (`HostValue`). `HostRet::Numbers` carries `Array[Double]`
  (was `FixedArray[Double]`). `HostError` / `HostErrorCode` are re-exported as well.

## 0.1.12

- Version currently recorded in `moon.mod`. Earlier changes are in the git history.



