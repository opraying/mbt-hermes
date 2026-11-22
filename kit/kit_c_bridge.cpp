/*
 * ODR-clean C++17 -> Pure C99 bridge compiled inside `hermes-kit` (`libhermes-kit.a`).
 *
 * Strictly includes ONLY public Hermes / JSI / Node-API headers (never internal
 * `hermes/VM/Runtime.h`, whose layout depends on subdirectory-scoped defines;
 * see tmikov/hermes-node `hermes_node_runtime.cpp:777-786`).
 */

#include "hermes_kit_abi.h"

#include <hermes/BCGen/HBC/BytecodeVersion.h>
#include <hermes/Public/GCConfig.h>
#include <hermes/Public/RuntimeConfig.h>
#include <hermes/hermes.h>
#include <jsi/instrumentation.h>
#include "hermes_napi.h"
#include "hermes_napi_compile.h"

#include <atomic>
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif
#include <cstring>
#include <memory>
#include <mutex>
#include <new>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

namespace {

struct ValueDomain;

struct HandleScopeGuard {
  napi_env env;
  napi_handle_scope scope = nullptr;
  bool ok = false;

  explicit HandleScopeGuard(napi_env e) : env(e) {
    if (env && napi_open_handle_scope(env, &scope) == napi_ok) {
      ok = true;
    }
  }
  ~HandleScopeGuard() {
    if (ok && scope) {
      napi_close_handle_scope(env, scope);
    }
  }
};

/*
 * Shared retirement coordinator between `hk_runtime` and `hk_value` shells.
 * MoonBit's Perceus RC may drop a `Value` wrapper after `rt.close()` or from a
 * worker thread. `hk_value_retire` pushes onto an atomic/mutex list without
 * touching the Hermes VM; the owner thread drains retired `napi_ref`s on entry
 * and at `hk_runtime_close()` BEFORE `rt.reset()`.
 */
struct ValueDomain {
  std::atomic<size_t> domain_refs{1}; /* 1 for hk_runtime + 1 per live hk_value */
  std::mutex mu;
  bool closed = false;
  napi_env env = nullptr;
  std::vector<napi_ref> retired_refs;
  std::vector<hk_value *> live_list;

  void retain() { domain_refs.fetch_add(1, std::memory_order_relaxed); }
  void release() {
    if (domain_refs.fetch_sub(1, std::memory_order_acq_rel) == 1) {
      delete this;
    }
  }
};

} // namespace

struct hk_value {
  ValueDomain *domain = nullptr;
  hk_runtime *owner_rt = nullptr;
  napi_ref ref = nullptr;
  size_t live_index = 0;
  std::atomic<bool> valid{true};
  std::atomic<bool> shell_retired{false};
};

struct hk_call_context {
  hk_runtime *rt = nullptr;
  napi_env env = nullptr;
  napi_value this_arg = nullptr;
  const napi_value *argv = nullptr;
  size_t argc = 0;
  napi_value ret_val = nullptr;
  bool has_return = false;
  bool threw = false;
};

namespace {

struct CallbackClosure {
  hk_runtime *rt = nullptr;
  void *user_data = nullptr;
  hk_finalizer_fn finalize_fn = nullptr;
  hk_host_fn host_fn = nullptr;
  hk_namespace_fn ns_fn = nullptr;
  hk_integer_fn int_fn = nullptr;
  int32_t slot = 0;
  int32_t ordinal = 0;
  bool shared_owner = false;
};

struct SharedUserData {
  std::atomic<size_t> refs{0};
  void *user_data = nullptr;
  hk_finalizer_fn finalize_fn = nullptr;

  void release_one() {
    if (refs.fetch_sub(1, std::memory_order_acq_rel) == 1) {
      if (finalize_fn) {
        finalize_fn(user_data);
      }
      delete this;
    }
  }
};

struct NamespaceEntry {
  CallbackClosure closure;
  SharedUserData *shared = nullptr;
};

struct BufferHint {
  hk_buffer_free_fn free_cb = nullptr;
  void *hint = nullptr;
  size_t len = 0;
};

static void external_ab_finalize(napi_env, void *finalize_data, void *finalize_hint) {
  auto *bh = static_cast<BufferHint *>(finalize_hint);
  if (bh) {
    if (bh->free_cb) {
      bh->free_cb(static_cast<const uint8_t *>(finalize_data), bh->len, bh->hint);
    }
    delete bh;
  }
}

static void hbc_buffer_finalize(const uint8_t *data, size_t size, void *hint) {
  auto *bh = static_cast<BufferHint *>(hint);
  if (bh) {
    if (bh->free_cb) {
      bh->free_cb(data, size, bh->hint);
    }
    delete bh;
  }
}

struct NapiModuleSlot {
  hk_napi_init_fn init_fn = nullptr;
  napi_ref cached_ref = nullptr;
};

} // namespace

struct hk_runtime {
  std::thread::id owner_thread;
  bool closed = false;
  /* `napi_host` MUST outlive `vm` (see tmikov/hermes-node UvEventLoop note). */
  hermes_napi_host napi_host{};
  ValueDomain *domain = nullptr;
  napi_env env = nullptr;
  std::unordered_map<std::string, NapiModuleSlot> napi_modules;
  int32_t last_err_code = HK_OK;
  std::u16string last_err_u16;
  std::string last_err_u8;
  std::unique_ptr<facebook::hermes::HermesRuntime> vm;
};

