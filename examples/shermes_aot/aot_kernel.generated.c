
#include "hermes/VM/static_h.h"

#include <stdlib.h>


static uint32_t unit_index;
static inline SHSymbolID* get_symbols(SHUnit *);
static inline SHWritePropertyCacheEntry* get_write_prop_cache(SHUnit *);
static inline SHReadPropertyCacheEntry* get_read_prop_cache(SHUnit *);
static inline SHPrivateNameCacheEntry* get_private_name_cache(SHUnit *);
static const SHSrcLoc s_source_locations[];
static SHNativeFuncInfo s_function_info_table[];
static SHLegacyValue _0_global(SHRuntime *shr);
static SHLegacyValue _1_aotMandelbrotSteps(SHRuntime *shr);
static SHLegacyValue _2_banner(SHRuntime *shr);
// aot_kernel.ts:7:1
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

L0:
  ;
  _sh_ljs_declare_global_var(shr, get_symbols(shUnit)[3] /*aotMandelbrotSteps*/);
  locals.t2 = _sh_ljs_get_global_object(shr);
  locals.t0 = _sh_ljs_create_closure(shr, NULL, _1_aotMandelbrotSteps, &s_function_info_table[1], shUnit);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t2, get_symbols(shUnit)[3] /*aotMandelbrotSteps*/, &locals.t0, get_write_prop_cache(shUnit) + 0);
  locals.t1 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t2, get_symbols(shUnit)[4] /*globalThis*/, get_read_prop_cache(shUnit) + 0);
  locals.t0 = _sh_ljs_new_object_with_buffer(shr, shUnit, 0, 0);
  locals.t2 = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t2,get_symbols(shUnit)[3] /*aotMandelbrotSteps*/, get_read_prop_cache(shUnit) + 1);
  _sh_prstore(shr, &locals.t0, 0, &locals.t2);
  locals.t2 = _sh_ljs_create_closure(shr, NULL, _2_banner, &s_function_info_table[2], shUnit);
  _sh_prstore_object(shr, &locals.t0, 1, &locals.t2);
  _sh_ljs_put_by_id_loose_rjs(shr, shUnit, &locals.t1, get_symbols(shUnit)[5] /*aotKernel*/, &locals.t0, get_write_prop_cache(shUnit) + 1);
  locals.t0 = _sh_ljs_get_string(shr, get_symbols(shUnit)[6] /*aot_kernel_loaded*/);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
// aot_kernel.ts:7:1
static SHLegacyValue _1_aotMandelbrotSteps(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
    SHLegacyValue t4;
    SHLegacyValue t5;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 1);
  locals.head.count =6;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  locals.t4 = _sh_ljs_undefined();
  locals.t5 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  SHLegacyValue np1 = _sh_ljs_undefined();
  SHLegacyValue np2 = _sh_ljs_undefined();
  SHLegacyValue np3 = _sh_ljs_undefined();
  SHLegacyValue np4 = _sh_ljs_undefined();
  SHLegacyValue np5 = _sh_ljs_undefined();

L0:
  ;
  locals.t4 = _sh_ljs_param(frame, 1);
  locals.t3 = _sh_ljs_param(frame, 2);
  locals.t0 = _sh_ljs_param(frame, 3);
  np1 = _sh_ljs_double(0);
  np0 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np1, &locals.t0));
  np5 = _sh_ljs_double(1);
  np4 = _sh_ljs_double(2);
  np3 = _sh_ljs_double(4);
  np2 = _sh_ljs_double(0);
  locals.t2 = _sh_ljs_double(0);
  locals.t1 = _sh_ljs_double(0);
  if(_sh_ljs_get_bool(np0)) goto L1;
  goto L3;

L1:
  ;
  // PhiInst
  // PhiInst
  // PhiInst
  np1 = _sh_ljs_mul_rjs_inline(shr, &locals.t2, &locals.t2);
  np0 = _sh_ljs_mul_rjs_inline(shr, &locals.t1, &locals.t1);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) - _sh_ljs_get_double(np1));
  locals.t5 = _sh_ljs_add_rjs_inline(shr, &np0, &locals.t4);
  np0 = _sh_ljs_mul_rjs_inline(shr, &np4, &locals.t1);
  np0 = _sh_ljs_mul_rjs_inline(shr, &np0, &locals.t2);
  locals.t2 = _sh_ljs_add_rjs_inline(shr, &np0, &locals.t3);
  np1 = _sh_ljs_mul_rjs_inline(shr, &locals.t2, &locals.t2);
  np0 = _sh_ljs_mul_rjs_inline(shr, &locals.t5, &locals.t5);
  np0 = _sh_ljs_double(_sh_ljs_get_double(np0) + _sh_ljs_get_double(np1));
  np1 = _sh_ljs_bool(_sh_ljs_get_double(np0) > _sh_ljs_get_double(np3));
  np0 = np2;
  if(_sh_ljs_get_bool(np1)) goto L4;
  goto L2;

L2:
  ;
  np2 = _sh_ljs_double(_sh_ljs_get_double(np0) + _sh_ljs_get_double(np5));
  np1 = _sh_ljs_bool(_sh_ljs_less_rjs_inline(shr, &np2, &locals.t0));
  locals.t1 = locals.t5;
  if(_sh_ljs_get_bool(np1)) goto L1;
  goto L3;

L3:
  ;
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;

