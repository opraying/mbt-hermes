/*
 * Zero-glue Static Hermes AOT (`shermes -emit-c` `SHUnit`) registration header.
 *
 * Appending:
 *   #include "mbt_shunit.h"
 *   MBT_HERMES_EXPORT_SH_UNIT(my_unit)
 * to a `shermes -exported-unit=my_unit -emit-c` translation unit registers
 * `sh_export_my_unit` automatically before `main()` on macOS, iOS, visionOS,
 * watchOS, Linux, Android, and Windows (MSVC `.CRT$XCU` & Clang/GCC constructors),
 * so MoonBit code can boot or reload `GuestPayload::StaticUnitName(name="my_unit")`
 * or `Runtime::eval_sh_unit("my_unit")` with zero handwritten C pointer glue.
 */

#ifndef MBT_HERMES_SHUNIT_H
#define MBT_HERMES_SHUNIT_H

#include "hermes_kit_abi.h"

#ifdef __cplusplus
extern "C" {
#endif

void mbt_hermes_register_sh_unit(const char *name, hk_sh_unit_creator_fn creator);
hk_sh_unit_creator_fn mbt_hermes_find_sh_unit(const char *name);

#if defined(_MSC_VER)
#pragma section(".CRT$XCU", read)
#ifdef _M_IX86
#define MBT_HERMES_CRT_INCLUDE_PREFIX "_"
#else
#define MBT_HERMES_CRT_INCLUDE_PREFIX ""
#endif
#define MBT_HERMES_EXPORT_SH_UNIT(unit_name)                                     \
  extern SHUnit *sh_export_##unit_name(void);                                    \
  int mbt_hermes_shunit_anchor_##unit_name = 1;                                  \
  static void __cdecl mbt_hermes_ctor_##unit_name(void) {                        \
    mbt_hermes_register_sh_unit(#unit_name, &sh_export_##unit_name);             \
  }                                                                              \
  __pragma(section(".CRT$XCU", read))                                            \
  __declspec(allocate(".CRT$XCU"))                                               \
  void (__cdecl * const mbt_hermes_ctor_ptr_##unit_name)(void) =                 \
      &mbt_hermes_ctor_##unit_name;                                              \
  __pragma(comment(                                                              \
      linker,                                                                    \
      "/include:" MBT_HERMES_CRT_INCLUDE_PREFIX "mbt_hermes_ctor_ptr_" #unit_name))
#elif defined(__GNUC__) || defined(__clang__)
#define MBT_HERMES_EXPORT_SH_UNIT(unit_name)                                     \
  extern SHUnit *sh_export_##unit_name(void);                                    \
  __attribute__((visibility("hidden"), used))                                    \
  int mbt_hermes_shunit_anchor_##unit_name = 1;                                  \
  __attribute__((constructor, used))                                             \
  static void mbt_hermes_ctor_##unit_name(void) {                                \
    mbt_hermes_register_sh_unit(#unit_name, &sh_export_##unit_name);             \
  }
#else
#error "Unsupported C compiler for MBT_HERMES_EXPORT_SH_UNIT"
#endif

#ifdef __cplusplus
}
#endif

#endif /* MBT_HERMES_SHUNIT_H */