namespace {

static void utf8_to_u16_lossy(const char *s, size_t n, std::u16string &out) {
  out.clear();
  out.reserve(n);
  size_t i = 0;
  while (i < n) {
    uint8_t c = static_cast<uint8_t>(s[i]);
    uint32_t cp = 0xFFFD;
    if (c < 0x80) {
      cp = c;
      i += 1;
    } else if ((c & 0xE0) == 0xC0 && i + 1 < n) {
      cp = ((c & 0x1F) << 6) | (static_cast<uint8_t>(s[i + 1]) & 0x3F);
      i += 2;
    } else if ((c & 0xF0) == 0xE0 && i + 2 < n) {
      cp = ((c & 0x0F) << 12) |
           ((static_cast<uint8_t>(s[i + 1]) & 0x3F) << 6) |
           (static_cast<uint8_t>(s[i + 2]) & 0x3F);
      i += 3;
    } else if ((c & 0xF8) == 0xF0 && i + 3 < n) {
      cp = ((c & 0x07) << 18) |
           ((static_cast<uint8_t>(s[i + 1]) & 0x3F) << 12) |
           ((static_cast<uint8_t>(s[i + 2]) & 0x3F) << 6) |
           (static_cast<uint8_t>(s[i + 3]) & 0x3F);
      i += 4;
    } else {
      i += 1;
    }
    if (cp <= 0xFFFF) {
      out.push_back(static_cast<char16_t>(cp));
    } else {
      cp -= 0x10000;
      out.push_back(static_cast<char16_t>(0xD800 + (cp >> 10)));
      out.push_back(static_cast<char16_t>(0xDC00 + (cp & 0x3FF)));
    }
  }
}

static void u16_to_utf8(const char16_t *s, size_t n, std::string &out) {
  out.clear();
  out.reserve(n * 2);
  size_t i = 0;
  while (i < n) {
    uint32_t cp = s[i++];
    if (cp >= 0xD800 && cp <= 0xDBFF && i < n) {
      uint32_t lo = s[i];
      if (lo >= 0xDC00 && lo <= 0xDFFF) {
        cp = 0x10000 + (((cp - 0xD800) << 10) | (lo - 0xDC00));
        ++i;
      } else {
        cp = 0xFFFD;
      }
    } else if (cp >= 0xDC00 && cp <= 0xDFFF) {
      cp = 0xFFFD;
    }
    if (cp < 0x80) {
      out.push_back(static_cast<char>(cp));
    } else if (cp < 0x800) {
      out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
      out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp < 0x10000) {
      out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
      out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
      out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else {
      out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
      out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
      out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
      out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
  }
}

static int32_t set_error_cstr(hk_runtime *rt, int32_t code, const char *msg) {
  if (rt) {
    rt->last_err_code = code;
    rt->last_err_u8 = msg ? msg : "unknown error";
    utf8_to_u16_lossy(rt->last_err_u8.data(), rt->last_err_u8.size(), rt->last_err_u16);
  }
  return code;
}

static void drain_retired_on_owner(hk_runtime *rt) {
  if (!rt || !rt->domain || !rt->env) return;
  std::vector<napi_ref> batch;
  {
    std::lock_guard<std::mutex> lk(rt->domain->mu);
    if (rt->domain->retired_refs.empty()) return;
    batch.swap(rt->domain->retired_refs);
  }
  for (napi_ref r : batch) {
    if (r) {
      napi_delete_reference(rt->env, r);
    }
  }
}

static int32_t check_rt(hk_runtime *rt) {
  if (!rt) return HK_ERR_INVALID_ARG;
  if (rt->closed || !rt->vm || !rt->env) {
    return set_error_cstr(rt, HK_ERR_CLOSED, "Hermes runtime is closed");
  }
  if (std::this_thread::get_id() != rt->owner_thread) {
    return HK_ERR_OWNER_THREAD;
  }
  drain_retired_on_owner(rt);
  return HK_OK;
}

static int32_t capture_napi_error(hk_runtime *rt, napi_status st, const char *fallback) {
  if (!rt || !rt->env) return HK_ERR_CLOSED;
  bool pending = false;
  napi_is_exception_pending(rt->env, &pending);
  if (pending || st == napi_pending_exception) {
    HandleScopeGuard scope(rt->env);
    napi_value exc = nullptr;
    napi_get_and_clear_last_exception(rt->env, &exc);
    napi_value msg_val = nullptr;
    if (exc) {
      napi_valuetype exc_type = napi_undefined;
      napi_typeof(rt->env, exc, &exc_type);
      if (exc_type == napi_object || exc_type == napi_function) {
        napi_value stack_val = nullptr;
        if (napi_get_named_property(rt->env, exc, "stack", &stack_val) == napi_ok) {
          napi_valuetype st_type = napi_undefined;
          napi_typeof(rt->env, stack_val, &st_type);
          if (st_type == napi_string) {
            msg_val = stack_val;
          }
        }
      }
      if (!msg_val) {
        napi_coerce_to_string(rt->env, exc, &msg_val);
      }
    }
    if (msg_val) {
      size_t u16_len = 0;
      if (napi_get_value_string_utf16(rt->env, msg_val, nullptr, 0, &u16_len) == napi_ok) {
        rt->last_err_u16.resize(u16_len + 1);
        size_t copied = 0;
        napi_get_value_string_utf16(
            rt->env,
            msg_val,
            rt->last_err_u16.data(),
            u16_len + 1,
            &copied);
        rt->last_err_u16.resize(copied);
        u16_to_utf8(rt->last_err_u16.data(), rt->last_err_u16.size(), rt->last_err_u8);
        rt->last_err_code = HK_ERR_JS_EXCEPTION;
        return HK_ERR_JS_EXCEPTION;
      }
    }
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, fallback ? fallback : "JavaScript exception");
  }
  const napi_extended_error_info *info = nullptr;
  napi_get_last_error_info(rt->env, &info);
  const char *msg = (info && info->error_message) ? info->error_message : fallback;
  int32_t code = (st == napi_invalid_arg) ? HK_ERR_INVALID_ARG : HK_ERR_TYPE;
  return set_error_cstr(rt, code, msg ? msg : "N-API operation failed");
}

static int32_t box_napi_value(hk_runtime *rt, napi_value v, hk_value **out) {
  if (!out) return HK_OK;
  *out = nullptr;
  if (!v) return set_error_cstr(rt, HK_ERR_INVALID_ARG, "null napi_value");
  napi_ref ref = nullptr;
  napi_status st = napi_create_reference(rt->env, v, 1, &ref);
  if (st != napi_ok) {
    return capture_napi_error(rt, st, "napi_create_reference failed");
  }
  auto *hv = new (std::nothrow) hk_value();
  if (!hv) {
    napi_delete_reference(rt->env, ref);
    return set_error_cstr(rt, HK_ERR_OOM, "out of memory allocating hk_value");
  }
  hv->domain = rt->domain;
  hv->owner_rt = rt;
  hv->ref = ref;
  rt->domain->retain();
  {
    std::lock_guard<std::mutex> lk(rt->domain->mu);
    hv->live_index = rt->domain->live_list.size();
    rt->domain->live_list.push_back(hv);
  }
  *out = hv;
  return HK_OK;
}

static int32_t unbox_napi_value(hk_runtime *rt, const hk_value *hv, napi_value *out) {
  if (!hv || !out) return set_error_cstr(rt, HK_ERR_INVALID_ARG, "null value handle");
  if (hv->owner_rt != rt) {
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "foreign value handle from another runtime");
  }
  if (!hv->valid.load(std::memory_order_acquire) || !hv->ref) {
    return set_error_cstr(rt, HK_ERR_CLOSED, "released or closed value handle");
  }
  napi_status st = napi_get_reference_value(rt->env, hv->ref, out);
  if (st != napi_ok || !*out) {
    return capture_napi_error(rt, st, "napi_get_reference_value failed");
  }
  return HK_OK;
}

static bool inspect_bytes_view(
    napi_env env,
    napi_value val,
    uint8_t **data_out,
    size_t *len_out) {
  bool is_ab = false;
  if (napi_is_arraybuffer(env, val, &is_ab) == napi_ok && is_ab) {
    void *data = nullptr;
    size_t len = 0;
    if (napi_get_arraybuffer_info(env, val, &data, &len) == napi_ok) {
      if (data_out) *data_out = static_cast<uint8_t *>(data);
      if (len_out) *len_out = len;
      return true;
    }
  }
  bool is_ta = false;
  if (napi_is_typedarray(env, val, &is_ta) == napi_ok && is_ta) {
    napi_typedarray_type ta_type;
    size_t elem_len = 0;
    void *data = nullptr;
    napi_value ab = nullptr;
    size_t byte_offset = 0;
    if (napi_get_typedarray_info(env, val, &ta_type, &elem_len, &data, &ab, &byte_offset) ==
        napi_ok) {
      size_t elem_sz = 1;
      switch (ta_type) {
        case napi_int16_array:
        case napi_uint16_array:
          elem_sz = 2;
          break;
        case napi_int32_array:
        case napi_uint32_array:
        case napi_float32_array:
          elem_sz = 4;
          break;
        case napi_float64_array:
        case napi_bigint64_array:
        case napi_biguint64_array:
          elem_sz = 8;
          break;
        default:
          elem_sz = 1;
          break;
      }
      if (data_out) *data_out = static_cast<uint8_t *>(data);
      if (len_out) *len_out = elem_len * elem_sz;
      return true;
    }
  }
  bool is_dv = false;
  if (napi_is_dataview(env, val, &is_dv) == napi_ok && is_dv) {
    size_t byte_len = 0;
    void *data = nullptr;
    if (napi_get_dataview_info(env, val, &byte_len, &data, nullptr, nullptr) == napi_ok) {
      if (data_out) *data_out = static_cast<uint8_t *>(data);
      if (len_out) *len_out = byte_len;
      return true;
    }
  }
  return false;
}

static void host_closure_finalize(napi_env, void *data, void *) {
  auto *cb = static_cast<CallbackClosure *>(data);
  if (!cb) return;
  if (cb->finalize_fn) {
    cb->finalize_fn(cb->user_data);
  }
  delete cb;
}

static void ns_entry_finalize(napi_env, void *data, void *) {
  auto *entry = static_cast<NamespaceEntry *>(data);
  if (!entry) return;
  if (entry->shared) {
    entry->shared->release_one();
  }
  delete entry;
}

static napi_value host_fn_trampoline(napi_env env, napi_callback_info info) {
  size_t argc = 0;
  void *data = nullptr;
  napi_get_cb_info(env, info, &argc, nullptr, nullptr, &data);
  auto *cb = static_cast<CallbackClosure *>(data);
  if (!cb || !cb->rt || cb->rt->closed) return nullptr;

  napi_value stack_args[16];
  std::vector<napi_value> heap_args;
  napi_value *argv = stack_args;
  if (argc > 16) {
    heap_args.resize(argc);
    argv = heap_args.data();
  }
  napi_value this_arg = nullptr;
  napi_get_cb_info(env, info, &argc, argv, &this_arg, nullptr);

  hk_call_context ctx{};
  ctx.rt = cb->rt;
  ctx.env = env;
  ctx.this_arg = this_arg;
  ctx.argv = argv;
  ctx.argc = argc;

  int32_t rc = HK_OK;
  if (cb->host_fn) {
    rc = cb->host_fn(cb->user_data, &ctx, argc);
  } else if (cb->ns_fn) {
    rc = cb->ns_fn(cb->user_data, cb->slot, cb->ordinal, &ctx, argc);
  }
  if (ctx.threw) {
    return nullptr;
  }
  if (rc != HK_OK) {
    napi_throw_error(env, nullptr, cb->rt->last_err_u8.empty() ? "Host error" : cb->rt->last_err_u8.c_str());
    return nullptr;
  }
  if (ctx.has_return && ctx.ret_val) {
    return ctx.ret_val;
  }
  napi_value undef = nullptr;
  napi_get_undefined(env, &undef);
  return undef;
}

static napi_value integer_fn_trampoline(napi_env env, napi_callback_info info) {
  size_t argc = 4;
  napi_value argv[4]{};
  void *data = nullptr;
  napi_get_cb_info(env, info, &argc, argv, nullptr, &data);
  auto *entry = static_cast<NamespaceEntry *>(data);
  if (!entry || !entry->closure.int_fn) return nullptr;
  int32_t a[4] = {0, 0, 0, 0};
  size_t n = argc < 4 ? argc : 4;
  for (size_t i = 0; i < n; ++i) {
    napi_get_value_int32(env, argv[i], &a[i]);
  }
  int32_t res = entry->closure.int_fn(
      entry->closure.user_data,
      entry->closure.slot,
      entry->closure.ordinal,
      a[0],
      a[1],
      a[2],
      a[3]);
  napi_value out = nullptr;
  napi_create_int32(env, res, &out);
  return out;
}

} // namespace