L4:
  ;
  _sh_leave(shr, &locals.head, frame);
  return np0;
}
// aot_kernel.ts:23:11
static SHLegacyValue _2_banner(SHRuntime *shr) {
  struct {
    SHLocals head;
    SHLegacyValue t0;
    SHLegacyValue t1;
    SHLegacyValue t2;
    SHLegacyValue t3;
  } locals;
  _sh_check_native_stack_overflow(shr);
  SHLegacyValue *frame = _sh_enter(shr, &locals.head, 11);
  locals.head.count =4;
  SHUnit *shUnit = shr->units[unit_index];
  locals.t0 = _sh_ljs_undefined();
  locals.t1 = _sh_ljs_undefined();
  locals.t2 = _sh_ljs_undefined();
  locals.t3 = _sh_ljs_undefined();
  SHLegacyValue np0 = _sh_ljs_undefined();
  if (!_sh_ljs_is_undefined(frame[-6]))
    _sh_throw_type_error_ascii(shr, "Function is not a constructor");

L0:
  ;
  locals.t0 = _sh_ljs_get_global_object(shr);
  locals.t0 = _sh_ljs_try_get_by_id_rjs(shr,&locals.t0, get_symbols(shUnit)[7] /*HermesInternal*/, get_read_prop_cache(shUnit) + 2);
  frame[4] = _sh_ljs_get_by_id_rjs_inline(shr,&locals.t0,get_symbols(shUnit)[8] /*concat*/, get_read_prop_cache(shUnit) + 3);
  frame[1] = _sh_ljs_get_string(shr, get_symbols(shUnit)[9] /*]*/);
  frame[3] = _sh_ljs_get_string(shr, get_symbols(shUnit)[10] /*SHUnit-AOT[*/);
  np0 = _sh_ljs_undefined();
  frame[2] = _sh_ljs_param(frame, 1);
  frame[5] = _sh_ljs_undefined();
  locals.t0 = _sh_ljs_call(shr, frame, 2);
  _sh_leave(shr, &locals.head, frame);
  return locals.t0;
}
static unsigned char s_literal_val_buffer[1] = {2,};
static unsigned char s_obj_key_buffer[5] = {82,0,0,1,0,};
static const SHShapeTableEntry s_obj_shape_table[] = {
  { .key_buffer_offset = 0, .num_props = 2 },
};

static const SHSrcLoc s_source_locations[] = {
  { .filename_idx = 2, .line = 0, .column = 0 },
};

static SHNativeFuncInfo s_function_info_table[] = {
  { .name_index = 11, .arg_count = 0, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 3, .arg_count = 3, .prohibit_invoke = 2, .kind = 0 },
  { .name_index = 1, .arg_count = 1, .prohibit_invoke = 1, .kind = 0 },
};
static const char s_ascii_pool[] = {
  'm', 'a', 'n', 'd', 'e', 'l', 'b', 'r', 'o', 't', '\0',
  'b', 'a', 'n', 'n', 'e', 'r', '\0',
  '\0',
  'a', 'o', 't', 'M', 'a', 'n', 'd', 'e', 'l', 'b', 'r', 'o', 't', 'S', 't', 'e', 'p', 's', '\0',
  'g', 'l', 'o', 'b', 'a', 'l', 'T', 'h', 'i', 's', '\0',
  'a', 'o', 't', 'K', 'e', 'r', 'n', 'e', 'l', '\0',
  'a', 'o', 't', '_', 'k', 'e', 'r', 'n', 'e', 'l', '_', 'l', 'o', 'a', 'd', 'e', 'd', '\0',
  'H', 'e', 'r', 'm', 'e', 's', 'I', 'n', 't', 'e', 'r', 'n', 'a', 'l', '\0',
  'c', 'o', 'n', 'c', 'a', 't', '\0',
  ']', '\0',
  'S', 'H', 'U', 'n', 'i', 't', '-', 'A', 'O', 'T', '[', '\0',
  'g', 'l', 'o', 'b', 'a', 'l', '\0',
};
static const char16_t s_u16_pool[] = {
};
static const uint32_t s_strings[] = {0,10,2952077750,11,6,40824846,18,0,0,19,18,802829557,38,10,4077459857,49,9,774816843,59,17,2997061564,77,14,2243688185,92,6,3415079525,99,1,94604,101,11,2174301924,113,6,615793799,};
#define CREATE_THIS_UNIT sh_export_aot_kernel
static const unsigned char s_binary_data[1] = {0};
struct UnitData {
  SHUnit unit;
  SHSymbolID symbol_data[12];
  SHWritePropertyCacheEntry write_prop_cache_data[2];
  SHReadPropertyCacheEntry read_prop_cache_data[4];
  SHPrivateNameCacheEntry private_name_cache_data[0];
  SHCompressedPointer object_literal_class_cache[1];
};
SHUnit *CREATE_THIS_UNIT(void) {
  struct UnitData *unit_data = calloc(sizeof(struct UnitData), 1);
  *unit_data = (struct UnitData){.unit = {.index = &unit_index,.num_symbols =12, .num_write_prop_cache_entries = 2, .num_read_prop_cache_entries = 4, .ascii_pool = s_ascii_pool, .u16_pool = s_u16_pool,.strings = s_strings, .symbols = unit_data->symbol_data,.write_prop_cache = unit_data->write_prop_cache_data,.read_prop_cache = unit_data->read_prop_cache_data, .private_name_cache = unit_data->private_name_cache_data, .obj_key_buffer = s_obj_key_buffer, .obj_key_buffer_size = 5, .literal_val_buffer = s_literal_val_buffer, .literal_val_buffer_size = 1, .obj_shape_table = s_obj_shape_table, .obj_shape_table_count = 1, .object_literal_class_cache = unit_data->object_literal_class_cache, .source_locations = s_source_locations, .source_locations_size = 1, .unit_main = _0_global, .unit_main_info = &s_function_info_table[0], .unit_name = "sh_compiled", .binary_data = s_binary_data, .binary_data_size = 0 }};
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
MBT_HERMES_EXPORT_SH_UNIT(aot_kernel)
