/*
 * Header-only no-op shim for `HERMES_IS_ANDROID=OFF` NDK builds.
 *
 * Upstream `API/hermes/hermes.cpp` guards `#include <fbjni/fbjni.h>` with
 * `#ifdef __ANDROID__` rather than `#ifdef HERMES_IS_ANDROID`, solely to
 * instantiate `const facebook::jni::ThreadScope scope;` on the JSI finalizer
 * worker thread. Providing a trivial RAII `ThreadScope` eliminates the
 * `libfbjni.so` / `JavaVM` hard dependency on Android NDK builds while keeping
 * upstream Hermes untouched.
 */
#ifndef MBT_HERMES_ANDROID_NOFBJNI_H
#define MBT_HERMES_ANDROID_NOFBJNI_H

namespace facebook {
namespace jni {
struct ThreadScope {
  ThreadScope() noexcept = default;
  ~ThreadScope() noexcept = default;
};
} // namespace jni
} // namespace facebook

#endif