extern "C" {

uint32_t hk_abi_version(void) { return HERMES_KIT_ABI_VERSION; }

uint32_t hk_hbc_bytecode_version(void) {
  return hermes::hbc::BYTECODE_VERSION;
}

int32_t hk_jit_compiled_in(void) {
#if defined(HERMESVM_ALLOW_JIT) && HERMESVM_ALLOW_JIT != 0 && \
    (defined(__aarch64__) || defined(_M_ARM64) ||            \
     ((defined(__x86_64__) || defined(_M_X64)) && !defined(_WIN32)))
#if defined(__APPLE__)
#if defined(TARGET_OS_OSX) && TARGET_OS_OSX && !(defined(TARGET_OS_MACCATALYST) && TARGET_OS_MACCATALYST)
  return 1;
#else
  return 0;
#endif
#else
  return 1;
#endif
#else
  return 0;
#endif
}

int32_t hk_runtime_new(const hk_config *cfg, hk_runtime **out_rt) {
  if (!out_rt) return HK_ERR_INVALID_ARG;
  *out_rt = nullptr;
  if (cfg && !hk_size_ok(cfg->size, HK_CONFIG_MIN_SIZE)) {
    return HK_ERR_INVALID_ARG;
  }
  try {
    uint64_t init_heap = (cfg && cfg->init_heap_bytes) ? cfg->init_heap_bytes : (32ull << 20);
    uint64_t max_heap = (cfg && cfg->max_heap_bytes) ? cfg->max_heap_bytes : (512ull << 20);
    if (init_heap > max_heap) init_heap = max_heap;
    uint32_t jit_thresh = (cfg && cfg->jit_threshold) ? cfg->jit_threshold : 32u;
    uint64_t jit_mem = (cfg && cfg->jit_memory_limit_bytes) ? cfg->jit_memory_limit_bytes : (32ull << 20);
    bool enable_jit = cfg ? (cfg->enable_jit != 0) : true;
    bool enable_ag = cfg ? (cfg->enable_async_generators != 0) : true;
    bool enable_mq = cfg ? (cfg->enable_microtask_queue != 0) : true;
    bool enable_bs = cfg ? (cfg->enable_block_scoping != 0) : true;

    auto gc_cfg = hermes::vm::GCConfig::Builder()
                      .withInitHeapSize(static_cast<hermes::vm::gcheapsize_t>(init_heap))
                      .withMaxHeapSize(static_cast<hermes::vm::gcheapsize_t>(max_heap))
                      .withOccupancyTarget(0.5)
                      .withShouldReleaseUnused(hermes::vm::kReleaseUnusedOld)
                      .build();

    auto rt_cfg = hermes::vm::RuntimeConfig::Builder()
                      .withGCConfig(gc_cfg)
                      .withES6Proxy(true)
                      .withES6BlockScoping(enable_bs)
                      .withEnableAsyncGenerators(enable_ag)
                      .withMicrotaskQueue(enable_mq)
                      .withEnableJIT(enable_jit)
                      .withJITThreshold(jit_thresh)
                      .withJITMemoryLimit(static_cast<uint32_t>(jit_mem))
                      .build();

    auto rt = std::make_unique<hk_runtime>();
    rt->owner_thread = std::this_thread::get_id();
    rt->vm = facebook::hermes::makeHermesRuntime(rt_cfg);
    if (!rt->vm) return HK_ERR_OOM;

    rt->domain = new ValueDomain();
    rt->env = hermes_napi_create_env(rt->vm->getVMRuntimeUnsafe(), &rt->napi_host);
    if (!rt->env) {
      rt->domain->release();
      return HK_ERR_OOM;
    }
    rt->domain->env = rt->env;
    *out_rt = rt.release();
    return HK_OK;
  } catch (...) {
    return HK_ERR_OOM;
  }
}

void hk_runtime_close(hk_runtime *rt) {
  if (!rt) return;
  if (!rt->closed) {
    rt->closed = true;
    if (rt->domain && rt->env) {
      std::vector<napi_ref> to_free;
      {
        std::lock_guard<std::mutex> lk(rt->domain->mu);
        rt->domain->closed = true;
        to_free.swap(rt->domain->retired_refs);
        for (hk_value *hv : rt->domain->live_list) {
          if (hv) {
            hv->valid.store(false, std::memory_order_release);
            if (hv->ref) {
              to_free.push_back(hv->ref);
              hv->ref = nullptr;
            }
          }
        }
        rt->domain->live_list.clear();
        rt->domain->env = nullptr;
      }
      for (napi_ref r : to_free) {
        if (r) napi_delete_reference(rt->env, r);
      }
      for (auto &kv : rt->napi_modules) {
        if (kv.second.cached_ref) {
          napi_delete_reference(rt->env, kv.second.cached_ref);
          kv.second.cached_ref = nullptr;
        }
      }
      rt->napi_modules.clear();
    }
    rt->env = nullptr;
    /* Destroy VM (which tears down napi_env) BEFORE freeing napi_host/rt. */
    rt->vm.reset();
    if (rt->domain) {
      rt->domain->release();
      rt->domain = nullptr;
    }
  }
  delete rt;
}

int32_t hk_runtime_is_closed(const hk_runtime *rt) {
  return (!rt || rt->closed) ? 1 : 0;
}

int32_t hk_runtime_check_owner(const hk_runtime *rt) {
  if (!rt || rt->closed) return HK_ERR_CLOSED;
  return (std::this_thread::get_id() == rt->owner_thread) ? HK_OK : HK_ERR_OWNER_THREAD;
}

void *hk_runtime_napi_env(hk_runtime *rt) {
  return (rt && !rt->closed) ? rt->env : nullptr;
}

int32_t hk_drain_microtasks(hk_runtime *rt, int32_t max_hint) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  try {
    rt->vm->drainMicrotasks(max_hint);
    return HK_OK;
  } catch (const std::exception &e) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, e.what());
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, "microtask drain exception");
  }
}

int32_t hk_collect_garbage(hk_runtime *rt) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  try {
    rt->vm->instrumentation().collectGarbage("mbt_hermes");
    return HK_OK;
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, "collectGarbage failed");
  }
}

void hk_watch_time_limit(hk_runtime *rt, uint32_t timeout_ms) {
  if (rt && !rt->closed && rt->vm) rt->vm->watchTimeLimit(timeout_ms);
}

void hk_unwatch_time_limit(hk_runtime *rt) {
  if (rt && !rt->closed && rt->vm) rt->vm->unwatchTimeLimit();
}

void hk_trigger_async_timeout(hk_runtime *rt) {
  /* Safe from any thread per IHermes::asyncTriggerTimeout contract. */
  if (rt && !rt->closed && rt->vm) rt->vm->asyncTriggerTimeout();
}

int32_t hk_last_error_code(const hk_runtime *rt) {
  return rt ? rt->last_err_code : HK_ERR_INVALID_ARG;
}

const uint16_t *hk_last_error_utf16(const hk_runtime *rt, size_t *len_out) {
  if (!rt) {
    if (len_out) *len_out = 0;
    return nullptr;
  }
  if (len_out) *len_out = rt->last_err_u16.size();
  return reinterpret_cast<const uint16_t *>(rt->last_err_u16.data());
}

const char *hk_last_error_utf8(const hk_runtime *rt, size_t *len_out) {
  if (!rt) {
    if (len_out) *len_out = 0;
    return "";
  }
  if (len_out) *len_out = rt->last_err_u8.size();
  return rt->last_err_u8.c_str();
}

void hk_clear_error(hk_runtime *rt) {
  if (rt) {
    rt->last_err_code = HK_OK;
    rt->last_err_u16.clear();
    rt->last_err_u8.clear();
  }
}

int32_t hk_compile_to_hbc(
    hk_runtime *rt,
    const uint8_t *src_utf8,
    size_t src_len,
    const char *source_url,
    uint32_t flags,
    uint8_t **hbc_out,
    size_t *hbc_len_out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!hbc_out || !hbc_len_out || (!src_utf8 && src_len > 0)) {
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "invalid compile arguments");
  }
  *hbc_out = nullptr;
  *hbc_len_out = 0;
  HandleScopeGuard scope(rt->env);
  hermes_compile_flags cf{};
  cf.struct_size = sizeof(cf);
  cf.enable_ts = (flags & HK_EVAL_TYPESCRIPT) != 0;
  cf.strict = (flags & HK_EVAL_STRICT) != 0;
  cf.optimize = (flags & HK_EVAL_OPTIMIZE) != 0;
  cf.emit_async_break_check = (flags & HK_EVAL_ASYNC_BREAK) != 0;

  /* Provide NUL-terminated buffer so hermes_compile_to_bytecode avoids copying. */
  std::vector<uint8_t> nul_buf(src_len + 1, 0);
  if (src_len > 0) std::memcpy(nul_buf.data(), src_utf8, src_len);

  napi_status st = hermes_compile_to_bytecode(
      rt->env,
      nul_buf.data(),
      nul_buf.size(),
      source_url ? source_url : "<eval>",
      &cf,
      hbc_out,
      hbc_len_out);
  if (st != napi_ok) {
    return capture_napi_error(rt, st, "hermes_compile_to_bytecode failed");
  }
  return HK_OK;
}

void hk_free_hbc(uint8_t *hbc) {
  if (hbc) hermes_free_bytecode(hbc);
}

int32_t hk_eval_utf8(
    hk_runtime *rt,
    const uint8_t *src_utf8,
    size_t src_len,
    const char *source_url,
    uint32_t flags,
    hk_value **out_opt) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!src_utf8 && src_len > 0) {
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "null source buffer");
  }
  HandleScopeGuard scope(rt->env);
  hermes_run_script_flags rf{};
  rf.struct_size = sizeof(rf);
  rf.enable_ts = (flags & HK_EVAL_TYPESCRIPT) != 0;
  rf.strict = (flags & HK_EVAL_STRICT) != 0;
  rf.persistent = false;

  auto *owned = static_cast<uint8_t *>(std::malloc(src_len + 1));
  if (!owned) return set_error_cstr(rt, HK_ERR_OOM, "source allocation failed");
  if (src_len > 0) std::memcpy(owned, src_utf8, src_len);
  owned[src_len] = 0;

  napi_value res = nullptr;
  napi_status st = hermes_run_script(
      rt->env,
      owned,
      src_len + 1,
      [](const uint8_t *p, size_t, void *) { std::free(const_cast<uint8_t *>(p)); },
      nullptr,
      source_url ? source_url : "<eval>",
      &rf,
      &res);
  if (st != napi_ok) {
    return capture_napi_error(rt, st, "hermes_run_script failed");
  }
  return box_napi_value(rt, res, out_opt);
}

