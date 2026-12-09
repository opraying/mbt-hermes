
#include "hermes/VM/static_h.h"

#include <stdlib.h>

#include <ffi_ops.h>


static uint32_t unit_index;
static inline SHSymbolID* get_symbols(SHUnit *);
static inline SHWritePropertyCacheEntry* get_write_prop_cache(SHUnit *);
static inline SHReadPropertyCacheEntry* get_read_prop_cache(SHUnit *);
static inline SHPrivateNameCacheEntry* get_private_name_cache(SHUnit *);
static const SHSrcLoc s_source_locations[];
static SHNativeFuncInfo s_function_info_table[];
static SHLegacyValue _0_global(SHRuntime *shr);
static SHLegacyValue _1_insertBefore(SHRuntime *shr);
static SHLegacyValue _2_insertBeforeLocked(SHRuntime *shr);
static SHLegacyValue _3_runTypedLoop(SHRuntime *shr);
// examples/sh_ffi_bench/ui_ffi_unit.js:2:1
static SHLegacyValue _0_global(SHRuntime *shr) {
  _SH_MODEL();
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =3;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();

L0:
  ;
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[4] /*globalThis*/, get_read_prop_cache(shUnit) + 0);
  locals.t0 = _sh_ljs_new_object_with_buffer(shr, shUnit, 0, 0);
  locals.t2 = _sh_ljs_create_closure(shr, NULL, _1_insertBefore, &s_function_info_table[1], shUnit);
  _sh_prstore_object(shr, &locals.t0, 0, &locals.t2);
  locals.t2 = _sh_ljs_create_closure(shr, NULL, _2_insertBeforeLocked, &s_function_info_table[2], shUnit);
  _sh_prstore_object(shr, &locals.t0, 1, &locals.t2);
  locals.t2 = _sh_ljs_create_closure(shr, NULL, _3_runTypedLoop, &s_function_info_table[3], shUnit);
  _sh_prstore_object(shr, &locals.t0, 2, &locals.t2);
  _sh_ljs_put_by_id_strict_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[5] /*__benchUiFFI*/, &locals.t0, get_write_prop_cache(shUnit) + 0);
  np0 = _sh_ljs_undefined();
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/sh_ffi_bench/ui_ffi_unit.js:16:3
static SHLegacyValue _1_insertBefore(SHRuntime *shr) {
  struct {
    SHLocals head;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =0;
  SHUnit *shUnit = shr->units[unit_index];
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();

L0:
  ;
  np0 = _sh_ljs_param(frame, 3);
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_param(frame, 2);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_param(frame, 1);
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_double((double)(int)holt_bench_insert_before((int)_sh_to_int32_double(_sh_ljs_get_double(np0)), (int)_sh_to_int32_double(_sh_ljs_get_double(np1)), (int)_sh_to_int32_double(_sh_ljs_get_double(np2))));
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/sh_ffi_bench/ui_ffi_unit.js:20:3
static SHLegacyValue _2_insertBeforeLocked(SHRuntime *shr) {
  struct {
    SHLocals head;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =0;
  SHUnit *shUnit = shr->units[unit_index];
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();

L0:
  ;
  np0 = _sh_ljs_param(frame, 3);
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_param(frame, 2);
  np1 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_param(frame, 1);
  np0 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np0)));
  np0 = _sh_ljs_double((double)(int)holt_bench_insert_before_locked((int)_sh_to_int32_double(_sh_ljs_get_double(np0)), (int)_sh_to_int32_double(_sh_ljs_get_double(np1)), (int)_sh_to_int32_double(_sh_ljs_get_double(np2))));
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// examples/sh_ffi_bench/ui_ffi_unit.js:24:3
static SHLegacyValue _3_runTypedLoop(SHRuntime *shr) {
  struct {
    SHLocals head;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =0;
  SHUnit *shUnit = shr->units[unit_index];
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();
  SHLegacyValue np6 = _sh_ljs_undefined();
  SHLegacyValue np7 = _sh_ljs_undefined();

L0:
  ;
  np6 = _sh_ljs_param(frame, 1);
  np0 = _sh_ljs_double(0);
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np0) < _sh_ljs_get_double(np6));
  np5 = _sh_ljs_double(-1);
  np4 = _sh_ljs_double(1);
  np3 = _sh_ljs_double(0);
  np2 = _sh_ljs_double(0);
  np0 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L1:
  ;
  // PhiInst
  // PhiInst
  np1 = _sh_ljs_double((double)(int)holt_bench_insert_before((int)_sh_to_int32_double(_sh_ljs_get_double(np4)), (int)_sh_to_int32_double(_sh_ljs_get_double(np3)), (int)_sh_to_int32_double(_sh_ljs_get_double(np5))));
  np1 = _sh_ljs_double(_sh_ljs_get_double(np2) + _sh_ljs_get_double(np1));
  np2 = _sh_ljs_double((double)_sh_to_int32_double(_sh_ljs_get_double(np1)));
  np3 = _sh_ljs_double(_sh_ljs_get_double(np3) + _sh_ljs_get_double(np4));
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np3) < _sh_ljs_get_double(np6));
  np0 = np2;
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L2;

