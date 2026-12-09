#ifndef HOLT_BENCH_FFI_OPS_H
#define HOLT_BENCH_FFI_OPS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int32_t holt_bench_insert_before(int32_t parent, int32_t child, int32_t before);
int32_t holt_bench_insert_before_locked(int32_t parent, int32_t child, int32_t before);
int64_t holt_bench_get_checksum(void);
void holt_bench_reset_checksum(void);

#ifdef __cplusplus
}
#endif

#endif