int32_t hk_eval_hbc(
    hk_runtime *rt,
    const uint8_t *hbc_data,
    size_t hbc_len,
    hk_buffer_free_fn free_cb,
    void *free_hint,
    const char *source_url,
    int32_t persistent,
    hk_value **out_opt) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) {
    if (free_cb) free_cb(hbc_data, hbc_len, free_hint);
    return rc;
  }
  if (!hbc_data || hbc_len == 0) {
    if (free_cb) free_cb(hbc_data, hbc_len, free_hint);
    return set_error_cstr(rt, HK_ERR_BYTECODE, "empty bytecode buffer");
  }
  HandleScopeGuard scope(rt->env);
  hermes_bytecode_flags bf{};
  bf.struct_size = sizeof(bf);
  bf.persistent = (persistent != 0);

  BufferHint *bh = nullptr;
  void (*fin_fn)(const uint8_t *, size_t, void *) = nullptr;
  if (free_cb) {
    bh = new BufferHint{free_cb, free_hint, hbc_len};
    fin_fn = hbc_buffer_finalize;
  }
  napi_value res = nullptr;
  napi_status st = hermes_run_bytecode(
      rt->env,
      hbc_data,
      hbc_len,
      fin_fn,
      bh,
      source_url ? source_url : "<bytecode>",
      &bf,
      &res);
  if (st != napi_ok) {
    int32_t err_rc = capture_napi_error(rt, st, "hermes_run_bytecode failed");
    if (st == napi_generic_failure ||
        rt->last_err_u8.find("bytecode") != std::string::npos ||
        rt->last_err_u8.find("Bytecode") != std::string::npos ||
        rt->last_err_u8.find("magic") != std::string::npos ||
        rt->last_err_u8.find("Magic") != std::string::npos) {
      rt->last_err_code = HK_ERR_BYTECODE;
      return HK_ERR_BYTECODE;
    }
    return err_rc;
  }
  return box_napi_value(rt, res, out_opt);
}

int32_t hk_eval_sh_unit(
    hk_runtime *rt,
    hk_sh_unit_creator_fn creator,
    hk_value **out_opt) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!creator) return set_error_cstr(rt, HK_ERR_INVALID_ARG, "null SHUnitCreator");
  HandleScopeGuard scope(rt->env);
  napi_value res = nullptr;
  napi_status st = hermes_init_sh_unit(rt->env, creator, &res);
  if (st != napi_ok) {
    return capture_napi_error(rt, st, "hermes_init_sh_unit failed");
  }
  return box_napi_value(rt, res, out_opt);
}

static napi_status run_napi_module_init(
    napi_env env,
    hk_napi_init_fn init_fn,
    napi_value *exports_out) {
  napi_value exports = nullptr;
  napi_status st = napi_create_object(env, &exports);
  if (st != napi_ok) return st;
  auto typed_init = reinterpret_cast<napi_addon_register_func>(init_fn);
  napi_value returned = typed_init(env, exports);
  bool pending = false;
  napi_is_exception_pending(env, &pending);
  if (pending) return napi_pending_exception;
  if (returned) exports = returned;
  *exports_out = exports;
  return napi_ok;
}

static napi_value napi_require_callback(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value argv[1]{};
  void *data = nullptr;
  if (napi_get_cb_info(env, info, &argc, argv, nullptr, &data) != napi_ok) {
    return nullptr;
  }
  auto *rt = static_cast<hk_runtime *>(data);
  if (!rt || rt->closed) return nullptr;
  if (argc < 1) {
    napi_throw_type_error(env, "ERR_INVALID_ARG_TYPE", "requireNativeModule expects a module name string");
    return nullptr;
  }
  size_t u8_len = 0;
  if (napi_get_value_string_utf8(env, argv[0], nullptr, 0, &u8_len) != napi_ok) {
    napi_throw_type_error(env, "ERR_INVALID_ARG_TYPE", "requireNativeModule expects a string module name");
    return nullptr;
  }
  std::string mod_name(u8_len, '\0');
  napi_get_value_string_utf8(env, argv[0], mod_name.data(), u8_len + 1, &u8_len);

  auto it = rt->napi_modules.find(mod_name);
  if (it == rt->napi_modules.end()) {
    std::string msg = "Native N-API module not registered: " + mod_name;
    napi_throw_error(env, "ERR_MODULE_NOT_FOUND", msg.c_str());
    return nullptr;
  }
  NapiModuleSlot &slot = it->second;
  if (slot.cached_ref) {
    napi_value cached = nullptr;
    if (napi_get_reference_value(env, slot.cached_ref, &cached) == napi_ok && cached) {
      return cached;
    }
  }
  napi_value exports = nullptr;
  napi_status st = run_napi_module_init(env, slot.init_fn, &exports);
  if (st != napi_ok) {
    return nullptr;
  }
  napi_create_reference(env, exports, 1, &slot.cached_ref);
  return exports;
}

int32_t hk_load_napi_module(
    hk_runtime *rt,
    hk_napi_init_fn init_fn,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!init_fn || !out) return set_error_cstr(rt, HK_ERR_INVALID_ARG, "null N-API init function");
  HandleScopeGuard scope(rt->env);
  napi_value exports = nullptr;
  napi_status st = run_napi_module_init(rt->env, init_fn, &exports);
  if (st != napi_ok) {
    return capture_napi_error(rt, st, "N-API module initialization failed");
  }
  return box_napi_value(rt, exports, out);
}

int32_t hk_register_napi_module(
    hk_runtime *rt,
    const uint16_t *name_utf16,
    size_t name_len,
    hk_napi_init_fn init_fn) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!name_utf16 || name_len == 0 || !init_fn) {
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "invalid N-API module name or initializer");
  }
  std::string name_u8;
  u16_to_utf8(reinterpret_cast<const char16_t *>(name_utf16), name_len, name_u8);
  auto it = rt->napi_modules.find(name_u8);
  if (it != rt->napi_modules.end() && it->second.cached_ref) {
    napi_delete_reference(rt->env, it->second.cached_ref);
  }
  rt->napi_modules[name_u8] = NapiModuleSlot{init_fn, nullptr};
  return HK_OK;
}

int32_t hk_install_napi_require(
    hk_runtime *rt,
    const uint16_t *global_fn_utf16,
    size_t fn_len) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!global_fn_utf16 || fn_len == 0) {
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "empty require function name");
  }
  HandleScopeGuard scope(rt->env);
  std::string fn_u8;
  u16_to_utf8(reinterpret_cast<const char16_t *>(global_fn_utf16), fn_len, fn_u8);
  napi_value js_fn = nullptr;
  napi_status st = napi_create_function(
      rt->env, fn_u8.c_str(), fn_u8.size(), napi_require_callback, rt, &js_fn);
  if (st != napi_ok) return capture_napi_error(rt, st, "create requireNativeModule failed");
  napi_value g = nullptr, key = nullptr;
  napi_get_global(rt->env, &g);
  napi_create_string_utf16(
      rt->env, reinterpret_cast<const char16_t *>(global_fn_utf16), fn_len, &key);
  st = napi_set_property(rt->env, g, key, js_fn);
  if (st != napi_ok) return capture_napi_error(rt, st, "install requireNativeModule failed");
  return HK_OK;
}

int32_t hk_dlopen_napi_addon(
    hk_runtime *rt,
    const char *library_path,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!library_path || !library_path[0] || !out) {
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "empty N-API addon path");
  }
  HandleScopeGuard scope(rt->env);
  napi_value exports = nullptr;
  napi_status st = hermes_napi_load_module(rt->env, library_path, &exports);
  if (st != napi_ok) {
    return capture_napi_error(rt, st, "hermes_napi_load_module failed");
  }
  return box_napi_value(rt, exports, out);
}

int32_t hk_value_undefined(hk_runtime *rt, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value v = nullptr;
  napi_get_undefined(rt->env, &v);
  return box_napi_value(rt, v, out);
}

int32_t hk_value_null(hk_runtime *rt, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value v = nullptr;
  napi_get_null(rt->env, &v);
  return box_napi_value(rt, v, out);
}

int32_t hk_value_from_bool(hk_runtime *rt, int32_t b, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value v = nullptr;
  napi_get_boolean(rt->env, b != 0, &v);
  return box_napi_value(rt, v, out);
}

int32_t hk_value_from_f64(hk_runtime *rt, double n, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value v = nullptr;
  napi_create_double(rt->env, n, &v);
  return box_napi_value(rt, v, out);
}

int32_t hk_value_from_i32(hk_runtime *rt, int32_t n, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value v = nullptr;
  napi_create_int32(rt->env, n, &v);
  return box_napi_value(rt, v, out);
}

int32_t hk_value_from_i64(hk_runtime *rt, int64_t n, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value v = nullptr;
  napi_create_bigint_int64(rt->env, n, &v);
  return box_napi_value(rt, v, out);
}

int32_t hk_value_from_utf16(
    hk_runtime *rt,
    const uint16_t *chars,
    size_t len,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  static const char16_t kEmpty = 0;
  const char16_t *ptr = len ? reinterpret_cast<const char16_t *>(chars) : &kEmpty;
  napi_value v = nullptr;
  napi_status st = napi_create_string_utf16(rt->env, ptr, len, &v);
  if (st != napi_ok) return capture_napi_error(rt, st, "napi_create_string_utf16 failed");
  return box_napi_value(rt, v, out);
}

int32_t hk_value_from_utf8(
    hk_runtime *rt,
    const char *chars,
    size_t len,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value v = nullptr;
  napi_status st = napi_create_string_utf8(rt->env, chars ? chars : "", len, &v);
  if (st != napi_ok) return capture_napi_error(rt, st, "napi_create_string_utf8 failed");
  return box_napi_value(rt, v, out);
}

int32_t hk_value_from_bytes(
    hk_runtime *rt,
    const uint8_t *data,
    size_t len,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  void *dst = nullptr;
  napi_value ab = nullptr;
  napi_status st = napi_create_arraybuffer(rt->env, len, &dst, &ab);
  if (st != napi_ok) return capture_napi_error(rt, st, "napi_create_arraybuffer failed");
  if (len > 0 && data && dst) std::memcpy(dst, data, len);
  return box_napi_value(rt, ab, out);
}