L2:
  ;
  // PhiInst
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
static unsigned char s_literal_val_buffer[13] = {115,0,0,0,0,0,0,0,0,0,0,0,0,};
static unsigned char s_obj_key_buffer[7] = {83,0,0,1,0,2,0,};
static const SHShapeTableEntry s_obj_shape_table[] = {
  { .key_buffer_offset = 0, .num_props = 3 },
};

static const SHSrcLoc s_source_locations[] = {
  { .filename_idx = 3, .line = 0, .column = 0 },
};

static SHNativeFuncInfo s_function_info_table[] = {
  { .name_index = 6, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 0, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 1, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 2, .arg_count = 1, .prohibit_invoke = 2, .kind = 0 },
};
static const char s_ascii_pool[] = {
  'i', 'n', 's', 'e', 'r', 't', 'B', 'e', 'f', 'o', 'r', 'e', '\0',
  'i', 'n', 's', 'e', 'r', 't', 'B', 'e', 'f', 'o', 'r', 'e', 'L', 'o', 'c', 'k', 'e', 'd', '\0',
  'r', 'u', 'n', 'T', 'y', 'p', 'e', 'd', 'L', 'o', 'o', 'p', '\0',
  '\0',
  'g', 'l', 'o', 'b', 'a', 'l', 'T', 'h', 'i', 's', '\0',
  '_', '_', 'b', 'e', 'n', 'c', 'h', 'U', 'i', 'F', 'F', 'I', '\0',
  'g', 'l', 'o', 'b', 'a', 'l', '\0',
};
static const char16_t s_u16_pool[] = {
};
static const uint32_t s_strings[] = {0,12,2657636971,13,18,1084800759,32,12,3165294128,45,0,0,46,10,4077459857,57,12,1345367808,70,6,615793799,};
#define CREATE_THIS_UNIT sh_export_bench_ui_ffi
static const unsigned char s_binary_data[1] = {0};
struct UnitData {
  SHUnit unit;
  SHSymbolID symbol_data[7];
  SHWritePropertyCacheEntry write_prop_cache_data[1];
  SHReadPropertyCacheEntry read_prop_cache_data[1];
  SHPrivateNameCacheEntry private_name_cache_data[0];
  SHCompressedPointer object_literal_class_cache[1];
};
SHUnit *CREATE_THIS_UNIT(void) {
  struct UnitData *unit_data = calloc(sizeof(struct UnitData), 1);
  *unit_data = (struct UnitData){.unit = {.index = &unit_index,.num_symbols =7, .num_write_prop_cache_entries = 1, .num_read_prop_cache_entries = 1, .ascii_pool = s_ascii_pool, .u16_pool = s_u16_pool,.strings = s_strings, .symbols = unit_data->symbol_data,.write_prop_cache = unit_data->write_prop_cache_data,.read_prop_cache = unit_data->read_prop_cache_data, .private_name_cache = unit_data->private_name_cache_data, .obj_key_buffer = s_obj_key_buffer, .obj_key_buffer_size = 7, .literal_val_buffer = s_literal_val_buffer, .literal_val_buffer_size = 13, .obj_shape_table = s_obj_shape_table, .obj_shape_table_count = 1, .object_literal_class_cache = unit_data->object_literal_class_cache, .source_locations = s_source_locations, .source_locations_size = 1, .unit_main = _0_global, .unit_main_info = &s_function_info_table[0], .unit_name = "sh_compiled", .binary_data = s_binary_data, .binary_data_size = 0 }};
  return (SHUnit *)unit_data;
}

SHSymbolID *get_symbols(SHUnit *unit) {
  return ((struct UnitData *)unit)->symbol_data;
}

SHWritePropertyCacheEntry *get_write_prop_cache(SHUnit *unit) {
  return ((struct UnitData *)unit)->write_prop_cache_data;
}
SHReadPropertyCacheEntry *get_read_prop_cache(SHUnit *unit) {
  return ((struct UnitData *)unit)->read_prop_cache_data;
}
SHPrivateNameCacheEntry *get_private_name_cache(SHUnit *unit) {
  return ((struct UnitData *)unit)->private_name_cache_data;
}

#include "mbt_shunit.h"
MBT_HERMES_EXPORT_SH_UNIT(bench_ui_ffi)
