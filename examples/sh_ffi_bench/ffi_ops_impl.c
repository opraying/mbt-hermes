#include "ffi_ops.h"
#include <moonbit.h>
#include <pthread.h>

static int64_t g_bench_checksum = 0;
static pthread_mutex_t g_bench_mu = PTHREAD_MUTEX_INITIALIZER;

int32_t holt_bench_insert_before(int32_t parent, int32_t child, int32_t before) {
  int32_t eff_before = before <= 0 ? -1 : before;
  int32_t r = (parent * 31 + child * 17 + eff_before) & 0x7fffffff;
  g_bench_checksum += (int64_t)r;
  return r;
}

int32_t holt_bench_insert_before_locked(int32_t parent, int32_t child, int32_t before) {
  pthread_mutex_lock(&g_bench_mu);
  int32_t eff_before = before <= 0 ? -1 : before;
  int32_t r = (parent * 31 + child * 17 + eff_before) & 0x7fffffff;
  g_bench_checksum += (int64_t)r;
  pthread_mutex_unlock(&g_bench_mu);
  return r;
}

int64_t holt_bench_get_checksum(void) {
  return g_bench_checksum;
}

void holt_bench_reset_checksum(void) {
  g_bench_checksum = 0;
}

struct SHUnit;
extern struct SHUnit *sh_export_bench_ui_ffi(void);
extern struct SHUnit *sh_export_bench_framework(void);

uint64_t holt_bench_ui_ffi_creator(void) {
  return (uint64_t)(uintptr_t)&sh_export_bench_ui_ffi;
}

uint64_t holt_bench_framework_creator(void) {
  return (uint64_t)(uintptr_t)&sh_export_bench_framework;
}