int32_t hk_value_from_external_bytes(
    hk_runtime *rt,
    uint8_t *data,
    size_t len,
    hk_buffer_free_fn free_cb,
    void *free_hint,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) {
    if (free_cb) free_cb(data, len, free_hint);
    return rc;
  }
  HandleScopeGuard scope(rt->env);
  auto *bh = free_cb ? new BufferHint{free_cb, free_hint, len} : nullptr;
  napi_value ab = nullptr;
  napi_status st = napi_create_external_arraybuffer(
      rt->env,
      data,
      len,
      bh ? external_ab_finalize : nullptr,
      bh,
      &ab);
  if (st != napi_ok) {
    if (bh) {
      if (bh->free_cb) bh->free_cb(data, len, bh->hint);
      delete bh;
    }
    return capture_napi_error(rt, st, "napi_create_external_arraybuffer failed");
  }
  return box_napi_value(rt, ab, out);
}

int32_t hk_value_clone(hk_runtime *rt, const hk_value *val, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  return box_napi_value(rt, nv, out);
}

int32_t hk_value_release(hk_runtime *rt, hk_value *val) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!val || val->owner_rt != rt) {
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "invalid value handle");
  }
  napi_ref to_del = nullptr;
  {
    std::lock_guard<std::mutex> lk(val->domain->mu);
    if (!val->valid.exchange(false, std::memory_order_acq_rel)) {
      return HK_OK;
    }
    to_del = val->ref;
    val->ref = nullptr;
    if (!val->domain->closed && val->live_index < val->domain->live_list.size() &&
        val->domain->live_list[val->live_index] == val) {
      hk_value *back = val->domain->live_list.back();
      val->domain->live_list[val->live_index] = back;
      back->live_index = val->live_index;
      val->domain->live_list.pop_back();
    }
  }
  if (to_del && rt->env) {
    napi_delete_reference(rt->env, to_del);
  }
  return HK_OK;
}

void hk_value_retire(hk_value *val) {
  if (!val) return;
  if (val->shell_retired.exchange(true, std::memory_order_acq_rel)) {
    return;
  }
  ValueDomain *dom = val->domain;
  if (dom) {
    {
      std::lock_guard<std::mutex> lk(dom->mu);
      val->valid.store(false, std::memory_order_release);
      if (!dom->closed) {
        if (val->ref) {
          dom->retired_refs.push_back(val->ref);
          val->ref = nullptr;
        }
        if (val->live_index < dom->live_list.size() &&
            dom->live_list[val->live_index] == val) {
          hk_value *back = dom->live_list.back();
          dom->live_list[val->live_index] = back;
          back->live_index = val->live_index;
          dom->live_list.pop_back();
        }
      } else {
        val->ref = nullptr;
      }
    }
    dom->release();
  }
  delete val;
}

int32_t hk_value_is_valid(const hk_value *val) {
  return (val && val->valid.load(std::memory_order_acquire)) ? 1 : 0;
}

size_t hk_live_value_count(const hk_runtime *rt) {
  if (!rt || rt->closed || !rt->domain) return 0;
  drain_retired_on_owner(const_cast<hk_runtime *>(rt));
  std::lock_guard<std::mutex> lk(rt->domain->mu);
  return rt->domain->live_list.size();
}

int32_t hk_value_typeof(hk_runtime *rt, const hk_value *val, int32_t *type_out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!type_out) return set_error_cstr(rt, HK_ERR_INVALID_ARG, "null type_out");
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  napi_valuetype nt = napi_undefined;
  napi_typeof(rt->env, nv, &nt);
  switch (nt) {
    case napi_undefined: *type_out = HK_TYPE_UNDEFINED; break;
    case napi_null:      *type_out = HK_TYPE_NULL; break;
    case napi_boolean:   *type_out = HK_TYPE_BOOL; break;
    case napi_number:    *type_out = HK_TYPE_NUMBER; break;
    case napi_string:    *type_out = HK_TYPE_STRING; break;
    case napi_symbol:    *type_out = HK_TYPE_SYMBOL; break;
    case napi_object:    *type_out = HK_TYPE_OBJECT; break;
    case napi_function:  *type_out = HK_TYPE_FUNCTION; break;
    case napi_bigint:    *type_out = HK_TYPE_BIGINT; break;
    case napi_external:  *type_out = HK_TYPE_EXTERNAL; break;
    default:             *type_out = HK_TYPE_UNDEFINED; break;
  }
  return HK_OK;
}

int32_t hk_value_is_array(hk_runtime *rt, const hk_value *val, int32_t *out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  bool res = false;
  napi_is_array(rt->env, nv, &res);
  if (out) *out = res ? 1 : 0;
  return HK_OK;
}

int32_t hk_value_is_bytes_view(hk_runtime *rt, const hk_value *val, int32_t *out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  if (out) *out = inspect_bytes_view(rt->env, nv, nullptr, nullptr) ? 1 : 0;
  return HK_OK;
}

int32_t hk_value_to_bool(hk_runtime *rt, const hk_value *val, int32_t *out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  bool b = false;
  napi_status st = napi_get_value_bool(rt->env, nv, &b);
  if (st != napi_ok) return capture_napi_error(rt, st, "expected boolean");
  if (out) *out = b ? 1 : 0;
  return HK_OK;
}

int32_t hk_value_to_f64(hk_runtime *rt, const hk_value *val, double *out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  double d = 0.0;
  napi_status st = napi_get_value_double(rt->env, nv, &d);
  if (st != napi_ok) return capture_napi_error(rt, st, "expected number");
  if (out) *out = d;
  return HK_OK;
}

int32_t hk_value_to_i32(hk_runtime *rt, const hk_value *val, int32_t *out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  int32_t v = 0;
  napi_status st = napi_get_value_int32(rt->env, nv, &v);
  if (st != napi_ok) return capture_napi_error(rt, st, "expected int32 number");
  if (out) *out = v;
  return HK_OK;
}

int32_t hk_value_to_i64(hk_runtime *rt, const hk_value *val, int64_t *out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  napi_valuetype nt = napi_undefined;
  napi_typeof(rt->env, nv, &nt);
  if (nt == napi_bigint) {
    int64_t v = 0;
    bool lossless = false;
    napi_status st = napi_get_value_bigint_int64(rt->env, nv, &v, &lossless);
    if (st != napi_ok) return capture_napi_error(rt, st, "expected bigint");
    if (out) *out = v;
    return HK_OK;
  }
  int64_t v = 0;
  napi_status st = napi_get_value_int64(rt->env, nv, &v);
  if (st != napi_ok) return capture_napi_error(rt, st, "expected number or bigint");
  if (out) *out = v;
  return HK_OK;
}

int32_t hk_value_utf16_len(hk_runtime *rt, const hk_value *val, size_t *len_out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  size_t len = 0;
  napi_status st = napi_get_value_string_utf16(rt->env, nv, nullptr, 0, &len);
  if (st != napi_ok) return capture_napi_error(rt, st, "expected string");
  if (len_out) *len_out = len;
  return HK_OK;
}

int32_t hk_value_copy_utf16(
    hk_runtime *rt,
    const hk_value *val,
    uint16_t *dst,
    size_t dst_units,
    size_t *copied_out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  size_t copied = 0;
  napi_status st = napi_get_value_string_utf16(
      rt->env, nv, reinterpret_cast<char16_t *>(dst), dst_units, &copied);
  if (st != napi_ok) return capture_napi_error(rt, st, "expected string");
  if (copied_out) *copied_out = copied;
  return HK_OK;
}

int32_t hk_value_bytes_view(
    hk_runtime *rt,
    const hk_value *val,
    const uint8_t **ptr_out,
    size_t *len_out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  uint8_t *ptr = nullptr;
  size_t len = 0;
  if (!inspect_bytes_view(rt->env, nv, &ptr, &len)) {
    return set_error_cstr(rt, HK_ERR_TYPE, "expected ArrayBuffer, TypedArray, or DataView");
  }
  if (ptr_out) *ptr_out = ptr;
  if (len_out) *len_out = len;
  return HK_OK;
}

int32_t hk_global(hk_runtime *rt, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value g = nullptr;
  napi_status st = napi_get_global(rt->env, &g);
  if (st != napi_ok) return capture_napi_error(rt, st, "napi_get_global failed");
  return box_napi_value(rt, g, out);
}

int32_t hk_new_object(hk_runtime *rt, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value o = nullptr;
  napi_status st = napi_create_object(rt->env, &o);
  if (st != napi_ok) return capture_napi_error(rt, st, "napi_create_object failed");
  return box_napi_value(rt, o, out);
}

int32_t hk_new_array(hk_runtime *rt, size_t len, hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value a = nullptr;
  napi_status st = napi_create_array_with_length(rt->env, len, &a);
  if (st != napi_ok) return capture_napi_error(rt, st, "napi_create_array_with_length failed");
  return box_napi_value(rt, a, out);
}

int32_t hk_get_prop_utf16(
    hk_runtime *rt,
    const hk_value *obj,
    const uint16_t *key,
    size_t key_len,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value no = nullptr;
  rc = unbox_napi_value(rt, obj, &no);
  if (rc != HK_OK) return rc;
  static const char16_t kEmpty = 0;
  napi_value nk = nullptr;
  napi_status st = napi_create_string_utf16(
      rt->env, key_len ? reinterpret_cast<const char16_t *>(key) : &kEmpty, key_len, &nk);
  if (st != napi_ok) return capture_napi_error(rt, st, "invalid property key");
  napi_value res = nullptr;
  st = napi_get_property(rt->env, no, nk, &res);
  if (st != napi_ok) return capture_napi_error(rt, st, "get_property failed");
  return box_napi_value(rt, res, out);
}

