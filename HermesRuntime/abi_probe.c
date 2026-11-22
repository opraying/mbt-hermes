/*
 * Pure C11 ABI & struct-layout probe (modeled on tmikov/hermes-node `HnuiAbiCProbe.c`).
 *
 * Compiled as a plain C translation unit inside `HermesRuntime` (`native-stub`).
 * If any C++ syntax, unguarded namespace, default member initializer, or enum
 * width drift enters `hermes_kit_abi.h`, compiling `HermesRuntime` fails right
 * here at compile time.
 */

#include "hermes_kit_abi.h"
#include <stddef.h>

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(HERMES_KIT_ABI_VERSION == 1, "expected ABI version 1");
_Static_assert(sizeof(enum hk_status) == sizeof(int32_t), "hk_status must be 32-bit");
_Static_assert(sizeof(enum hk_value_type) == sizeof(int32_t), "hk_value_type must be 32-bit");
_Static_assert(offsetof(hk_config, size) == 0, "hk_config must start with uint32_t size");
_Static_assert(sizeof(hk_config) == 48, "hk_config layout drifted between C and C++");
#endif

int32_t mbt_hermes_c_abi_probe_size(void) {
  hk_config cfg;
  cfg.size = HK_CONFIG_MIN_SIZE;
  return hk_size_ok(cfg.size, HK_CONFIG_MIN_SIZE) ? (int32_t)sizeof(hk_config) : -1;
}
