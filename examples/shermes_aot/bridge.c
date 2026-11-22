#include <moonbit.h>
#include <stdint.h>

typedef struct SHUnit SHUnit;
extern SHUnit *sh_export_aot_kernel(void);

MOONBIT_FFI_EXPORT uint64_t mbt_shermes_aot_kernel_creator(void) {
  return (uint64_t)(uintptr_t)&sh_export_aot_kernel;
}