int32_t hk_set_prop_utf16(
    hk_runtime *rt,
    const hk_value *obj,
    const uint16_t *key,
    size_t key_len,
    const hk_value *val) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value no = nullptr, nv = nullptr;
  rc = unbox_napi_value(rt, obj, &no);
  if (rc != HK_OK) return rc;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  static const char16_t kEmpty = 0;
  napi_value nk = nullptr;
  napi_status st = napi_create_string_utf16(
      rt->env, key_len ? reinterpret_cast<const char16_t *>(key) : &kEmpty, key_len, &nk);
  if (st != napi_ok) return capture_napi_error(rt, st, "invalid property key");
  st = napi_set_property(rt->env, no, nk, nv);
  if (st != napi_ok) return capture_napi_error(rt, st, "set_property failed");
  return HK_OK;
}

int32_t hk_has_prop_utf16(
    hk_runtime *rt,
    const hk_value *obj,
    const uint16_t *key,
    size_t key_len,
    int32_t *out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value no = nullptr;
  rc = unbox_napi_value(rt, obj, &no);
  if (rc != HK_OK) return rc;
  static const char16_t kEmpty = 0;
  napi_value nk = nullptr;
  napi_status st = napi_create_string_utf16(
      rt->env, key_len ? reinterpret_cast<const char16_t *>(key) : &kEmpty, key_len, &nk);
  if (st != napi_ok) return capture_napi_error(rt, st, "invalid property key");
  bool has = false;
  st = napi_has_property(rt->env, no, nk, &has);
  if (st != napi_ok) return capture_napi_error(rt, st, "has_property failed");
  if (out) *out = has ? 1 : 0;
  return HK_OK;
}

int32_t hk_delete_prop_utf16(
    hk_runtime *rt,
    const hk_value *obj,
    const uint16_t *key,
    size_t key_len,
    int32_t *out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value no = nullptr;
  rc = unbox_napi_value(rt, obj, &no);
  if (rc != HK_OK) return rc;
  static const char16_t kEmpty = 0;
  napi_value nk = nullptr;
  napi_status st = napi_create_string_utf16(
      rt->env, key_len ? reinterpret_cast<const char16_t *>(key) : &kEmpty, key_len, &nk);
  if (st != napi_ok) return capture_napi_error(rt, st, "invalid property key");
  bool deleted = false;
  st = napi_delete_property(rt->env, no, nk, &deleted);
  if (st != napi_ok) return capture_napi_error(rt, st, "delete_property failed");
  if (out) *out = deleted ? 1 : 0;
  return HK_OK;
}

int32_t hk_array_length(hk_runtime *rt, const hk_value *arr, uint32_t *len_out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value na = nullptr;
  rc = unbox_napi_value(rt, arr, &na);
  if (rc != HK_OK) return rc;
  uint32_t len = 0;
  napi_status st = napi_get_array_length(rt->env, na, &len);
  if (st != napi_ok) return capture_napi_error(rt, st, "get_array_length failed");
  if (len_out) *len_out = len;
  return HK_OK;
}

int32_t hk_get_elem(
    hk_runtime *rt,
    const hk_value *arr,
    uint32_t index,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value na = nullptr;
  rc = unbox_napi_value(rt, arr, &na);
  if (rc != HK_OK) return rc;
  napi_value elem = nullptr;
  napi_status st = napi_get_element(rt->env, na, index, &elem);
  if (st != napi_ok) return capture_napi_error(rt, st, "get_element failed");
  return box_napi_value(rt, elem, out);
}

int32_t hk_set_elem(
    hk_runtime *rt,
    const hk_value *arr,
    uint32_t index,
    const hk_value *val) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value na = nullptr, nv = nullptr;
  rc = unbox_napi_value(rt, arr, &na);
  if (rc != HK_OK) return rc;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  napi_status st = napi_set_element(rt->env, na, index, nv);
  if (st != napi_ok) return capture_napi_error(rt, st, "set_element failed");
  return HK_OK;
}

int32_t hk_call(
    hk_runtime *rt,
    const hk_value *fn,
    const hk_value *this_opt,
    hk_value *const *argv,
    size_t argc,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nfn = nullptr;
  rc = unbox_napi_value(rt, fn, &nfn);
  if (rc != HK_OK) return rc;
  napi_value recv = nullptr;
  if (this_opt) {
    rc = unbox_napi_value(rt, this_opt, &recv);
    if (rc != HK_OK) return rc;
  } else {
    napi_get_undefined(rt->env, &recv);
  }
  napi_value stack_args[16];
  std::vector<napi_value> heap_args;
  napi_value *nargs = stack_args;
  if (argc > 16) {
    heap_args.resize(argc);
    nargs = heap_args.data();
  }
  for (size_t i = 0; i < argc; ++i) {
    rc = unbox_napi_value(rt, argv[i], &nargs[i]);
    if (rc != HK_OK) return rc;
  }
  napi_value res = nullptr;
  napi_status st = napi_call_function(rt->env, recv, nfn, argc, argc ? nargs : nullptr, &res);
  if (st != napi_ok) return capture_napi_error(rt, st, "call_function failed");
  return box_napi_value(rt, res, out);
}

int32_t hk_call_global_utf16(
    hk_runtime *rt,
    const uint16_t *name,
    size_t name_len,
    hk_value *const *argv,
    size_t argc,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value g = nullptr;
  napi_get_global(rt->env, &g);
  static const char16_t kEmpty = 0;
  napi_value nk = nullptr;
  napi_status st = napi_create_string_utf16(
      rt->env, name_len ? reinterpret_cast<const char16_t *>(name) : &kEmpty, name_len, &nk);
  if (st != napi_ok) return capture_napi_error(rt, st, "invalid function name");
  napi_value nfn = nullptr;
  st = napi_get_property(rt->env, g, nk, &nfn);
  if (st != napi_ok) return capture_napi_error(rt, st, "get global function failed");
  napi_valuetype fn_t = napi_undefined;
  napi_typeof(rt->env, nfn, &fn_t);
  if (fn_t != napi_function) {
    return set_error_cstr(rt, HK_ERR_TYPE, "global property is not a function");
  }
  napi_value stack_args[16];
  std::vector<napi_value> heap_args;
  napi_value *nargs = stack_args;
  if (argc > 16) {
    heap_args.resize(argc);
    nargs = heap_args.data();
  }
  for (size_t i = 0; i < argc; ++i) {
    rc = unbox_napi_value(rt, argv[i], &nargs[i]);
    if (rc != HK_OK) return rc;
  }
  napi_value res = nullptr;
  st = napi_call_function(rt->env, g, nfn, argc, argc ? nargs : nullptr, &res);
  if (st != napi_ok) return capture_napi_error(rt, st, "call global function failed");
  return box_napi_value(rt, res, out);
}

int32_t hk_call_i32_2(
    hk_runtime *rt,
    const hk_value *fn,
    int32_t a,
    int32_t b,
    int32_t *out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nfn = nullptr;
  rc = unbox_napi_value(rt, fn, &nfn);
  if (rc != HK_OK) return rc;
  napi_value recv = nullptr;
  napi_get_undefined(rt->env, &recv);
  napi_value argv[2]{};
  napi_create_int32(rt->env, a, &argv[0]);
  napi_create_int32(rt->env, b, &argv[1]);
  napi_value res = nullptr;
  napi_status st = napi_call_function(rt->env, recv, nfn, 2, argv, &res);
  if (st != napi_ok) return capture_napi_error(rt, st, "call_i32_2 failed");
  int32_t rv = 0;
  st = napi_get_value_int32(rt->env, res, &rv);
  if (st != napi_ok) return capture_napi_error(rt, st, "expected int32 return from call_i32_2");
  if (out) *out = rv;
  return HK_OK;
}

int32_t hk_value_from_f64_array(
    hk_runtime *rt,
    const double *vals,
    size_t count,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value arr = nullptr;
  napi_status st = napi_create_array_with_length(rt->env, count, &arr);
  if (st != napi_ok) return capture_napi_error(rt, st, "create f64 array failed");
  for (size_t i = 0; i < count; ++i) {
    napi_value elem = nullptr;
    napi_create_double(rt->env, vals ? vals[i] : 0.0, &elem);
    napi_set_element(rt->env, arr, static_cast<uint32_t>(i), elem);
  }
  return box_napi_value(rt, arr, out);
}

int32_t hk_json_stringify(hk_runtime *rt, const hk_value *val, hk_value **out_str) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  napi_value nv = nullptr;
  rc = unbox_napi_value(rt, val, &nv);
  if (rc != HK_OK) return rc;
  napi_value g = nullptr, json_obj = nullptr, fn = nullptr, res = nullptr;
  napi_get_global(rt->env, &g);
  napi_get_named_property(rt->env, g, "JSON", &json_obj);
  napi_get_named_property(rt->env, json_obj, "stringify", &fn);
  napi_status st = napi_call_function(rt->env, json_obj, fn, 1, &nv, &res);
  if (st != napi_ok) return capture_napi_error(rt, st, "JSON.stringify failed");
  return box_napi_value(rt, res, out_str);
}

int32_t hk_json_parse(
    hk_runtime *rt,
    const uint16_t *json_utf16,
    size_t len,
    hk_value **out_val) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  HandleScopeGuard scope(rt->env);
  static const char16_t kEmpty = 0;
  napi_value s = nullptr;
  napi_status st = napi_create_string_utf16(
      rt->env, len ? reinterpret_cast<const char16_t *>(json_utf16) : &kEmpty, len, &s);
  if (st != napi_ok) return capture_napi_error(rt, st, "invalid JSON string");
  napi_value g = nullptr, json_obj = nullptr, fn = nullptr, res = nullptr;
  napi_get_global(rt->env, &g);
  napi_get_named_property(rt->env, g, "JSON", &json_obj);
  napi_get_named_property(rt->env, json_obj, "parse", &fn);
  st = napi_call_function(rt->env, json_obj, fn, 1, &s, &res);
  if (st != napi_ok) return capture_napi_error(rt, st, "JSON.parse failed");
  return box_napi_value(rt, res, out_val);
}

