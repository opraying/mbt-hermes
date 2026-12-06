#include <moonbit.h>
#include <node_api.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <time.h>
#include <unistd.h>
#endif

MOONBIT_FFI_EXPORT int64_t mbt_bench_mono_ns(void) {
#if defined(_WIN32)
  static LARGE_INTEGER freq = {0};
  if (freq.QuadPart == 0) {
    QueryPerformanceFrequency(&freq);
  }
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  return (int64_t)((double)now.QuadPart * 1000000000.0 / (double)freq.QuadPart);
#elif defined(__APPLE__)
  return (int64_t)clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
#else
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (int64_t)ts.tv_sec * 1000000000LL + (int64_t)ts.tv_nsec;
#endif
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_bench_temp_dir(void) {
  const char *d = NULL;
#if defined(_WIN32)
  d = getenv("TEMP");
  if (!d || !d[0]) d = getenv("TMP");
  if (!d || !d[0]) d = ".";
#else
  d = getenv("TMPDIR");
  if (!d || !d[0]) d = "/tmp";
#endif
  size_t n = 0;
  while (d[n]) n++;
  while (n > 1 && (d[n - 1] == '/' || d[n - 1] == '\\')) n--;
  moonbit_string_t out = moonbit_make_string_raw((int32_t)n);
  for (size_t i = 0; i < n; i++) {
    out[i] = (uint16_t)(unsigned char)d[i];
  }
  return out;
}

MOONBIT_FFI_EXPORT moonbit_string_t mbt_bench_lean_dir(void) {
  const char *d = getenv("HERMES_BENCH_LEAN_DIR");
  if (!d || !d[0]) {
    return moonbit_make_string_raw(0);
  }
  size_t n = 0;
  while (d[n]) n++;
  while (n > 1 && (d[n - 1] == '/' || d[n - 1] == '\\')) n--;
  moonbit_string_t out = moonbit_make_string_raw((int32_t)n);
  for (size_t i = 0; i < n; i++) {
    out[i] = (uint16_t)(unsigned char)d[i];
  }
  return out;
}

MOONBIT_FFI_EXPORT moonbit_bytes_t mbt_bench_read_file_ascii(moonbit_bytes_t path_u8) {
  int32_t len = path_u8 ? Moonbit_array_length(path_u8) : 0;
  char buf[1024];
  if (len <= 0 || len >= (int32_t)sizeof(buf)) return moonbit_make_bytes(0, 0);
  for (int32_t i = 0; i < len; i++) {
    buf[i] = (char)path_u8[i];
  }
  buf[len] = '\0';
  FILE *fp = fopen(buf, "rb");
  if (!fp) return moonbit_make_bytes(0, 0);
  fseek(fp, 0, SEEK_END);
  long sz = ftell(fp);
  fseek(fp, 0, SEEK_SET);
  if (sz <= 0) {
    fclose(fp);
    return moonbit_make_bytes(0, 0);
  }
  moonbit_bytes_t out = moonbit_make_bytes_raw((int32_t)sz);
  size_t got = fread(out, 1, (size_t)sz, fp);
  fclose(fp);
  if ((long)got != sz) {
    moonbit_decref(out);
    return moonbit_make_bytes(0, 0);
  }
  return out;
}

MOONBIT_FFI_EXPORT void mbt_bench_remove_ascii(moonbit_bytes_t path_u8) {
  int32_t len = path_u8 ? Moonbit_array_length(path_u8) : 0;
  char buf[1024];
  if (len <= 0 || len >= (int32_t)sizeof(buf)) return;
  for (int32_t i = 0; i < len; i++) {
    buf[i] = (char)path_u8[i];
  }
  buf[len] = '\0';
  remove(buf);
}

static napi_value bench_napi_fast_add(napi_env env, napi_callback_info info) {
  size_t argc = 2;
  napi_value argv[2];
  napi_get_cb_info(env, info, &argc, argv, NULL, NULL);
  int32_t a = 0;
  int32_t b = 0;
  if (argc > 0) napi_get_value_int32(env, argv[0], &a);
  if (argc > 1) napi_get_value_int32(env, argv[1], &b);
  napi_value out = NULL;
  napi_create_int32(env, a + b, &out);
  return out;
}

static napi_value bench_napi_init(napi_env env, napi_value exports) {
  napi_value fn = NULL;
  napi_create_function(env, "fastAdd", NAPI_AUTO_LENGTH, bench_napi_fast_add, NULL, &fn);
  napi_set_named_property(env, exports, "fastAdd", fn);
  return exports;
}

MOONBIT_FFI_EXPORT uint64_t mbt_bench_napi_init_ptr(void) {
  return (uint64_t)(uintptr_t)&bench_napi_init;
}