int32_t hk_create_function_utf16(
    hk_runtime *rt,
    const uint16_t *name,
    size_t name_len,
    hk_host_fn fn,
    void *user_data,
    hk_finalizer_fn finalize_user_data,
    hk_value **out_fn) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) {
    if (finalize_user_data) finalize_user_data(user_data);
    return rc;
  }
  if (!fn || !out_fn) {
    if (finalize_user_data) finalize_user_data(user_data);
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "null host function");
  }
  HandleScopeGuard scope(rt->env);
  std::string name_u8;
  if (name && name_len > 0) {
    u16_to_utf8(reinterpret_cast<const char16_t *>(name), name_len, name_u8);
  }
  auto *cb = new CallbackClosure();
  cb->rt = rt;
  cb->user_data = user_data;
  cb->finalize_fn = finalize_user_data;
  cb->host_fn = fn;

  napi_value js_fn = nullptr;
  napi_status st = napi_create_function(
      rt->env, name_u8.c_str(), name_u8.size(), host_fn_trampoline, cb, &js_fn);
  if (st != napi_ok) {
    host_closure_finalize(rt->env, cb, nullptr);
    return capture_napi_error(rt, st, "napi_create_function failed");
  }
  st = napi_add_finalizer(rt->env, js_fn, cb, host_closure_finalize, nullptr, nullptr);
  if (st != napi_ok) {
    host_closure_finalize(rt->env, cb, nullptr);
    return capture_napi_error(rt, st, "napi_add_finalizer failed");
  }
  return box_napi_value(rt, js_fn, out_fn);
}

static int32_t parse_packed_ops(
    const char *ops_nul_packed,
    size_t ops_bytes_len,
    int32_t op_count,
    std::vector<std::string> &out) {
  if (op_count < 0 || (!ops_nul_packed && ops_bytes_len > 0)) return -1;
  out.clear();
  out.reserve(static_cast<size_t>(op_count));
  size_t pos = 0;
  for (int32_t i = 0; i < op_count; ++i) {
    if (pos > ops_bytes_len) return -1;
    const void *nul = std::memchr(ops_nul_packed + pos, '\0', ops_bytes_len - pos);
    size_t end = nul ? static_cast<size_t>(static_cast<const char *>(nul) - ops_nul_packed)
                     : ops_bytes_len;
    if (end == pos) return -1;
    out.emplace_back(ops_nul_packed + pos, end - pos);
    pos = end + 1;
  }
  return 0;
}

int32_t hk_install_namespace(
    hk_runtime *rt,
    const hk_value *target_opt,
    const uint16_t *ns_utf16,
    size_t ns_len,
    const char *ops_nul_packed,
    size_t ops_bytes_len,
    int32_t op_count,
    int32_t slot,
    hk_namespace_fn fn,
    void *user_data,
    hk_finalizer_fn finalize_user_data) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) {
    if (finalize_user_data) finalize_user_data(user_data);
    return rc;
  }
  std::vector<std::string> ops;
  if (!fn || ns_len == 0 || parse_packed_ops(ops_nul_packed, ops_bytes_len, op_count, ops) != 0) {
    if (finalize_user_data) finalize_user_data(user_data);
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "invalid namespace or op list");
  }
  HandleScopeGuard scope(rt->env);
  napi_value target = nullptr;
  if (target_opt) {
    rc = unbox_napi_value(rt, target_opt, &target);
    if (rc != HK_OK) {
      if (finalize_user_data) finalize_user_data(user_data);
      return rc;
    }
  } else {
    napi_get_global(rt->env, &target);
  }
  napi_value ns_obj = nullptr;
  if (napi_create_object(rt->env, &ns_obj) != napi_ok) {
    if (finalize_user_data) finalize_user_data(user_data);
    return set_error_cstr(rt, HK_ERR_OOM, "failed to create namespace object");
  }
  SharedUserData *shared = nullptr;
  if (finalize_user_data) {
    shared = new SharedUserData();
    shared->refs.store(1, std::memory_order_relaxed);
    shared->user_data = user_data;
    shared->finalize_fn = finalize_user_data;
  }
  for (int32_t i = 0; i < op_count; ++i) {
    auto *entry = new NamespaceEntry();
    entry->closure.rt = rt;
    entry->closure.user_data = user_data;
    entry->closure.ns_fn = fn;
    entry->closure.slot = slot;
    entry->closure.ordinal = i;
    entry->shared = shared;
    if (shared) shared->refs.fetch_add(1, std::memory_order_relaxed);

    napi_value js_fn = nullptr;
    napi_status st = napi_create_function(
        rt->env,
        ops[static_cast<size_t>(i)].c_str(),
        ops[static_cast<size_t>(i)].size(),
        host_fn_trampoline,
        &entry->closure,
        &js_fn);
    if (st != napi_ok) {
      ns_entry_finalize(rt->env, entry, nullptr);
      if (shared) shared->release_one();
      return capture_napi_error(rt, st, "napi_create_function failed");
    }
    napi_add_finalizer(rt->env, js_fn, entry, ns_entry_finalize, nullptr, nullptr);
    st = napi_set_named_property(rt->env, ns_obj, ops[static_cast<size_t>(i)].c_str(), js_fn);
    if (st != napi_ok) {
      if (shared) shared->release_one();
      return capture_napi_error(rt, st, "set namespace op failed");
    }
  }
  napi_value ns_key = nullptr;
  napi_status st = napi_create_string_utf16(
      rt->env, reinterpret_cast<const char16_t *>(ns_utf16), ns_len, &ns_key);
  if (st == napi_ok) {
    st = napi_set_property(rt->env, target, ns_key, ns_obj);
  }
  if (shared) shared->release_one();
  if (st != napi_ok) {
    return capture_napi_error(rt, st, "attach namespace failed");
  }
  return HK_OK;
}

int32_t hk_install_integers(
    hk_runtime *rt,
    const uint16_t *ns_utf16,
    size_t ns_len,
    const char *ops_nul_packed,
    size_t ops_bytes_len,
    int32_t op_count,
    int32_t slot,
    hk_integer_fn fn,
    void *user_data,
    hk_finalizer_fn finalize_user_data) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) {
    if (finalize_user_data) finalize_user_data(user_data);
    return rc;
  }
  std::vector<std::string> ops;
  if (!fn || ns_len == 0 || parse_packed_ops(ops_nul_packed, ops_bytes_len, op_count, ops) != 0) {
    if (finalize_user_data) finalize_user_data(user_data);
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "invalid integer namespace");
  }
  HandleScopeGuard scope(rt->env);
  napi_value g = nullptr, ns_obj = nullptr;
  napi_get_global(rt->env, &g);
  napi_create_object(rt->env, &ns_obj);
  SharedUserData *shared = nullptr;
  if (finalize_user_data) {
    shared = new SharedUserData();
    shared->refs.store(1, std::memory_order_relaxed);
    shared->user_data = user_data;
    shared->finalize_fn = finalize_user_data;
  }
  for (int32_t i = 0; i < op_count; ++i) {
    auto *entry = new NamespaceEntry();
    entry->closure.rt = rt;
    entry->closure.user_data = user_data;
    entry->closure.int_fn = fn;
    entry->closure.slot = slot;
    entry->closure.ordinal = i;
    entry->shared = shared;
    if (shared) shared->refs.fetch_add(1, std::memory_order_relaxed);
    napi_value js_fn = nullptr;
    napi_status st = napi_create_function(
        rt->env,
        ops[static_cast<size_t>(i)].c_str(),
        ops[static_cast<size_t>(i)].size(),
        integer_fn_trampoline,
        entry,
        &js_fn);
    if (st != napi_ok) {
      ns_entry_finalize(rt->env, entry, nullptr);
      if (shared) shared->release_one();
      return capture_napi_error(rt, st, "create integer fn failed");
    }
    napi_add_finalizer(rt->env, js_fn, entry, ns_entry_finalize, nullptr, nullptr);
    napi_set_named_property(rt->env, ns_obj, ops[static_cast<size_t>(i)].c_str(), js_fn);
  }
  napi_value ns_key = nullptr;
  napi_create_string_utf16(
      rt->env, reinterpret_cast<const char16_t *>(ns_utf16), ns_len, &ns_key);
  napi_status st = napi_set_property(rt->env, g, ns_key, ns_obj);
  if (shared) shared->release_one();
  if (st != napi_ok) return capture_napi_error(rt, st, "attach integer namespace failed");
  return HK_OK;
}

hk_runtime *hk_call_runtime(hk_call_context *ctx) { return ctx ? ctx->rt : nullptr; }
size_t hk_call_argc(const hk_call_context *ctx) { return ctx ? ctx->argc : 0; }

int32_t hk_call_arg_typeof(hk_call_context *ctx, size_t index, int32_t *type_out) {
  if (!ctx || !type_out) return HK_ERR_INVALID_ARG;
  if (index >= ctx->argc) {
    *type_out = HK_TYPE_UNDEFINED;
    return HK_OK;
  }
  napi_valuetype nt = napi_undefined;
  napi_typeof(ctx->env, ctx->argv[index], &nt);
  switch (nt) {
    case napi_undefined: *type_out = HK_TYPE_UNDEFINED; break;
    case napi_null:      *type_out = HK_TYPE_NULL; break;
    case napi_boolean:   *type_out = HK_TYPE_BOOL; break;
    case napi_number:    *type_out = HK_TYPE_NUMBER; break;
    case napi_string:    *type_out = HK_TYPE_STRING; break;
    case napi_symbol:    *type_out = HK_TYPE_SYMBOL; break;
    case napi_object:    *type_out = HK_TYPE_OBJECT; break;
    case napi_function:  *type_out = HK_TYPE_FUNCTION; break;
    case napi_bigint:    *type_out = HK_TYPE_BIGINT; break;
    case napi_external:  *type_out = HK_TYPE_EXTERNAL; break;
    default:             *type_out = HK_TYPE_UNDEFINED; break;
  }
  return HK_OK;
}

int32_t hk_call_arg_is_bytes_view(hk_call_context *ctx, size_t index, int32_t *out) {
  if (!ctx || !out) return HK_ERR_INVALID_ARG;
  if (index >= ctx->argc) {
    *out = 0;
    return HK_OK;
  }
  *out = inspect_bytes_view(ctx->env, ctx->argv[index], nullptr, nullptr) ? 1 : 0;
  return HK_OK;
}

int32_t hk_call_arg_bool(hk_call_context *ctx, size_t index, int32_t *out) {
  if (!ctx || !out || index >= ctx->argc) return HK_ERR_INVALID_ARG;
  bool b = false;
  if (napi_get_value_bool(ctx->env, ctx->argv[index], &b) != napi_ok) return HK_ERR_TYPE;
  *out = b ? 1 : 0;
  return HK_OK;
}

int32_t hk_call_arg_f64(hk_call_context *ctx, size_t index, double *out) {
  if (!ctx || !out || index >= ctx->argc) return HK_ERR_INVALID_ARG;
  if (napi_get_value_double(ctx->env, ctx->argv[index], out) != napi_ok) return HK_ERR_TYPE;
  return HK_OK;
}

int32_t hk_call_arg_i32(hk_call_context *ctx, size_t index, int32_t *out) {
  if (!ctx || !out || index >= ctx->argc) return HK_ERR_INVALID_ARG;
  if (napi_get_value_int32(ctx->env, ctx->argv[index], out) != napi_ok) return HK_ERR_TYPE;
  return HK_OK;
}

int32_t hk_call_arg_utf16_len(hk_call_context *ctx, size_t index, size_t *len_out) {
  if (!ctx || !len_out || index >= ctx->argc) return HK_ERR_INVALID_ARG;
  if (napi_get_value_string_utf16(ctx->env, ctx->argv[index], nullptr, 0, len_out) != napi_ok) {
    return HK_ERR_TYPE;
  }
  return HK_OK;
}

int32_t hk_call_arg_copy_utf16(
    hk_call_context *ctx,
    size_t index,
    uint16_t *dst,
    size_t dst_units,
    size_t *copied_out) {
  if (!ctx || index >= ctx->argc) return HK_ERR_INVALID_ARG;
  size_t copied = 0;
  if (napi_get_value_string_utf16(
          ctx->env, ctx->argv[index], reinterpret_cast<char16_t *>(dst), dst_units, &copied) !=
      napi_ok) {
    return HK_ERR_TYPE;
  }
  if (copied_out) *copied_out = copied;
  return HK_OK;
}

int32_t hk_call_arg_bytes_view(
    hk_call_context *ctx,
    size_t index,
    const uint8_t **ptr_out,
    size_t *len_out) {
  if (!ctx || index >= ctx->argc) return HK_ERR_INVALID_ARG;
  uint8_t *ptr = nullptr;
  size_t len = 0;
  if (!inspect_bytes_view(ctx->env, ctx->argv[index], &ptr, &len)) return HK_ERR_TYPE;
  if (ptr_out) *ptr_out = ptr;
  if (len_out) *len_out = len;
  return HK_OK;
}

int32_t hk_call_arg_byte_length(
    hk_call_context *ctx,
    size_t index,
    size_t *len_out) {
  if (!ctx || !len_out || index >= ctx->argc) return HK_ERR_INVALID_ARG;
  uint8_t *ptr = nullptr;
  size_t len = 0;
  if (!inspect_bytes_view(ctx->env, ctx->argv[index], &ptr, &len)) return HK_ERR_TYPE;
  *len_out = len;
  return HK_OK;
}

int32_t hk_call_arg_is_holt_admitted(
    hk_call_context *ctx,
    size_t index,
    int32_t *out) {
  if (!ctx || !out) return HK_ERR_INVALID_ARG;
  if (index >= ctx->argc) {
    *out = 1;
    return HK_OK;
  }
  napi_valuetype nt = napi_undefined;
  napi_typeof(ctx->env, ctx->argv[index], &nt);
  switch (nt) {
    case napi_undefined:
    case napi_null:
    case napi_boolean:
    case napi_number:
    case napi_string:
      *out = 1;
      return HK_OK;
    case napi_object:
      *out = inspect_bytes_view(ctx->env, ctx->argv[index], nullptr, nullptr) ? 1 : 0;
      return HK_OK;
    default:
      *out = 0;
      return HK_OK;
  }
}

int32_t hk_call_arg_copy_into_bytes(
    hk_call_context *ctx,
    size_t index,
    const uint8_t *src,
    size_t len) {
  if (!ctx || index >= ctx->argc || (!src && len > 0)) return HK_ERR_INVALID_ARG;
  uint8_t *dst = nullptr;
  size_t cap = 0;
  if (!inspect_bytes_view(ctx->env, ctx->argv[index], &dst, &cap)) return HK_ERR_TYPE;
  if (len > cap) return HK_ERR_INVALID_ARG;
  if (len > 0 && dst) std::memcpy(dst, src, len);
  return HK_OK;
}

int32_t hk_call_arg_value(hk_call_context *ctx, size_t index, hk_value **out) {
  if (!ctx || !out) return HK_ERR_INVALID_ARG;
  if (index >= ctx->argc) return hk_value_undefined(ctx->rt, out);
  return box_napi_value(ctx->rt, ctx->argv[index], out);
}

int32_t hk_call_this_value(hk_call_context *ctx, hk_value **out) {
  if (!ctx || !out) return HK_ERR_INVALID_ARG;
  return box_napi_value(ctx->rt, ctx->this_arg, out);
}

void hk_call_return_undefined(hk_call_context *ctx) {
  if (!ctx) return;
  napi_get_undefined(ctx->env, &ctx->ret_val);
  ctx->has_return = true;
}

void hk_call_return_null(hk_call_context *ctx) {
  if (!ctx) return;
  napi_get_null(ctx->env, &ctx->ret_val);
  ctx->has_return = true;
}

void hk_call_return_bool(hk_call_context *ctx, int32_t b) {
  if (!ctx) return;
  napi_get_boolean(ctx->env, b != 0, &ctx->ret_val);
  ctx->has_return = true;
}

void hk_call_return_f64(hk_call_context *ctx, double n) {
  if (!ctx) return;
  napi_create_double(ctx->env, n, &ctx->ret_val);
  ctx->has_return = true;
}

void hk_call_return_i32(hk_call_context *ctx, int32_t n) {
  if (!ctx) return;
  napi_create_int32(ctx->env, n, &ctx->ret_val);
  ctx->has_return = true;
}

int32_t hk_call_return_utf16(
    hk_call_context *ctx,
    const uint16_t *chars,
    size_t len) {
  if (!ctx) return HK_ERR_INVALID_ARG;
  static const char16_t kEmpty = 0;
  if (napi_create_string_utf16(
          ctx->env, len ? reinterpret_cast<const char16_t *>(chars) : &kEmpty, len, &ctx->ret_val) !=
      napi_ok) {
    return HK_ERR_OOM;
  }
  ctx->has_return = true;
  return HK_OK;
}

int32_t hk_call_return_bytes(
    hk_call_context *ctx,
    const uint8_t *data,
    size_t len) {
  if (!ctx) return HK_ERR_INVALID_ARG;
  void *dst = nullptr;
  if (napi_create_arraybuffer(ctx->env, len, &dst, &ctx->ret_val) != napi_ok) {
    return HK_ERR_OOM;
  }
  if (len > 0 && data && dst) std::memcpy(dst, data, len);
  ctx->has_return = true;
  return HK_OK;
}

int32_t hk_call_return_external_bytes(
    hk_call_context *ctx,
    uint8_t *data,
    size_t len,
    hk_buffer_free_fn free_cb,
    void *free_hint) {
  if (!ctx) {
    if (free_cb) free_cb(data, len, free_hint);
    return HK_ERR_INVALID_ARG;
  }
  auto *bh = free_cb ? new BufferHint{free_cb, free_hint, len} : nullptr;
  if (napi_create_external_arraybuffer(
          ctx->env, data, len, bh ? external_ab_finalize : nullptr, bh, &ctx->ret_val) !=
      napi_ok) {
    if (bh) {
      if (bh->free_cb) bh->free_cb(data, len, bh->hint);
      delete bh;
    }
    return HK_ERR_OOM;
  }
  ctx->has_return = true;
  return HK_OK;
}

int32_t hk_call_return_value(hk_call_context *ctx, const hk_value *val) {
  if (!ctx) return HK_ERR_INVALID_ARG;
  int32_t rc = unbox_napi_value(ctx->rt, val, &ctx->ret_val);
  if (rc == HK_OK) ctx->has_return = true;
  return rc;
}

int32_t hk_call_return_f64_array(
    hk_call_context *ctx,
    const double *vals,
    size_t count) {
  if (!ctx) return HK_ERR_INVALID_ARG;
  napi_value arr = nullptr;
  if (napi_create_array_with_length(ctx->env, count, &arr) != napi_ok) {
    return HK_ERR_OOM;
  }
  for (size_t i = 0; i < count; ++i) {
    napi_value elem = nullptr;
    napi_create_double(ctx->env, vals ? vals[i] : 0.0, &elem);
    napi_set_element(ctx->env, arr, static_cast<uint32_t>(i), elem);
  }
  ctx->ret_val = arr;
  ctx->has_return = true;
  return HK_OK;
}

void hk_call_throw_utf16(
    hk_call_context *ctx,
    const uint16_t *msg,
    size_t msg_len) {
  if (!ctx) return;
  std::string u8;
  if (msg && msg_len > 0) {
    u16_to_utf8(reinterpret_cast<const char16_t *>(msg), msg_len, u8);
  }
  napi_throw_error(ctx->env, nullptr, u8.empty() ? "Host error" : u8.c_str());
  ctx->threw = true;
}

} // extern "C"
