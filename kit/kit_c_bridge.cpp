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
#ifdef HERMES_ENABLE_DEBUGGER
#include <hermes/cdp/CDPAgent.h>
#include <hermes/cdp/CDPDebugAPI.h>
#endif
#include "hermes_napi.h"
#ifndef HERMES_KIT_LEAN
#include "hermes_napi_compile.h"
#endif

#include <algorithm>
#include <atomic>
#include <chrono>
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif
#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
extern "C" unsigned char __stdcall SystemFunction036(void *, unsigned long);
#elif !defined(__APPLE__) && !defined(__ANDROID__)
#include <fcntl.h>
#include <unistd.h>
#endif
#include <cmath>
#include <condition_variable>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <new>
#include <queue>
#include <sstream>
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
  static constexpr size_t kMaxPooledValues = 512;
  std::atomic<size_t> domain_refs{1}; /* 1 for hk_runtime + 1 per live hk_value */
  std::atomic<size_t> retired_count{0};
  std::atomic<hk_value *> remote_free_head{nullptr};
  std::atomic<size_t> pooled_count{0};
  std::mutex mu;
  bool closed = false;
  napi_env env = nullptr;
  std::vector<napi_ref> retired_refs;
  std::vector<hk_value *> live_list;

  ~ValueDomain();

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
  hk_value *next_free = nullptr;
  std::atomic<bool> valid{true};
  std::atomic<bool> detached_from_domain{false};
  std::atomic<bool> shell_retired{false};
};

namespace {

ValueDomain::~ValueDomain() {
  hk_value *cur = remote_free_head.exchange(nullptr, std::memory_order_acquire);
  while (cur) {
    hk_value *nxt = cur->next_free;
    delete cur;
    cur = nxt;
  }
}

static inline void recycle_hk_value(ValueDomain *dom, hk_value *val) {
  if (!dom) {
    delete val;
    return;
  }
  size_t cur_cnt = dom->pooled_count.load(std::memory_order_relaxed);
  if (cur_cnt >= ValueDomain::kMaxPooledValues) {
    delete val;
    return;
  }
  dom->pooled_count.fetch_add(1, std::memory_order_relaxed);
  val->domain = nullptr;
  val->owner_rt = nullptr;
  val->ref = nullptr;
  val->live_index = 0;
  hk_value *old = dom->remote_free_head.load(std::memory_order_relaxed);
  do {
    val->next_free = old;
  } while (!dom->remote_free_head.compare_exchange_weak(
      old, val, std::memory_order_release, std::memory_order_relaxed));
}

} // namespace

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

struct NapiWorkItem {
  hk_runtime *rt = nullptr;
  void *work_data = nullptr;
  void (*execute)(void *) = nullptr;
  void (*complete)(void *, napi_status) = nullptr;
  std::atomic<int> state{0}; /* 0 = queued, 1 = running, 2 = cancelled */
};

static std::atomic<hk_blocking_release_fn> g_blocking_release{nullptr};
static std::atomic<hk_blocking_reacquire_fn> g_blocking_reacquire{nullptr};

struct ScopedBlockingRelease {
  hk_blocking_reacquire_fn reacquire = nullptr;
  int32_t tok = 0;
  ScopedBlockingRelease() {
    auto rel = g_blocking_release.load(std::memory_order_acquire);
    auto rea = g_blocking_reacquire.load(std::memory_order_acquire);
    if (rel && rea) {
      tok = rel();
      reacquire = rea;
    }
  }
  ~ScopedBlockingRelease() {
    if (reacquire) {
      reacquire(tok);
    }
  }
  ScopedBlockingRelease(const ScopedBlockingRelease &) = delete;
  ScopedBlockingRelease &operator=(const ScopedBlockingRelease &) = delete;
};

extern "C" void hk_set_blocking_hooks(
    hk_blocking_release_fn release_fn,
    hk_blocking_reacquire_fn reacquire_fn) {
  g_blocking_release.store(release_fn, std::memory_order_release);
  g_blocking_reacquire.store(reacquire_fn, std::memory_order_release);
}

static void notify_runtime_wakeup(hk_runtime *rt);
static void finish_work_item_from_worker(NapiWorkItem *item, napi_status status);

/*
 * Lazy process-lifetime background worker pool driving `napi_create_async_work`
 * (`hermes_napi_host::post_work`). Detached worker threads avoid Windows DLL/EXE
 * loader-lock deadlocks at process exit while `hk_runtime_close` synchronizes
 * per-runtime in-flight items via `rt->work_cv`.
 */
struct NapiWorkerPool {
  std::mutex mu;
  std::condition_variable cv;
  std::deque<NapiWorkItem *> queue;
  bool started = false;

  void enqueue(NapiWorkItem *item) {
    {
      std::lock_guard<std::mutex> lk(mu);
      if (!started) {
        started = true;
        for (int i = 0; i < 2; ++i) {
          std::thread([this]() { this->worker_loop(); }).detach();
        }
      }
      queue.push_back(item);
    }
    cv.notify_one();
  }

  void worker_loop() {
    for (;;) {
      NapiWorkItem *item = nullptr;
      {
        std::unique_lock<std::mutex> lk(mu);
        cv.wait(lk, [this]() { return !queue.empty(); });
        item = queue.front();
        queue.pop_front();
      }
      if (!item) continue;
      int expected = 0;
      if (item->state.compare_exchange_strong(expected, 1)) {
        if (item->execute) {
          try {
            item->execute(item->work_data);
          } catch (...) {
          }
        }
        finish_work_item_from_worker(item, napi_ok);
      } else {
        finish_work_item_from_worker(item, napi_cancelled);
      }
    }
  }
};

static NapiWorkerPool &global_napi_worker_pool() {
  static NapiWorkerPool *pool = new NapiWorkerPool();
  return *pool;
}

struct KitEventLoopControl final : public facebook::hermes::IEventLoopControl {
  hk_runtime *rt = nullptr;
  std::atomic<uint64_t> next_id{1};

  void scheduleTask(const std::function<void()> &task) override;
  uint64_t registerTaskQueueSource() override;
  void unregisterTaskQueueSource(uint64_t sourceId) override;
};

struct RuntimeTimerGate {
  std::mutex mu;
  hk_runtime *rt = nullptr;
  explicit RuntimeTimerGate(hk_runtime *r) : rt(r) {}
};

struct TimerEntry {
  int64_t id = 0;
  napi_ref fn_ref = nullptr;
  std::vector<napi_ref> arg_refs;
  uint64_t delay_ms = 0;
  bool repeat = false;
  std::shared_ptr<std::atomic<bool>> cancelled;
};

static void fire_timer_on_owner(hk_runtime *rt, int64_t timer_id);

} // namespace

struct hk_serialized {
  bool has_transfer = false;
  std::shared_ptr<facebook::jsi::Serialized> shared_ser;
  std::mutex mu;
  std::unique_ptr<facebook::jsi::Serialized> transfer_ser;
};

#ifdef HERMES_ENABLE_DEBUGGER
struct hk_cdp_state {
  facebook::hermes::cdp::State inner;
};
#else
struct hk_cdp_state {
  int unused = 0;
};
#endif

struct CdpCallbackState {
  std::atomic<bool> closed{false};
  std::mutex cb_mu;
  hk_cdp_message_fn on_message = nullptr;
  void *user_data = nullptr;
  hk_finalizer_fn finalize_user_data = nullptr;
};

#ifdef HERMES_ENABLE_DEBUGGER
struct CdpTaskState {
  std::atomic<hk_runtime *> rt{nullptr};
  std::atomic<bool> closed{false};
  std::atomic<bool> detaching{false};
  std::mutex task_mu;
  std::deque<facebook::hermes::debugger::RuntimeTask> tasks;
};
#endif

struct hk_cdp_session {
  hk_runtime *rt = nullptr;
  std::shared_ptr<CdpCallbackState> cb_state = std::make_shared<CdpCallbackState>();
#ifdef HERMES_ENABLE_DEBUGGER
  std::shared_ptr<CdpTaskState> task_state = std::make_shared<CdpTaskState>();
  std::unique_ptr<facebook::hermes::cdp::CDPAgent> agent;
#endif
};

struct hk_runtime {
  std::thread::id owner_thread;
  bool closed = false;
  bool profiling_registered = false;
  /* `napi_host` and `event_loop` MUST outlive `vm`! */
  hermes_napi_host napi_host{};
  KitEventLoopControl event_loop{};
  std::mutex task_mu;
  std::condition_variable work_cv;
  bool closing_tasks = false;
  size_t in_flight_work = 0;
  std::unordered_map<void *, NapiWorkItem *> pending_work_map;
  std::deque<std::function<void()>> main_tasks;
  std::atomic<int64_t> active_sources{0};
  std::mutex wake_mu;
  hk_wakeup_fn wakeup_fn = nullptr;
  void *wakeup_data = nullptr;
  hk_finalizer_fn wakeup_finalize = nullptr;
  std::mutex console_mu;
  hk_console_fn console_fn = nullptr;
  void *console_data = nullptr;
  hk_finalizer_fn console_finalize = nullptr;
  std::chrono::steady_clock::time_point boot_steady;
  double time_origin_ms = 0.0;
  std::shared_ptr<RuntimeTimerGate> timer_gate;
  int64_t next_timer_id = 1;
  std::unordered_map<int64_t, TimerEntry> timers;
  hk_serialized *bridge_ser_slot = nullptr;
  napi_ref ser_fn_ref = nullptr;
  napi_ref deser_fn_ref = nullptr;
  hk_cdp_session *active_cdp = nullptr;
#ifdef HERMES_ENABLE_DEBUGGER
  std::mutex cdp_mu;
  std::vector<std::unique_ptr<facebook::hermes::cdp::CDPAgent>> orphaned_cdp_agents;
  std::vector<std::shared_ptr<CdpTaskState>> orphaned_cdp_tasks;
  std::unique_ptr<facebook::hermes::cdp::CDPDebugAPI> cdp_debug_api;
#endif
  ValueDomain *domain = nullptr;
  hk_value *local_free_head = nullptr;
  napi_env env = nullptr;
  std::unordered_map<std::string, NapiModuleSlot> napi_modules;
  int32_t last_err_code = HK_OK;
  std::u16string last_err_u16;
  mutable std::string last_err_u8;
  mutable bool last_err_u8_dirty = false;
  std::unique_ptr<facebook::hermes::HermesRuntime> vm;
};

namespace {

static void install_builtin_platform_globals(hk_runtime *rt);
static void clear_timers_internal(hk_runtime *rt);

static void notify_runtime_wakeup(hk_runtime *rt) {
  if (!rt) return;
  hk_wakeup_fn fn = nullptr;
  void *ud = nullptr;
  {
    std::lock_guard<std::mutex> lk(rt->wake_mu);
    fn = rt->wakeup_fn;
    ud = rt->wakeup_data;
  }
  if (fn) {
    fn(ud);
  }
}

struct ScheduledTimerTick {
  std::chrono::steady_clock::time_point due;
  std::shared_ptr<RuntimeTimerGate> gate;
  int64_t timer_id = 0;
  std::shared_ptr<std::atomic<bool>> cancelled;

  bool operator>(const ScheduledTimerTick &other) const {
    return due > other.due;
  }
};

struct KitTimerScheduler {
  std::mutex mu;
  std::condition_variable cv;
  std::vector<ScheduledTimerTick> heap;
  size_t cancelled_in_heap = 0;
  bool started = false;

  void compact_locked() {
    heap.erase(
        std::remove_if(
            heap.begin(),
            heap.end(),
            [](const ScheduledTimerTick &t) {
              return !t.gate ||
                     (t.cancelled && t.cancelled->load(std::memory_order_acquire));
            }),
        heap.end());
    std::make_heap(heap.begin(), heap.end(), std::greater<ScheduledTimerTick>{});
    cancelled_in_heap = 0;
  }

  void note_cancelled(size_t count) {
    if (count == 0) return;
    bool notify = false;
    {
      std::lock_guard<std::mutex> lk(mu);
      cancelled_in_heap += count;
      if (!heap.empty() && cancelled_in_heap > heap.size() / 2) {
        compact_locked();
        notify = true;
      }
    }
    if (notify) cv.notify_one();
  }

  void schedule(
      std::chrono::steady_clock::time_point due,
      const std::shared_ptr<RuntimeTimerGate> &gate,
      int64_t timer_id,
      const std::shared_ptr<std::atomic<bool>> &cancelled) {
    {
      std::lock_guard<std::mutex> lk(mu);
      if (!started) {
        started = true;
        std::thread([this]() { this->timer_loop(); }).detach();
      }
      heap.push_back(ScheduledTimerTick{due, gate, timer_id, cancelled});
      std::push_heap(heap.begin(), heap.end(), std::greater<ScheduledTimerTick>{});
    }
    cv.notify_one();
  }

  void timer_loop() {
    for (;;) {
      ScheduledTimerTick item;
      {
        std::unique_lock<std::mutex> lk(mu);
        cv.wait(lk, [this]() { return !heap.empty(); });
        while (!heap.empty()) {
          const auto &top = heap.front();
          if (!top.gate || (top.cancelled && top.cancelled->load(std::memory_order_acquire))) {
            std::pop_heap(heap.begin(), heap.end(), std::greater<ScheduledTimerTick>{});
            heap.pop_back();
            if (cancelled_in_heap > 0) cancelled_in_heap -= 1;
            continue;
          }
          break;
        }
        if (heap.empty()) continue;
        auto now = std::chrono::steady_clock::now();
        if (heap.front().due > now) {
          cv.wait_until(lk, heap.front().due);
          continue;
        }
        std::pop_heap(heap.begin(), heap.end(), std::greater<ScheduledTimerTick>{});
        item = std::move(heap.back());
        heap.pop_back();
      }
      if (!item.gate || (item.cancelled && item.cancelled->load(std::memory_order_acquire))) {
        continue;
      }
      hk_runtime *wake_rt = nullptr;
      {
        std::lock_guard<std::mutex> glk(item.gate->mu);
        hk_runtime *r = item.gate->rt;
        if (r) {
          bool posted = false;
          {
            std::lock_guard<std::mutex> tlk(r->task_mu);
            if (!r->closing_tasks) {
              int64_t tid = item.timer_id;
              r->main_tasks.emplace_back([r, tid]() { fire_timer_on_owner(r, tid); });
              posted = true;
            }
          }
          if (posted) wake_rt = r;
        }
      }
      if (wake_rt) {
        notify_runtime_wakeup(wake_rt);
      }
    }
  }
};

static KitTimerScheduler &global_timer_scheduler() {
  static KitTimerScheduler *sched = new KitTimerScheduler();
  return *sched;
}

static void finish_work_item_from_worker(NapiWorkItem *item, napi_status status) {
  hk_runtime *rt = item->rt;
  bool should_wake = false;
  {
    std::lock_guard<std::mutex> lk(rt->task_mu);
    rt->pending_work_map.erase(item->work_data);
    if (!rt->closing_tasks) {
      void *wd = item->work_data;
      auto complete_fn = item->complete;
      rt->main_tasks.emplace_back([wd, complete_fn, status]() {
        if (complete_fn) complete_fn(wd, status);
      });
      should_wake = true;
    } else if (item->complete) {
      void *wd = item->work_data;
      auto complete_fn = item->complete;
      rt->main_tasks.emplace_back([wd, complete_fn]() {
        complete_fn(wd, napi_cancelled);
      });
    }
    if (rt->in_flight_work > 0) {
      rt->in_flight_work -= 1;
    }
    if (rt->in_flight_work == 0) {
      rt->work_cv.notify_all();
    }
  }
  delete item;
  if (should_wake) {
    notify_runtime_wakeup(rt);
  }
}

static void napi_host_post_work(
    void *loop_data,
    void *work_data,
    void (*execute)(void *),
    void (*complete)(void *, napi_status)) {
  auto *rt = static_cast<hk_runtime *>(loop_data);
  if (!rt) return;
  auto *item = new NapiWorkItem();
  item->rt = rt;
  item->work_data = work_data;
  item->execute = execute;
  item->complete = complete;
  {
    std::lock_guard<std::mutex> lk(rt->task_mu);
    if (rt->closing_tasks) {
      delete item;
      return;
    }
    rt->in_flight_work += 1;
    rt->pending_work_map[work_data] = item;
  }
  global_napi_worker_pool().enqueue(item);
}

static bool napi_host_cancel_work(void *loop_data, void *work_data) {
  auto *rt = static_cast<hk_runtime *>(loop_data);
  if (!rt) return false;
  std::lock_guard<std::mutex> lk(rt->task_mu);
  auto it = rt->pending_work_map.find(work_data);
  if (it == rt->pending_work_map.end()) return false;
  int expected = 0;
  return it->second->state.compare_exchange_strong(expected, 2);
}

static void napi_host_post_task(
    void *loop_data,
    void *task_data,
    void (*callback)(void *)) {
  auto *rt = static_cast<hk_runtime *>(loop_data);
  if (!rt || !callback) return;
  {
    std::lock_guard<std::mutex> lk(rt->task_mu);
    if (rt->closing_tasks) return;
    rt->main_tasks.emplace_back([task_data, callback]() { callback(task_data); });
  }
  notify_runtime_wakeup(rt);
}

static void napi_host_ref_loop(void *loop_data) {
  auto *rt = static_cast<hk_runtime *>(loop_data);
  if (rt) rt->active_sources.fetch_add(1, std::memory_order_relaxed);
}

static void napi_host_unref_loop(void *loop_data) {
  auto *rt = static_cast<hk_runtime *>(loop_data);
  if (rt) rt->active_sources.fetch_sub(1, std::memory_order_relaxed);
}

void KitEventLoopControl::scheduleTask(const std::function<void()> &task) {
  if (!rt || !task) return;
  {
    std::lock_guard<std::mutex> lk(rt->task_mu);
    if (rt->closing_tasks) return;
    rt->main_tasks.push_back(task);
  }
  notify_runtime_wakeup(rt);
}

uint64_t KitEventLoopControl::registerTaskQueueSource() {
  if (rt) rt->active_sources.fetch_add(1, std::memory_order_relaxed);
  return next_id.fetch_add(1, std::memory_order_relaxed);
}

void KitEventLoopControl::unregisterTaskQueueSource(uint64_t) {
  if (rt) rt->active_sources.fetch_sub(1, std::memory_order_relaxed);
}

static facebook::hermes::IHermesRootAPI *get_root_api() {
  return facebook::jsi::castInterface<facebook::hermes::IHermesRootAPI>(
      facebook::hermes::makeHermesRootAPI());
}

static int32_t malloc_bytes_from_str(
    const std::string &s,
    uint8_t **out_buf,
    size_t *out_len) {
  if (!out_buf || !out_len) return HK_ERR_INVALID_ARG;
  size_t n = s.size();
  auto *buf = static_cast<uint8_t *>(std::malloc(n == 0 ? 1 : n));
  if (!buf) return HK_ERR_OOM;
  if (n > 0) std::memcpy(buf, s.data(), n);
  *out_buf = buf;
  *out_len = n;
  return HK_OK;
}

#ifdef HERMES_ENABLE_DEBUGGER
static int32_t cdp_drain_task_state(CdpTaskState *ts) {
  if (!ts) return 0;
  try {
    hk_runtime *rt = ts->rt.load(std::memory_order_acquire);
    if (!rt || !rt->vm) return 0;
    int32_t ran = 0;
    for (int i = 0; i < 256; ++i) {
      facebook::hermes::debugger::RuntimeTask task;
      {
        std::lock_guard<std::mutex> lk(ts->task_mu);
        if (ts->tasks.empty()) break;
        task = std::move(ts->tasks.front());
        ts->tasks.pop_front();
      }
      if (task) {
        rt = ts->rt.load(std::memory_order_acquire);
        if (!rt || !rt->vm) break;
        try {
          task(*rt->vm);
        } catch (...) {
        }
        ran += 1;
      }
    }
    bool more = false;
    {
      std::lock_guard<std::mutex> lk(ts->task_mu);
      more = !ts->tasks.empty();
    }
    rt = ts->rt.load(std::memory_order_acquire);
    if (more && rt && !ts->detaching.load(std::memory_order_acquire)) {
      notify_runtime_wakeup(rt);
    }
    return ran;
  } catch (...) {
    return 0;
  }
}

static int32_t cdp_drain_internal(hk_cdp_session *cdp) {
  if (!cdp || !cdp->task_state) return 0;
  return cdp_drain_task_state(cdp->task_state.get());
}

static void drain_orphaned_cdp_on_owner(hk_runtime *rt) {
  if (!rt) return;
  std::vector<std::unique_ptr<facebook::hermes::cdp::CDPAgent>> agents;
  std::vector<std::shared_ptr<CdpTaskState>> tasks;
  {
    std::lock_guard<std::mutex> lk(rt->cdp_mu);
    if (rt->orphaned_cdp_agents.empty() && rt->orphaned_cdp_tasks.empty()) return;
    agents.swap(rt->orphaned_cdp_agents);
    tasks.swap(rt->orphaned_cdp_tasks);
  }
  for (auto &ag : agents) {
    try {
      ag.reset();
    } catch (...) {
    }
  }
  for (auto &ts : tasks) {
    if (!ts) continue;
    try {
      cdp_drain_task_state(ts.get());
      ts->closed.store(true, std::memory_order_release);
      ts->rt.store(nullptr, std::memory_order_release);
      std::lock_guard<std::mutex> lk(ts->task_mu);
      ts->tasks.clear();
    } catch (...) {
    }
  }
}

static void cdp_detach_from_runtime(hk_cdp_session *cdp) {
  if (!cdp) return;
  try {
    if (cdp->cb_state) {
      cdp->cb_state->closed.store(true, std::memory_order_release);
    }
    hk_runtime *rt = cdp->rt;
    bool on_owner = (rt != nullptr && std::this_thread::get_id() == rt->owner_thread);
    auto ts = cdp->task_state;
    if (ts) {
      /* Keep `ts->closed == false` across `agent.reset()` so `~CDPAgent()` can enqueue
       * its domain-agent unregister tasks (`CDPAgent.h:102`), then drain them immediately! */
      ts->detaching.store(true, std::memory_order_release);
    }
    if (on_owner) {
      if (cdp->agent) {
        cdp->agent.reset();
      }
      if (ts) {
        cdp_drain_task_state(ts.get());
        ts->closed.store(true, std::memory_order_release);
        ts->rt.store(nullptr, std::memory_order_release);
        std::lock_guard<std::mutex> lk(ts->task_mu);
        ts->tasks.clear();
      }
      if (rt) {
        std::lock_guard<std::mutex> lk(rt->cdp_mu);
        if (rt->active_cdp == cdp) {
          rt->active_cdp = nullptr;
        }
      }
    } else if (rt) {
      /* Never destroy CDPAgent / touch HermesRuntime off the VM owner thread:
       * stash on the runtime so owner-thread ticks / hk_runtime_close destroy it cleanly. */
      std::lock_guard<std::mutex> lk(rt->cdp_mu);
      if (rt->active_cdp == cdp) {
        rt->active_cdp = nullptr;
      }
      if (cdp->agent) {
        rt->orphaned_cdp_agents.push_back(std::move(cdp->agent));
      }
      if (ts) {
        rt->orphaned_cdp_tasks.push_back(ts);
      }
    } else if (ts) {
      ts->closed.store(true, std::memory_order_release);
      ts->rt.store(nullptr, std::memory_order_release);
      std::lock_guard<std::mutex> lk(ts->task_mu);
      ts->tasks.clear();
    }
    cdp->rt = nullptr;
  } catch (...) {
  }
}
#endif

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

static const std::string &ensure_last_err_u8(const hk_runtime *rt) {
  if (rt->last_err_u8_dirty) {
    u16_to_utf8(rt->last_err_u16.data(), rt->last_err_u16.size(), rt->last_err_u8);
    rt->last_err_u8_dirty = false;
  }
  return rt->last_err_u8;
}

static int32_t set_error_cstr(hk_runtime *rt, int32_t code, const char *msg) {
  if (rt) {
    rt->last_err_code = code;
    rt->last_err_u8 = msg ? msg : "unknown error";
    rt->last_err_u8_dirty = false;
    utf8_to_u16_lossy(rt->last_err_u8.data(), rt->last_err_u8.size(), rt->last_err_u16);
  }
  return code;
}

static void drain_retired_on_owner(hk_runtime *rt) {
  if (!rt || !rt->domain || !rt->env) return;
  if (rt->domain->retired_count.load(std::memory_order_relaxed) == 0) return;
  std::vector<napi_ref> batch;
  {
    std::lock_guard<std::mutex> lk(rt->domain->mu);
    if (rt->domain->retired_refs.empty()) {
      rt->domain->retired_count.store(0, std::memory_order_relaxed);
      return;
    }
    batch.swap(rt->domain->retired_refs);
    rt->domain->retired_count.store(0, std::memory_order_relaxed);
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
        rt->last_err_u8.clear();
        rt->last_err_u8_dirty = true;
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
  hk_value *hv = rt->local_free_head;
  if (hv) {
    rt->local_free_head = hv->next_free;
  } else if (rt->domain) {
    hk_value *batch =
        rt->domain->remote_free_head.exchange(nullptr, std::memory_order_acquire);
    if (batch) {
      size_t taken = 0;
      for (hk_value *p = batch; p; p = p->next_free) ++taken;
      rt->domain->pooled_count.fetch_sub(taken, std::memory_order_relaxed);
      hv = batch;
      rt->local_free_head = batch->next_free;
    }
  }
  if (hv) {
    hv->next_free = nullptr;
    hv->valid.store(true, std::memory_order_relaxed);
    hv->detached_from_domain.store(false, std::memory_order_relaxed);
    hv->shell_retired.store(false, std::memory_order_relaxed);
  } else {
    hv = new (std::nothrow) hk_value();
    if (!hv) {
      napi_delete_reference(rt->env, ref);
      return set_error_cstr(rt, HK_ERR_OOM, "out of memory allocating hk_value");
    }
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

static size_t kit_typedarray_elem_size(napi_typedarray_type ta_type) {
  switch (ta_type) {
    case napi_int16_array:
    case napi_uint16_array:
      return 2;
    case napi_int32_array:
    case napi_uint32_array:
    case napi_float32_array:
      return 4;
    case napi_float64_array:
    case napi_bigint64_array:
    case napi_biguint64_array:
      return 8;
    default:
      return 1;
  }
}

static bool inspect_bytes_view(
    napi_env env,
    napi_value val,
    uint8_t **data_out,
    size_t *len_out) {
  bool is_ab = false;
  if (napi_is_arraybuffer(env, val, &is_ab) == napi_ok && is_ab) {
    bool detached = false;
    if (napi_is_detached_arraybuffer(env, val, &detached) == napi_ok && detached) {
      return false;
    }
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
      bool detached = false;
      if (ab && napi_is_detached_arraybuffer(env, ab, &detached) == napi_ok && detached) {
        return false;
      }
      size_t elem_sz = kit_typedarray_elem_size(ta_type);
      if (data_out) *data_out = static_cast<uint8_t *>(data);
      if (len_out) *len_out = elem_len * elem_sz;
      return true;
    }
  }
  bool is_dv = false;
  if (napi_is_dataview(env, val, &is_dv) == napi_ok && is_dv) {
    size_t byte_len = 0;
    void *data = nullptr;
    napi_value ab = nullptr;
    if (napi_get_dataview_info(env, val, &byte_len, &data, &ab, nullptr) == napi_ok) {
      bool detached = false;
      if (ab && napi_is_detached_arraybuffer(env, ab, &detached) == napi_ok && detached) {
        return false;
      }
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
    const std::string &u8 = ensure_last_err_u8(cb->rt);
    napi_throw_error(env, nullptr, u8.empty() ? "Host error" : u8.c_str());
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

int32_t hk_debugger_compiled_in(void) {
#ifdef HERMES_ENABLE_DEBUGGER
  return 1;
#else
  return 0;
#endif
}

int32_t hk_sampling_profiler_compiled_in(void) {
#if defined(HERMESVM_SAMPLING_PROFILER_AVAILABLE) && HERMESVM_SAMPLING_PROFILER_AVAILABLE
  return 1;
#else
  return 0;
#endif
}

int32_t hk_is_hbc_bytecode(const uint8_t *data, size_t len) {
  if (!data || len < 12) return 0;
  auto *root = get_root_api();
  return (root && root->isHermesBytecode(data, len)) ? 1 : 0;
}

int32_t hk_hbc_sanity_check(
    const uint8_t *data,
    size_t len,
    char *err_buf,
    size_t err_cap,
    size_t *err_len_out) {
  if (err_len_out) *err_len_out = 0;
  if (!data || len == 0) {
    const char *msg = "empty bytecode buffer";
    size_t n = std::strlen(msg);
    if (err_len_out) *err_len_out = n;
    if (err_buf && err_cap > 0) {
      size_t c = n < (err_cap - 1) ? n : (err_cap - 1);
      std::memcpy(err_buf, msg, c);
      err_buf[c] = '\0';
    }
    return 0;
  }
  try {
    auto *root = get_root_api();
    if (!root) return 0;
    std::string why;
    if (root->hermesBytecodeSanityCheck(data, len, &why)) {
      return 1;
    }
    if (err_len_out) *err_len_out = why.size();
    if (err_buf && err_cap > 0) {
      size_t c = why.size() < (err_cap - 1) ? why.size() : (err_cap - 1);
      if (c > 0) std::memcpy(err_buf, why.data(), c);
      err_buf[c] = '\0';
    }
    return 0;
  } catch (...) {
    return 0;
  }
}

void hk_prefetch_hbc(const uint8_t *data, size_t len) {
  if (!data || len == 0) return;
  if (auto *root = get_root_api()) {
    root->prefetchHermesBytecode(data, len);
  }
}

int32_t hk_get_hbc_epilogue(
    const uint8_t *data,
    size_t len,
    const uint8_t **epilogue_out,
    size_t *epilogue_len_out) {
  if (!epilogue_out || !epilogue_len_out) return HK_ERR_INVALID_ARG;
  *epilogue_out = nullptr;
  *epilogue_len_out = 0;
  if (!data || len < 12) return HK_ERR_BYTECODE;
  auto *root = get_root_api();
  if (!root || !root->isHermesBytecode(data, len)) return HK_ERR_BYTECODE;
  try {
    auto ep = root->getBytecodeEpilogue(data, len);
    *epilogue_out = ep.first;
    *epilogue_len_out = ep.second;
    return HK_OK;
  } catch (...) {
    return HK_ERR_BYTECODE;
  }
}

void hk_free_bytes(uint8_t *buf) {
  std::free(buf);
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
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
    /*
     * Guard against upstream Static Hermes `Runtime.cpp:491` re-enabling
     * `jitContext_` when `!__builtin_cpu_supports("avx")` left `impl_ == nullptr`.
     */
    if (enable_jit && !__builtin_cpu_supports("avx")) {
      enable_jit = false;
    }
#endif
    bool enable_ag = cfg ? (cfg->enable_async_generators != 0) : true;
    bool enable_mq = cfg ? (cfg->enable_microtask_queue != 0) : true;
    bool enable_bs = cfg ? (cfg->enable_block_scoping != 0) : true;
    bool hardened = cfg ? (cfg->hardened != 0) : false;
    bool enable_eval = cfg ? (cfg->enable_eval != 0) : (!hardened);
    uint32_t warmup_pct = cfg ? (cfg->bytecode_warmup_percent > 100u ? 100u : cfg->bytecode_warmup_percent) : 0u;

    hermes::vm::ReleaseUnused rel_mode = hermes::vm::kReleaseUnusedOld;
    if (cfg) {
      switch (cfg->release_unused_mode) {
        case HK_RELEASE_UNUSED_NONE: rel_mode = hermes::vm::kReleaseUnusedNone; break;
        case HK_RELEASE_UNUSED_YOUNG_ON_FULL: rel_mode = hermes::vm::kReleaseUnusedYoungOnFull; break;
        case HK_RELEASE_UNUSED_YOUNG_ALWAYS: rel_mode = hermes::vm::kReleaseUnusedYoungAlways; break;
        default: rel_mode = hermes::vm::kReleaseUnusedOld; break;
      }
    }

    auto gc_cfg = hermes::vm::GCConfig::Builder()
                      .withInitHeapSize(static_cast<hermes::vm::gcheapsize_t>(init_heap))
                      .withMaxHeapSize(static_cast<hermes::vm::gcheapsize_t>(max_heap))
                      .withOccupancyTarget(0.5)
                      .withShouldReleaseUnused(rel_mode)
                      .build();

    auto base_cfg = hardened ? facebook::hermes::hardenedHermesRuntimeConfig()
                             : hermes::vm::RuntimeConfig();
    auto rt_cfg = base_cfg.rebuild()
                      .withGCConfig(gc_cfg)
                      .withES6Proxy(!hardened)
                      .withES6BlockScoping(enable_bs)
                      .withEnableAsyncGenerators(enable_ag)
                      .withMicrotaskQueue(enable_mq)
                      .withEnableEval(enable_eval)
                      .withEnableUntrustedBytecodeFromJS(!hardened)
                      .withBytecodeWarmupPercent(warmup_pct)
                      .withEnableJIT(enable_jit)
                      .withJITThreshold(jit_thresh)
                      .withJITMemoryLimit(static_cast<uint32_t>(jit_mem))
                      .build();

    auto rt = std::make_unique<hk_runtime>();
    rt->owner_thread = std::this_thread::get_id();
    rt->boot_steady = std::chrono::steady_clock::now();
    rt->time_origin_ms = std::chrono::duration<double, std::milli>(
                             std::chrono::system_clock::now().time_since_epoch())
                             .count();
    rt->timer_gate = std::make_shared<RuntimeTimerGate>(rt.get());
    rt->napi_host.data = rt.get();
    rt->napi_host.post_work = napi_host_post_work;
    rt->napi_host.cancel_work = napi_host_cancel_work;
    rt->napi_host.post_task = napi_host_post_task;
    rt->napi_host.ref_loop = napi_host_ref_loop;
    rt->napi_host.unref_loop = napi_host_unref_loop;

    rt->vm = facebook::hermes::makeHermesRuntime(rt_cfg);
    if (!rt->vm) return HK_ERR_OOM;

#ifdef HERMES_ENABLE_DEBUGGER
    /* Construct `CDPDebugAPI` alongside `HermesRuntime` (`AsyncDebuggerAPI.h:84`) so
     * evaluated script sources (`Debugger.getScriptSource`) and boot `console.*` messages
     * (`ConsoleMessageStorage`) are captured even before a WebSocket `CdpSession` attaches! */
    rt->cdp_debug_api = facebook::hermes::cdp::CDPDebugAPI::create(*rt->vm);
#endif

    rt->event_loop.rt = rt.get();
    if (auto *set_el = facebook::jsi::castInterface<facebook::hermes::ISetEventLoopControl>(rt->vm.get())) {
      set_el->setEventLoopControl(&rt->event_loop);
    }

    rt->domain = new ValueDomain();
    rt->env = hermes_napi_create_env(rt->vm->getVMRuntimeUnsafe(), &rt->napi_host);
    if (!rt->env) {
      rt->domain->release();
      return HK_ERR_OOM;
    }
    rt->domain->env = rt->env;
    install_builtin_platform_globals(rt.get());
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
    /* 0. Detach timer gate so background timer sleeper cannot post new tasks. */
    if (rt->timer_gate) {
      std::lock_guard<std::mutex> glk(rt->timer_gate->mu);
      rt->timer_gate->rt = nullptr;
    }

    /* 1. Stop accepting new async N-API / Worker tasks and wait for in-flight workers. */
    std::deque<std::function<void()>> leftover_tasks;
    {
      /* Construct ScopedBlockingRelease BEFORE locking task_mu so GIL reacquire
       * never runs while holding task_mu (prevents AB-BA lock inversion). */
      ScopedBlockingRelease blocking_guard;
      std::unique_lock<std::mutex> lk(rt->task_mu);
      rt->closing_tasks = true;
      rt->work_cv.wait(lk, [rt]() { return rt->in_flight_work == 0; });
      leftover_tasks.swap(rt->main_tasks);
    }
    for (auto &fn : leftover_tasks) {
      if (fn) {
        try { fn(); } catch (...) {}
      }
    }

    /* 2. Tear down active & orphaned CDP sessions and `CDPDebugAPI` BEFORE destroying VM. */
#ifdef HERMES_ENABLE_DEBUGGER
    drain_orphaned_cdp_on_owner(rt);
    hk_cdp_session *orphan_active = nullptr;
    {
      std::lock_guard<std::mutex> lk(rt->cdp_mu);
      orphan_active = rt->active_cdp;
      rt->active_cdp = nullptr;
    }
    if (orphan_active) {
      cdp_detach_from_runtime(orphan_active);
      hk_finalizer_fn cdp_fin = nullptr;
      void *cdp_ud = nullptr;
      if (orphan_active->cb_state) {
        orphan_active->cb_state->closed.store(true, std::memory_order_release);
        std::lock_guard<std::mutex> lk(orphan_active->cb_state->cb_mu);
        cdp_fin = orphan_active->cb_state->finalize_user_data;
        cdp_ud = orphan_active->cb_state->user_data;
        orphan_active->cb_state->on_message = nullptr;
        orphan_active->cb_state->user_data = nullptr;
        orphan_active->cb_state->finalize_user_data = nullptr;
      }
      if (cdp_fin) cdp_fin(cdp_ud);
    }
    drain_orphaned_cdp_on_owner(rt);
    if (rt->cdp_debug_api) {
      rt->cdp_debug_api.reset();
    }
#endif

    /* 3. Unregister sampling profiler if still registered on this runtime. */
    if (rt->profiling_registered && rt->vm) {
      rt->profiling_registered = false;
      try {
        if (auto *root = get_root_api()) root->disableSamplingProfiler();
        rt->vm->unregisterForProfiling();
      } catch (...) {}
    }

    /* 4. Drop wakeup & console handlers. */
    hk_finalizer_fn wake_fin = nullptr;
    void *wake_ud = nullptr;
    {
      std::lock_guard<std::mutex> lk(rt->wake_mu);
      wake_fin = rt->wakeup_finalize;
      wake_ud = rt->wakeup_data;
      rt->wakeup_fn = nullptr;
      rt->wakeup_data = nullptr;
      rt->wakeup_finalize = nullptr;
    }
    if (wake_fin) wake_fin(wake_ud);

    hk_finalizer_fn con_fin = nullptr;
    void *con_ud = nullptr;
    {
      std::lock_guard<std::mutex> lk(rt->console_mu);
      con_fin = rt->console_finalize;
      con_ud = rt->console_data;
      rt->console_fn = nullptr;
      rt->console_data = nullptr;
      rt->console_finalize = nullptr;
    }
    if (con_fin) con_fin(con_ud);

    /* 5. Delete all timers, serialization bridge refs, and live/retired N-API refs BEFORE `vm.reset()`. */
    clear_timers_internal(rt);
    if (rt->env) {
      if (rt->ser_fn_ref) {
        napi_delete_reference(rt->env, rt->ser_fn_ref);
        rt->ser_fn_ref = nullptr;
      }
      if (rt->deser_fn_ref) {
        napi_delete_reference(rt->env, rt->deser_fn_ref);
        rt->deser_fn_ref = nullptr;
      }
    }
    if (rt->domain && rt->env) {
      std::vector<napi_ref> to_free;
      {
        std::lock_guard<std::mutex> lk(rt->domain->mu);
        rt->domain->closed = true;
        to_free.swap(rt->domain->retired_refs);
        rt->domain->retired_count.store(0, std::memory_order_relaxed);
        for (hk_value *hv : rt->domain->live_list) {
          if (hv) {
            hv->valid.store(false, std::memory_order_release);
            if (hv->ref) {
              to_free.push_back(hv->ref);
              hv->ref = nullptr;
            }
            hv->detached_from_domain.store(true, std::memory_order_release);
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
    /* Destroy VM (which tears down napi_env) BEFORE freeing napi_host/event_loop/rt. */
    rt->vm.reset();
    if (rt->domain) {
      rt->domain->release();
      rt->domain = nullptr;
    }
    while (rt->local_free_head) {
      hk_value *nxt = rt->local_free_head->next_free;
      delete rt->local_free_head;
      rt->local_free_head = nxt;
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

void hk_set_wakeup_handler(
    hk_runtime *rt,
    hk_wakeup_fn fn,
    void *user_data,
    hk_finalizer_fn finalize_user_data) {
  if (!rt || rt->closed) {
    if (finalize_user_data) finalize_user_data(user_data);
    return;
  }
  hk_finalizer_fn old_fin = nullptr;
  void *old_ud = nullptr;
  {
    std::lock_guard<std::mutex> lk(rt->wake_mu);
    old_fin = rt->wakeup_finalize;
    old_ud = rt->wakeup_data;
    rt->wakeup_fn = fn;
    rt->wakeup_data = user_data;
    rt->wakeup_finalize = finalize_user_data;
  }
  if (old_fin) old_fin(old_ud);
}

int32_t hk_drain_platform_tasks(
    hk_runtime *rt,
    int32_t max_tasks,
    int32_t *ran_out) {
  if (ran_out) *ran_out = 0;
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  int32_t limit = max_tasks <= 0 ? 1024 : max_tasks;
  int32_t ran = 0;
  try {
#ifdef HERMES_ENABLE_DEBUGGER
    drain_orphaned_cdp_on_owner(rt);
    hk_cdp_session *active_cdp = nullptr;
    {
      std::lock_guard<std::mutex> lk(rt->cdp_mu);
      active_cdp = rt->active_cdp;
    }
    if (active_cdp) {
      ran += cdp_drain_internal(active_cdp);
    }
#endif
    while (ran < limit && !rt->closed) {
      std::function<void()> fn;
      {
        std::lock_guard<std::mutex> lk(rt->task_mu);
        if (rt->main_tasks.empty()) break;
        fn = std::move(rt->main_tasks.front());
        rt->main_tasks.pop_front();
      }
      if (fn) {
        fn();
        ran += 1;
        if (!rt->closed && rt->vm) {
          rt->vm->drainMicrotasks(-1);
        }
      }
    }
    if (ran_out) *ran_out = ran;
    return HK_OK;
  } catch (const std::exception &e) {
    if (ran_out) *ran_out = ran;
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, e.what());
  } catch (...) {
    if (ran_out) *ran_out = ran;
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, "platform task drain exception");
  }
}

int32_t hk_has_pending_async_work(const hk_runtime *rt) {
  if (!rt || rt->closed) return 0;
  if (rt->active_sources.load(std::memory_order_acquire) > 0) return 1;
  auto *mut_rt = const_cast<hk_runtime *>(rt);
  std::lock_guard<std::mutex> lk(mut_rt->task_mu);
  return (mut_rt->in_flight_work > 0 || !mut_rt->main_tasks.empty()) ? 1 : 0;
}

int32_t hk_collect_garbage_with_cause(hk_runtime *rt, const char *cause_utf8) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  try {
    rt->vm->instrumentation().collectGarbage(
        (cause_utf8 && cause_utf8[0]) ? cause_utf8 : "explicit");
    return HK_OK;
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, "collectGarbage failed");
  }
}

int32_t hk_collect_garbage(hk_runtime *rt) {
  return hk_collect_garbage_with_cause(rt, "explicit");
}

void hk_watch_time_limit(hk_runtime *rt, uint32_t timeout_ms) {
  try {
    if (rt && !rt->closed && rt->vm) rt->vm->watchTimeLimit(timeout_ms);
  } catch (...) {
  }
}

void hk_unwatch_time_limit(hk_runtime *rt) {
  try {
    if (rt && !rt->closed && rt->vm) rt->vm->unwatchTimeLimit();
  } catch (...) {
  }
}

void hk_trigger_async_timeout(hk_runtime *rt) {
  /* Safe from any thread per IHermes::asyncTriggerTimeout contract. */
  try {
    if (rt && !rt->closed && rt->vm) rt->vm->asyncTriggerTimeout();
  } catch (...) {
  }
}

int32_t hk_cancel_async_timeout(hk_runtime *rt, int32_t *cancelled_out) {
  if (cancelled_out) *cancelled_out = 0;
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  try {
    if (auto *ic = facebook::jsi::castInterface<facebook::hermes::ICancelAsyncTimeout>(rt->vm.get())) {
      bool c = ic->asyncCancelTimeout();
      if (cancelled_out) *cancelled_out = c ? 1 : 0;
      return HK_OK;
    }
    return HK_OK;
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, "cancel_async_timeout failed");
  }
}

void hk_reset_timezone_cache(hk_runtime *rt) {
  try {
    if (rt && !rt->closed && rt->vm && std::this_thread::get_id() == rt->owner_thread) {
      rt->vm->resetTimezoneCache();
    }
  } catch (...) {
  }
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
  const std::string &u8 = ensure_last_err_u8(rt);
  if (len_out) *len_out = u8.size();
  return u8.c_str();
}

void hk_clear_error(hk_runtime *rt) {
  if (rt) {
    rt->last_err_code = HK_OK;
    rt->last_err_u16.clear();
    rt->last_err_u8.clear();
    rt->last_err_u8_dirty = false;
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
#ifdef HERMES_KIT_LEAN
  (void)source_url;
  (void)flags;
  return set_error_cstr(
      rt,
      HK_ERR_UNSUPPORTED,
      "JS/TS bytecode compiler is excluded in -lean slices; precompile .hbc or unset HERMES_LEAN=1");
#else
  try {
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
  } catch (const std::exception &e) {
    return set_error_cstr(rt, HK_ERR_OOM, e.what());
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_OOM, "hermes_compile_to_bytecode failed");
  }
#endif
}

void hk_free_hbc(uint8_t *hbc) {
#ifdef HERMES_KIT_LEAN
  if (hbc) std::free(hbc);
#else
  if (hbc) hermes_free_bytecode(hbc);
#endif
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
#ifdef HERMES_KIT_LEAN
  (void)source_url;
  (void)flags;
  (void)out_opt;
  return set_error_cstr(
      rt,
      HK_ERR_UNSUPPORTED,
      "JS/TS source evaluation is excluded in -lean slices; precompile .hbc or unset HERMES_LEAN=1");
#else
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
#endif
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
    const std::string &u8 = ensure_last_err_u8(rt);
    if (st == napi_generic_failure ||
        u8.find("bytecode") != std::string::npos ||
        u8.find("Bytecode") != std::string::npos ||
        u8.find("magic") != std::string::npos ||
        u8.find("Magic") != std::string::npos) {
      rt->last_err_code = HK_ERR_BYTECODE;
      return HK_ERR_BYTECODE;
    }
    return err_rc;
  }
  return box_napi_value(rt, res, out_opt);
}

int32_t hk_eval_utf8_with_source_map(
    hk_runtime *rt,
    const uint8_t *src_utf8,
    size_t src_len,
    const uint8_t *map_utf8,
    size_t map_len,
    const char *source_url,
    hk_value **out_opt) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!src_utf8 && src_len > 0) return HK_ERR_INVALID_ARG;
#ifdef HERMES_KIT_LEAN
  (void)map_utf8;
  (void)map_len;
  (void)source_url;
  (void)out_opt;
  return set_error_cstr(
      rt,
      HK_ERR_UNSUPPORTED,
      "JS/TS source evaluation is excluded in -lean slices; precompile .hbc or unset HERMES_LEAN=1");
#else
  struct OwnedStringBuffer final : public facebook::jsi::Buffer {
    std::string text;
    OwnedStringBuffer(const uint8_t *p, size_t n)
        : text(p ? reinterpret_cast<const char *>(p) : "", n) {}
    size_t size() const override { return text.size(); }
    const uint8_t *data() const override {
      return reinterpret_cast<const uint8_t *>(text.data());
    }
  };
  try {
    auto src_buf = std::make_shared<OwnedStringBuffer>(src_utf8, src_len);
    std::shared_ptr<const facebook::jsi::Buffer> map_buf;
    if (map_utf8 && map_len > 0) {
      map_buf = std::make_shared<OwnedStringBuffer>(map_utf8, map_len);
    }
    facebook::jsi::Value jv = rt->vm->evaluateJavaScriptWithSourceMap(
        src_buf, map_buf, source_url ? source_url : "<eval>");
    if (!out_opt) return HK_OK;
    if (jv.isUndefined()) return hk_value_undefined(rt, out_opt);
    if (jv.isNull()) return hk_value_null(rt, out_opt);
    if (jv.isBool()) return hk_value_from_bool(rt, jv.getBool() ? 1 : 0, out_opt);
    if (jv.isNumber()) return hk_value_from_f64(rt, jv.getNumber(), out_opt);
    static const char *kTmpSlot = "__hk_sm_res";
    rt->vm->global().setProperty(*rt->vm, kTmpSlot, std::move(jv));
    HandleScopeGuard scope(rt->env);
    napi_value g = nullptr, nv = nullptr;
    napi_get_global(rt->env, &g);
    napi_get_named_property(rt->env, g, kTmpSlot, &nv);
    napi_value key = nullptr;
    napi_create_string_utf8(rt->env, kTmpSlot, NAPI_AUTO_LENGTH, &key);
    bool deleted = false;
    napi_delete_property(rt->env, g, key, &deleted);
    return box_napi_value(rt, nv, out_opt);
  } catch (const facebook::jsi::JSError &e) {
    std::string full = e.getMessage();
    const std::string &st = e.getStack();
    if (!st.empty()) {
      if (!full.empty()) full.push_back('\n');
      full.append(st);
    }
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, full.c_str());
  } catch (const std::exception &e) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, e.what());
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, "evaluateJavaScriptWithSourceMap failed");
  }
#endif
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

int32_t hk_get_heap_info(
    hk_runtime *rt,
    int32_t include_expensive,
    hk_heap_info *out) {
  if (!out) return HK_ERR_INVALID_ARG;
  std::memset(out, 0, sizeof(*out));
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  try {
    auto info = rt->vm->instrumentation().getHeapInfo(include_expensive != 0);
    auto rd = [&](const char *k) -> uint64_t {
      auto it = info.find(k);
      if (it == info.end() || it->second < 0) return 0;
      return static_cast<uint64_t>(it->second);
    };
    out->allocated_bytes = rd("hermes_allocatedBytes");
    out->heap_size_bytes = rd("hermes_heapSize");
    out->total_allocated_bytes = rd("hermes_totalAllocatedBytes");
    out->peak_allocated_bytes = rd("hermes_peakAllocatedBytes");
    out->peak_live_after_gc_bytes = rd("hermes_peakLiveAfterGC");
    out->external_bytes = rd("hermes_externalBytes");
    out->malloc_size_estimate = rd("hermes_mallocSizeEstimate");
    out->num_collections = rd("hermes_numCollections");
    return HK_OK;
  } catch (const std::exception &e) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, e.what());
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, "getHeapInfo failed");
  }
}

int32_t hk_get_heap_info_json(
    hk_runtime *rt,
    int32_t include_expensive,
    uint8_t **json_out,
    size_t *len_out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  try {
    auto info = rt->vm->instrumentation().getHeapInfo(include_expensive != 0);
    std::ostringstream os;
    os << '{';
    bool first = true;
    for (const auto &kv : info) {
      if (!first) os << ',';
      first = false;
      os << '"';
      for (unsigned char c : kv.first) {
        if (c == '"' || c == '\\') os << '\\' << static_cast<char>(c);
        else if (c >= 0x20) os << static_cast<char>(c);
      }
      os << "\":" << kv.second;
    }
    os << '}';
    return malloc_bytes_from_str(os.str(), json_out, len_out);
  } catch (const std::exception &e) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, e.what());
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_JS_EXCEPTION, "getHeapInfo JSON failed");
  }
}

int32_t hk_create_heap_snapshot_file(
    hk_runtime *rt,
    const char *path_utf8,
    int32_t capture_numeric) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!path_utf8 || !path_utf8[0]) return HK_ERR_INVALID_ARG;
  try {
    facebook::jsi::Instrumentation::HeapSnapshotOptions opts;
    opts.captureNumericValue = (capture_numeric != 0);
    rt->vm->instrumentation().createSnapshotToFile(path_utf8, opts);
    return HK_OK;
  } catch (const std::exception &e) {
    return set_error_cstr(rt, HK_ERR_UNSUPPORTED, e.what());
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_UNSUPPORTED, "heap snapshot unsupported in this slice");
  }
}

int32_t hk_create_heap_snapshot_bytes(
    hk_runtime *rt,
    int32_t capture_numeric,
    uint8_t **json_out,
    size_t *len_out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  try {
    facebook::jsi::Instrumentation::HeapSnapshotOptions opts;
    opts.captureNumericValue = (capture_numeric != 0);
    std::ostringstream ss;
    rt->vm->instrumentation().createSnapshotToStream(ss, opts);
    return malloc_bytes_from_str(ss.str(), json_out, len_out);
  } catch (const std::exception &e) {
    return set_error_cstr(rt, HK_ERR_UNSUPPORTED, e.what());
  } catch (...) {
    return set_error_cstr(rt, HK_ERR_UNSUPPORTED, "heap snapshot unsupported in this slice");
  }
}

int32_t hk_sampling_profiler_enable(hk_runtime *rt, double mean_hz) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  auto *root = get_root_api();
  if (!root) return set_error_cstr(rt, HK_ERR_UNSUPPORTED, "HermesRootAPI unavailable");
  try {
    rt->vm->registerForProfiling();
    rt->profiling_registered = true;
    root->enableSamplingProfiler(mean_hz > 0.0 ? mean_hz : 100.0);
    return HK_OK;
  } catch (const std::exception &e) {
    rt->profiling_registered = false;
    return set_error_cstr(rt, HK_ERR_UNSUPPORTED, e.what());
  } catch (...) {
    rt->profiling_registered = false;
    return set_error_cstr(rt, HK_ERR_UNSUPPORTED, "sampling profiler unsupported on this platform");
  }
}

int32_t hk_sampling_profiler_disable_and_dump(
    hk_runtime *rt,
    uint8_t **devtools_json_out,
    size_t *len_out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  auto *root = get_root_api();
  if (!root || !rt->profiling_registered) {
    return set_error_cstr(rt, HK_ERR_INVALID_ARG, "sampling profiler is not active on this runtime");
  }
  try {
    root->disableSamplingProfiler();
    std::ostringstream ss;
    rt->vm->sampledTraceToStreamInDevToolsFormat(ss);
    rt->vm->unregisterForProfiling();
    rt->profiling_registered = false;
    return malloc_bytes_from_str(ss.str(), devtools_json_out, len_out);
  } catch (const std::exception &e) {
    rt->profiling_registered = false;
    return set_error_cstr(rt, HK_ERR_UNSUPPORTED, e.what());
  } catch (...) {
    rt->profiling_registered = false;
    return set_error_cstr(rt, HK_ERR_UNSUPPORTED, "sampling profiler dump failed");
  }
}

int32_t hk_cdp_session_new(
    hk_runtime *rt,
    int32_t context_id,
    hk_cdp_state *consume_state_opt,
    hk_cdp_message_fn on_message,
    void *user_data,
    hk_finalizer_fn finalize_user_data,
    hk_cdp_session **out_cdp) {
  if (!out_cdp) {
    if (finalize_user_data) finalize_user_data(user_data);
    return HK_ERR_INVALID_ARG;
  }
  *out_cdp = nullptr;
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) {
    if (finalize_user_data) finalize_user_data(user_data);
    return rc;
  }
#ifdef HERMES_ENABLE_DEBUGGER
  drain_orphaned_cdp_on_owner(rt);
  {
    std::lock_guard<std::mutex> lk(rt->cdp_mu);
    if (rt->active_cdp) {
      if (finalize_user_data) finalize_user_data(user_data);
      return set_error_cstr(rt, HK_ERR_INVALID_ARG, "a CDP session is already attached to this runtime");
    }
  }
  try {
    auto cdp = std::make_unique<hk_cdp_session>();
    cdp->rt = rt;
    cdp->cb_state->on_message = on_message;
    cdp->cb_state->user_data = user_data;
    cdp->cb_state->finalize_user_data = finalize_user_data;
    cdp->task_state->rt.store(rt, std::memory_order_release);
    if (!rt->cdp_debug_api) {
      rt->cdp_debug_api = facebook::hermes::cdp::CDPDebugAPI::create(*rt->vm);
    }

    facebook::hermes::cdp::State initial_state{};
    if (consume_state_opt) {
      initial_state = std::move(consume_state_opt->inner);
      delete consume_state_opt;
    }

    hk_cdp_session *raw_cdp = cdp.get();
    auto ts = cdp->task_state;
    auto cbs = cdp->cb_state;
    facebook::hermes::cdp::CDPDebugAPI *dbg_api = rt->cdp_debug_api.get();
    cdp->agent = facebook::hermes::cdp::CDPAgent::create(
        context_id > 0 ? context_id : 1,
        *dbg_api,
        [ts, dbg_api](facebook::hermes::debugger::RuntimeTask task) {
          if (ts->closed.load(std::memory_order_acquire)) return;
          {
            std::lock_guard<std::mutex> lk(ts->task_mu);
            ts->tasks.push_back(std::move(task));
          }
          if (ts->detaching.load(std::memory_order_acquire)) {
            return;
          }
          /* Trigger debugger interrupt BEFORE notifying host wakeup so a paused
           * home thread holding the host GIL cannot deadlock waiting for resume
           * while the WebSocket thread blocks on notify_runtime_wakeup. */
          if (dbg_api && !ts->closed.load(std::memory_order_acquire)) {
            dbg_api->asyncDebuggerAPI().triggerInterrupt_TS(
                [ts](facebook::hermes::HermesRuntime &) {
                  cdp_drain_task_state(ts.get());
                });
          }
          hk_runtime *owner_rt = ts->rt.load(std::memory_order_acquire);
          if (owner_rt) {
            notify_runtime_wakeup(owner_rt);
          }
        },
        [cbs](const std::string &json) {
          if (cbs->closed.load(std::memory_order_acquire)) return;
          hk_cdp_message_fn cb = nullptr;
          void *ud = nullptr;
          {
            std::lock_guard<std::mutex> lk(cbs->cb_mu);
            cb = cbs->on_message;
            ud = cbs->user_data;
          }
          if (cb) {
            cb(ud, json.data(), json.size());
          }
        },
        std::move(initial_state));

    {
      std::lock_guard<std::mutex> lk(rt->cdp_mu);
      rt->active_cdp = raw_cdp;
    }
    *out_cdp = cdp.release();
    return HK_OK;
  } catch (const std::exception &e) {
    if (finalize_user_data) finalize_user_data(user_data);
    return set_error_cstr(rt, HK_ERR_OOM, e.what());
  } catch (...) {
    if (finalize_user_data) finalize_user_data(user_data);
    return set_error_cstr(rt, HK_ERR_OOM, "failed to create CDPAgent");
  }
#else
  (void)context_id;
  if (consume_state_opt) delete consume_state_opt;
  if (finalize_user_data) finalize_user_data(user_data);
  (void)on_message;
  return set_error_cstr(
      rt,
      HK_ERR_UNSUPPORTED,
      "CDP debugger is not compiled into this release hermes-kit slice; build/use the -dbg slice (HERMES_DEBUGGER=1)");
#endif
}

void hk_cdp_session_close(hk_cdp_session *cdp) {
  if (!cdp) return;
  try {
#ifdef HERMES_ENABLE_DEBUGGER
    cdp_detach_from_runtime(cdp);
#endif
    hk_finalizer_fn fin = nullptr;
    void *ud = nullptr;
    if (cdp->cb_state) {
      cdp->cb_state->closed.store(true, std::memory_order_release);
      std::lock_guard<std::mutex> lk(cdp->cb_state->cb_mu);
      fin = cdp->cb_state->finalize_user_data;
      ud = cdp->cb_state->user_data;
      cdp->cb_state->on_message = nullptr;
      cdp->cb_state->user_data = nullptr;
      cdp->cb_state->finalize_user_data = nullptr;
    }
    if (fin) fin(ud);
    delete cdp;
  } catch (...) {
  }
}

int32_t hk_cdp_handle_command(
    hk_cdp_session *cdp,
    const char *json_utf8,
    size_t json_len) {
  if (!cdp || !cdp->cb_state || cdp->cb_state->closed.load(std::memory_order_acquire)) return HK_ERR_CLOSED;
  if (!json_utf8 || json_len == 0) return HK_ERR_INVALID_ARG;
#ifdef HERMES_ENABLE_DEBUGGER
  if (!cdp->agent) return HK_ERR_CLOSED;
  try {
    cdp->agent->handleCommand(std::string(json_utf8, json_len));
    return HK_OK;
  } catch (...) {
    return HK_ERR_JS_EXCEPTION;
  }
#else
  return HK_ERR_UNSUPPORTED;
#endif
}

int32_t hk_cdp_enable_runtime(hk_cdp_session *cdp) {
  if (!cdp || !cdp->cb_state || cdp->cb_state->closed.load(std::memory_order_acquire)) return HK_ERR_CLOSED;
#ifdef HERMES_ENABLE_DEBUGGER
  if (!cdp->agent) return HK_ERR_CLOSED;
  try {
    cdp->agent->enableRuntimeDomain();
    return HK_OK;
  } catch (...) {
    return HK_ERR_JS_EXCEPTION;
  }
#else
  return HK_ERR_UNSUPPORTED;
#endif
}

int32_t hk_cdp_enable_debugger(hk_cdp_session *cdp) {
  if (!cdp || !cdp->cb_state || cdp->cb_state->closed.load(std::memory_order_acquire)) return HK_ERR_CLOSED;
#ifdef HERMES_ENABLE_DEBUGGER
  if (!cdp->agent) return HK_ERR_CLOSED;
  try {
    cdp->agent->enableDebuggerDomain();
    return HK_OK;
  } catch (...) {
    return HK_ERR_JS_EXCEPTION;
  }
#else
  return HK_ERR_UNSUPPORTED;
#endif
}

int32_t hk_cdp_service_tasks(hk_cdp_session *cdp, int32_t *ran_out) {
  if (ran_out) *ran_out = 0;
  if (!cdp || !cdp->cb_state || cdp->cb_state->closed.load(std::memory_order_acquire) || !cdp->rt) return HK_ERR_CLOSED;
  int32_t rc = check_rt(cdp->rt);
  if (rc != HK_OK) return rc;
#ifdef HERMES_ENABLE_DEBUGGER
  try {
    int32_t n = cdp_drain_internal(cdp);
    if (ran_out) *ran_out = n;
    return HK_OK;
  } catch (...) {
    return HK_ERR_JS_EXCEPTION;
  }
#else
  return HK_ERR_UNSUPPORTED;
#endif
}

int32_t hk_cdp_extract_state(hk_cdp_session *cdp, hk_cdp_state **out_state) {
  if (!out_state) return HK_ERR_INVALID_ARG;
  *out_state = nullptr;
  if (!cdp || !cdp->cb_state || cdp->cb_state->closed.load(std::memory_order_acquire)) return HK_ERR_CLOSED;
#ifdef HERMES_ENABLE_DEBUGGER
  if (!cdp->agent) return HK_ERR_CLOSED;
  try {
    auto *st = new hk_cdp_state{cdp->agent->getState()};
    *out_state = st;
    return HK_OK;
  } catch (...) {
    return HK_ERR_OOM;
  }
#else
  return HK_ERR_UNSUPPORTED;
#endif
}

void hk_cdp_state_free(hk_cdp_state *state) {
  try {
    delete state;
  } catch (...) {
  }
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
    val->detached_from_domain.store(true, std::memory_order_release);
  }
  if (to_del && rt->env) {
    napi_delete_reference(rt->env, to_del);
  }
  return HK_OK;
}

void hk_value_retire(hk_value *val) {
  if (!val) return;
  try {
    if (val->shell_retired.exchange(true, std::memory_order_acq_rel)) {
      return;
    }
    ValueDomain *dom = val->domain;
    if (dom) {
      if (!val->detached_from_domain.load(std::memory_order_acquire)) {
        std::lock_guard<std::mutex> lk(dom->mu);
        val->valid.store(false, std::memory_order_release);
        if (!dom->closed) {
          if (val->ref) {
            dom->retired_refs.push_back(val->ref);
            dom->retired_count.fetch_add(1, std::memory_order_relaxed);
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
        val->detached_from_domain.store(true, std::memory_order_release);
      }
      /* Push into bounded pool BEFORE `dom->release()` so `~ValueDomain()` frees
       * pooled shells if this was the final surviving reference after rt close. */
      recycle_hk_value(dom, val);
      dom->release();
      return;
    }
    delete val;
  } catch (...) {
  }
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
    st = napi_add_finalizer(rt->env, js_fn, entry, ns_entry_finalize, nullptr, nullptr);
    if (st != napi_ok) {
      ns_entry_finalize(rt->env, entry, nullptr);
      if (shared) shared->release_one();
      return capture_napi_error(rt, st, "napi_add_finalizer failed");
    }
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
    st = napi_add_finalizer(rt->env, js_fn, entry, ns_entry_finalize, nullptr, nullptr);
    if (st != napi_ok) {
      ns_entry_finalize(rt->env, entry, nullptr);
      if (shared) shared->release_one();
      return capture_napi_error(rt, st, "napi_add_finalizer failed");
    }
    st = napi_set_named_property(rt->env, ns_obj, ops[static_cast<size_t>(i)].c_str(), js_fn);
    if (st != napi_ok) {
      if (shared) shared->release_one();
      return capture_napi_error(rt, st, "set integer op failed");
    }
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

int32_t hk_call_arg_is_strict_value(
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
  if (!ctx || !ctx->env) return;
  HandleScopeGuard scope(ctx->env);
  napi_value msg_val = nullptr;
  napi_status st = (msg && msg_len > 0)
      ? napi_create_string_utf16(
            ctx->env, reinterpret_cast<const char16_t *>(msg), msg_len, &msg_val)
      : napi_create_string_utf8(ctx->env, "Host error", NAPI_AUTO_LENGTH, &msg_val);
  napi_value err_val = nullptr;
  if (st == napi_ok && msg_val &&
      napi_create_error(ctx->env, nullptr, msg_val, &err_val) == napi_ok && err_val) {
    napi_throw(ctx->env, err_val);
  } else {
    napi_throw_error(ctx->env, nullptr, "Host error");
  }
  ctx->threw = true;
}

} // extern "C"

namespace {

static bool fill_os_csprng(uint8_t *dst, size_t len) {
  if (len == 0) return true;
#if defined(_WIN32)
  size_t off = 0;
  while (off < len) {
    unsigned long chunk = (len - off > 0x7FFFFFFFul) ? 0x7FFFFFFFul : (unsigned long)(len - off);
    if (!SystemFunction036(dst + off, chunk)) return false;
    off += (size_t)chunk;
  }
  return true;
#elif defined(__APPLE__) || defined(__ANDROID__)
  arc4random_buf(dst, len);
  return true;
#else
  int fd = open("/dev/urandom", O_RDONLY | O_CLOEXEC);
  if (fd < 0) return false;
  size_t off = 0;
  while (off < len) {
    ssize_t r = read(fd, dst + off, len - off);
    if (r <= 0) {
      close(fd);
      return false;
    }
    off += (size_t)r;
  }
  close(fd);
  return true;
#endif
}

static bool is_integer_typedarray(napi_typedarray_type t) {
  switch (t) {
    case napi_int8_array:
    case napi_uint8_array:
    case napi_uint8_clamped_array:
    case napi_int16_array:
    case napi_uint16_array:
    case napi_int32_array:
    case napi_uint32_array:
    case napi_bigint64_array:
    case napi_biguint64_array:
      return true;
    default:
      return false;
  }
}

static napi_value builtin_crypto_get_random_values(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = nullptr;
  napi_get_cb_info(env, info, &argc, &arg0, nullptr, nullptr);
  bool is_ta = false;
  if (argc < 1 || !arg0 || napi_is_typedarray(env, arg0, &is_ta) != napi_ok || !is_ta) {
    napi_throw_type_error(env, "ERR_INVALID_ARG", "crypto.getRandomValues requires an integer TypedArray");
    return nullptr;
  }
  napi_typedarray_type ta_type = napi_uint8_array;
  size_t elem_len = 0;
  void *data = nullptr;
  napi_value ab = nullptr;
  size_t byte_off = 0;
  if (napi_get_typedarray_info(env, arg0, &ta_type, &elem_len, &data, &ab, &byte_off) != napi_ok ||
      !is_integer_typedarray(ta_type)) {
    napi_throw_type_error(env, "ERR_INVALID_ARG", "crypto.getRandomValues requires an integer TypedArray");
    return nullptr;
  }
  bool detached = false;
  if (ab && napi_is_detached_arraybuffer(env, ab, &detached) == napi_ok && detached) {
    napi_throw_type_error(env, "ERR_DETACHED", "crypto.getRandomValues: ArrayBuffer is detached");
    return nullptr;
  }
  size_t elem_sz = kit_typedarray_elem_size(ta_type);
  if (elem_len > 65536u / elem_sz) {
    napi_throw_range_error(env, "QuotaExceededError", "crypto.getRandomValues quota exceeded (max 65536 bytes)");
    return nullptr;
  }
  size_t byte_len = elem_len * elem_sz;
  if (byte_len > 0 && data) {
    if (!fill_os_csprng(static_cast<uint8_t *>(data), byte_len)) {
      napi_throw_error(env, "ERR_CSPRNG", "OS CSPRNG failed");
      return nullptr;
    }
  }
  return arg0;
}

static napi_value builtin_crypto_random_uuid(napi_env env, napi_callback_info info) {
  (void)info;
  uint8_t b[16];
  if (!fill_os_csprng(b, sizeof(b))) {
    napi_throw_error(env, "ERR_CSPRNG", "OS CSPRNG failed");
    return nullptr;
  }
  b[6] = (b[6] & 0x0Fu) | 0x40u;
  b[8] = (b[8] & 0x3Fu) | 0x80u;
  static const char hex[] = "0123456789abcdef";
  char uuid[36];
  int p = 0;
  for (int i = 0; i < 16; ++i) {
    if (i == 4 || i == 6 || i == 8 || i == 10) uuid[p++] = '-';
    uuid[p++] = hex[(b[i] >> 4) & 0x0Fu];
    uuid[p++] = hex[b[i] & 0x0Fu];
  }
  napi_value out = nullptr;
  napi_create_string_utf8(env, uuid, 36, &out);
  return out;
}

static napi_value builtin_performance_now(napi_env env, napi_callback_info info) {
  void *raw = nullptr;
  napi_get_cb_info(env, info, nullptr, nullptr, nullptr, &raw);
  auto *rt = static_cast<hk_runtime *>(raw);
  double ms = rt
      ? std::chrono::duration<double, std::milli>(
            std::chrono::steady_clock::now() - rt->boot_steady)
            .count()
      : 0.0;
  napi_value out = nullptr;
  napi_create_double(env, ms, &out);
  return out;
}

static void clear_timers_internal(hk_runtime *rt) {
  if (!rt) return;
  size_t cancelled_count = 0;
  for (auto &kv : rt->timers) {
    if (kv.second.cancelled) {
      kv.second.cancelled->store(true, std::memory_order_release);
      cancelled_count += 1;
    }
    if (rt->env) {
      if (kv.second.fn_ref) napi_delete_reference(rt->env, kv.second.fn_ref);
      for (napi_ref ar : kv.second.arg_refs) {
        if (ar) napi_delete_reference(rt->env, ar);
      }
    }
    napi_host_unref_loop(rt);
  }
  rt->timers.clear();
  if (cancelled_count > 0) {
    global_timer_scheduler().note_cancelled(cancelled_count);
  }
}

static void fire_timer_on_owner(hk_runtime *rt, int64_t timer_id) {
  if (!rt || rt->closed || !rt->env) return;
  auto it = rt->timers.find(timer_id);
  if (it == rt->timers.end()) return;

  HandleScopeGuard scope(rt->env);
  napi_value fn_val = nullptr;
  if (it->second.fn_ref) {
    napi_get_reference_value(rt->env, it->second.fn_ref, &fn_val);
  }
  std::vector<napi_value> argv;
  argv.reserve(it->second.arg_refs.size());
  for (napi_ref ar : it->second.arg_refs) {
    napi_value av = nullptr;
    if (ar) napi_get_reference_value(rt->env, ar, &av);
    if (!av) napi_get_undefined(rt->env, &av);
    argv.push_back(av);
  }

  if (it->second.repeat) {
    uint64_t d = it->second.delay_ms;
    global_timer_scheduler().schedule(
        std::chrono::steady_clock::now() + std::chrono::milliseconds(d),
        rt->timer_gate,
        timer_id,
        it->second.cancelled);
  } else {
    if (it->second.fn_ref) napi_delete_reference(rt->env, it->second.fn_ref);
    for (napi_ref ar : it->second.arg_refs) {
      if (ar) napi_delete_reference(rt->env, ar);
    }
    rt->timers.erase(it);
    napi_host_unref_loop(rt);
  }

  if (fn_val) {
    napi_value undef = nullptr;
    napi_get_undefined(rt->env, &undef);
    napi_value ignored = nullptr;
    napi_status call_st = napi_call_function(
        rt->env, undef, fn_val, argv.size(), argv.empty() ? nullptr : argv.data(), &ignored);
    if (call_st != napi_ok) {
      (void)capture_napi_error(rt, call_st, "uncaught timer callback exception");
    }
  }
}

static napi_value schedule_timer_common(
    napi_env env,
    napi_callback_info info,
    bool repeat,
    bool immediate) {
  size_t argc = 0;
  void *raw = nullptr;
  napi_get_cb_info(env, info, &argc, nullptr, nullptr, &raw);
  auto *rt = static_cast<hk_runtime *>(raw);
  if (!rt || rt->closed) return nullptr;

  std::vector<napi_value> args(argc > 0 ? argc : 1);
  napi_get_cb_info(env, info, &argc, args.data(), nullptr, nullptr);
  if (argc < 1) {
    napi_throw_type_error(env, "ERR_TIMER_CB", "timer requires a callback function");
    return nullptr;
  }
  napi_valuetype cb_t = napi_undefined;
  if (napi_typeof(env, args[0], &cb_t) != napi_ok || cb_t != napi_function) {
    napi_throw_type_error(env, "ERR_TIMER_CB", "timer callback must be a function");
    return nullptr;
  }

  uint64_t delay_ms = 0;
  size_t extra_start = 1;
  if (!immediate) {
    extra_start = 2;
    if (argc >= 2) {
      double d = 0.0;
      if (napi_get_value_double(env, args[1], &d) == napi_ok && std::isfinite(d) && d > 0.0) {
        delay_ms = d > 2147483647.0 ? 2147483647ull : static_cast<uint64_t>(d);
      }
    }
    if (repeat && delay_ms == 0) delay_ms = 1;
  }

  TimerEntry entry;
  entry.id = rt->next_timer_id++;
  entry.delay_ms = delay_ms;
  entry.repeat = repeat;
  entry.cancelled = std::make_shared<std::atomic<bool>>(false);
  auto cancel_flag = entry.cancelled;
  napi_create_reference(env, args[0], 1, &entry.fn_ref);
  for (size_t i = extra_start; i < argc; ++i) {
    napi_ref ar = nullptr;
    napi_create_reference(env, args[i], 1, &ar);
    entry.arg_refs.push_back(ar);
  }
  int64_t id = entry.id;
  rt->timers.emplace(id, std::move(entry));
  napi_host_ref_loop(rt);

  if (immediate) {
    bool wake = false;
    {
      std::lock_guard<std::mutex> tlk(rt->task_mu);
      if (!rt->closing_tasks) {
        rt->main_tasks.emplace_back([rt, id]() { fire_timer_on_owner(rt, id); });
        wake = true;
      }
    }
    if (wake) notify_runtime_wakeup(rt);
  } else {
    global_timer_scheduler().schedule(
        std::chrono::steady_clock::now() + std::chrono::milliseconds(delay_ms),
        rt->timer_gate,
        id,
        cancel_flag);
  }

  napi_value out_id = nullptr;
  napi_create_int64(env, id, &out_id);
  return out_id;
}

static napi_value builtin_set_timeout(napi_env env, napi_callback_info info) {
  return schedule_timer_common(env, info, false, false);
}
static napi_value builtin_set_interval(napi_env env, napi_callback_info info) {
  return schedule_timer_common(env, info, true, false);
}
static napi_value builtin_set_immediate(napi_env env, napi_callback_info info) {
  return schedule_timer_common(env, info, false, true);
}

static napi_value builtin_clear_timer(napi_env env, napi_callback_info info) {
  size_t argc = 1;
  napi_value arg0 = nullptr;
  void *raw = nullptr;
  napi_get_cb_info(env, info, &argc, &arg0, nullptr, &raw);
  auto *rt = static_cast<hk_runtime *>(raw);
  if (rt && !rt->closed && argc >= 1 && arg0) {
    int64_t id = 0;
    if (napi_get_value_int64(env, arg0, &id) == napi_ok && id > 0) {
      auto it = rt->timers.find(id);
      if (it != rt->timers.end()) {
        if (it->second.cancelled) {
          it->second.cancelled->store(true, std::memory_order_release);
          global_timer_scheduler().note_cancelled(1);
        }
        if (it->second.fn_ref) napi_delete_reference(env, it->second.fn_ref);
        for (napi_ref ar : it->second.arg_refs) {
          if (ar) napi_delete_reference(env, ar);
        }
        rt->timers.erase(it);
        napi_host_unref_loop(rt);
      }
    }
  }
  napi_value undef = nullptr;
  napi_get_undefined(env, &undef);
  return undef;
}

template <int32_t Level>
static napi_value builtin_console_method(napi_env env, napi_callback_info info) {
  size_t argc = 0;
  void *raw = nullptr;
  napi_get_cb_info(env, info, &argc, nullptr, nullptr, &raw);
  auto *rt = static_cast<hk_runtime *>(raw);
  hk_console_fn sink = nullptr;
  void *sink_ud = nullptr;
  if (rt) {
    std::lock_guard<std::mutex> lk(rt->console_mu);
    sink = rt->console_fn;
    sink_ud = rt->console_data;
  }
  if (sink) {
    std::vector<napi_value> args(argc > 0 ? argc : 1);
    napi_get_cb_info(env, info, &argc, args.data(), nullptr, nullptr);
    std::u16string joined;
    for (size_t i = 0; i < argc; ++i) {
      if (i > 0) joined.push_back(u' ');
      napi_value str_v = nullptr;
      if (napi_coerce_to_string(env, args[i], &str_v) == napi_ok && str_v) {
        size_t len = 0;
        if (napi_get_value_string_utf16(env, str_v, nullptr, 0, &len) == napi_ok && len > 0) {
          size_t cur = joined.size();
          joined.resize(cur + len + 1);
          size_t copied = 0;
          napi_get_value_string_utf16(env, str_v, joined.data() + cur, len + 1, &copied);
          joined.resize(cur + copied);
        }
      }
    }
    sink(sink_ud, Level, reinterpret_cast<const uint16_t *>(joined.data()), joined.size());
  }
  napi_value undef = nullptr;
  napi_get_undefined(env, &undef);
  return undef;
}

#ifdef HERMES_ENABLE_DEBUGGER
static void install_inspector_console_globals(hk_runtime *rt) {
  if (!rt || !rt->vm) return;
  auto &hermes_rt = *rt->vm;
  facebook::jsi::Object con_obj(hermes_rt);

  struct InspectorConsoleSpec {
    const char *name;
    facebook::hermes::cdp::ConsoleAPIType cdp_type;
    int32_t hook_level;
    bool invoke_hook;
    bool is_assert;
  };
  const InspectorConsoleSpec specs[] = {
      {"log", facebook::hermes::cdp::ConsoleAPIType::kLog, 0, true, false},
      {"info", facebook::hermes::cdp::ConsoleAPIType::kInfo, 1, true, false},
      {"warn", facebook::hermes::cdp::ConsoleAPIType::kWarning, 2, true, false},
      {"error", facebook::hermes::cdp::ConsoleAPIType::kError, 3, true, false},
      {"debug", facebook::hermes::cdp::ConsoleAPIType::kDebug, 4, true, false},
      {"trace", facebook::hermes::cdp::ConsoleAPIType::kTrace, 4, true, false},
      {"dir", facebook::hermes::cdp::ConsoleAPIType::kDir, 0, true, false},
      {"table", facebook::hermes::cdp::ConsoleAPIType::kTable, 0, true, false},
      {"group", facebook::hermes::cdp::ConsoleAPIType::kStartGroup, 0, true, false},
      {"groupCollapsed", facebook::hermes::cdp::ConsoleAPIType::kStartGroupCollapsed, 0, true, false},
      {"groupEnd", facebook::hermes::cdp::ConsoleAPIType::kEndGroup, 0, false, false},
      {"clear", facebook::hermes::cdp::ConsoleAPIType::kClear, 0, false, false},
      {"assert", facebook::hermes::cdp::ConsoleAPIType::kAssert, 3, true, true},
  };

  for (const auto &sp : specs) {
    auto prop = facebook::jsi::PropNameID::forAscii(hermes_rt, sp.name);
    auto fn = facebook::jsi::Function::createFromHostFunction(
        hermes_rt,
        prop,
        0,
        [rt, sp](
            facebook::jsi::Runtime &jsi_rt,
            const facebook::jsi::Value &,
            const facebook::jsi::Value *args_ptr,
            size_t count) -> facebook::jsi::Value {
          if (!rt || rt->closed) return facebook::jsi::Value::undefined();

          size_t start_idx = 0;
          if (sp.is_assert) {
            if (count > 0) {
              bool cond_ok = false;
              try {
                cond_ok = jsi_rt.global()
                              .getPropertyAsFunction(jsi_rt, "Boolean")
                              .call(jsi_rt, args_ptr[0])
                              .getBool();
              } catch (...) {
                cond_ok = false;
              }
              if (cond_ok) {
                return facebook::jsi::Value::undefined();
              }
              start_idx = 1;
            }
          }

          if (rt->cdp_debug_api && rt->vm) {
            std::vector<facebook::jsi::Value> cdp_args;
            if (sp.is_assert && start_idx >= count) {
              cdp_args.emplace_back(
                  facebook::jsi::String::createFromAscii(jsi_rt, "Assertion failed"));
            } else {
              cdp_args.reserve(count - start_idx);
              for (size_t i = start_idx; i < count; ++i) {
                cdp_args.emplace_back(jsi_rt, args_ptr[i]);
              }
            }
            double ts_ms = std::chrono::duration<double, std::milli>(
                               std::chrono::system_clock::now().time_since_epoch())
                               .count();
            facebook::hermes::debugger::StackTrace st{};
            if (sp.cdp_type != facebook::hermes::cdp::ConsoleAPIType::kClear) {
              st = rt->vm->getDebugger().captureStackTrace();
            }
            rt->cdp_debug_api->addConsoleMessage(
                facebook::hermes::cdp::ConsoleMessage(
                    ts_ms, sp.cdp_type, std::move(cdp_args), std::move(st)));
          }

          hk_console_fn sink = nullptr;
          void *sink_ud = nullptr;
          if (sp.invoke_hook) {
            std::lock_guard<std::mutex> lk(rt->console_mu);
            sink = rt->console_fn;
            sink_ud = rt->console_data;
          }
          if (sink) {
            std::u16string joined;
            if (sp.is_assert && start_idx >= count) {
              utf8_to_u16_lossy("Assertion failed", 16, joined);
            } else {
              facebook::jsi::Function string_ctor =
                  jsi_rt.global().getPropertyAsFunction(jsi_rt, "String");
              std::u16string part;
              for (size_t i = start_idx; i < count; ++i) {
                if (i > start_idx) joined.push_back(u' ');
                try {
                  std::string u8 =
                      string_ctor.call(jsi_rt, args_ptr[i]).getString(jsi_rt).utf8(jsi_rt);
                  utf8_to_u16_lossy(u8.data(), u8.size(), part);
                  joined.append(part);
                } catch (...) {
                  joined.append(u"[object]");
                }
              }
            }
            sink(
                sink_ud,
                sp.hook_level,
                reinterpret_cast<const uint16_t *>(joined.data()),
                joined.size());
          }
          return facebook::jsi::Value::undefined();
        });
    con_obj.setProperty(hermes_rt, prop, std::move(fn));
  }

  /* Install as configurable + writable on globalThis unless already defined */
  if (!hermes_rt.global().hasProperty(hermes_rt, "console")) {
    hermes_rt.global().setProperty(hermes_rt, "console", std::move(con_obj));
  }
}
#endif

static void define_configurable_global(
    napi_env env,
    napi_value global,
    const char *name,
    napi_value val) {
  bool has_own = false;
  napi_value key = nullptr;
  napi_create_string_utf8(env, name, NAPI_AUTO_LENGTH, &key);
  if (napi_has_own_property(env, global, key, &has_own) == napi_ok && has_own) {
    return;
  }
  napi_property_descriptor desc = {
      name,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
      val,
      static_cast<napi_property_attributes>(napi_writable | napi_configurable),
      nullptr};
  napi_define_properties(env, global, 1, &desc);
}

static void install_builtin_platform_globals(hk_runtime *rt) {
  if (!rt || !rt->vm || !rt->env) return;

  /* 1. Native C++ `structuredClone(value, options)` + JSI <-> N-API serialization bridge */
  {
    namespace jsi = facebook::jsi;
    jsi::Runtime &jrt = *rt->vm;
    jsi::Function sc_fn = jsi::Function::createFromHostFunction(
        jrt,
        jsi::PropNameID::forAscii(jrt, "structuredClone"),
        1,
        [](jsi::Runtime &r, const jsi::Value &, const jsi::Value *args, size_t count) -> jsi::Value {
          if (count == 0) {
            throw jsi::JSError(r, "structuredClone requires at least 1 argument");
          }
          auto *ser_if = jsi::castInterface<jsi::ISerialization>(&r);
          if (!ser_if) {
            throw jsi::JSError(r, "ISerialization is not available");
          }
          if (count >= 2 && args[1].isObject()) {
            jsi::Object opts = args[1].asObject(r);
            if (opts.hasProperty(r, "transfer")) {
              jsi::Value tr = opts.getProperty(r, "transfer");
              if (!tr.isUndefined() && !tr.isNull()) {
                if (!tr.isObject() || !tr.asObject(r).isArray(r)) {
                  throw jsi::JSError(r, "structuredClone options.transfer must be an Array");
                }
                auto transferred = ser_if->serializeWithTransfer(args[0], tr.asObject(r).asArray(r));
                jsi::Array unpacked = ser_if->deserializeWithTransfer(transferred);
                return unpacked.getValueAtIndex(r, 0);
              }
            }
          }
          auto cloned = ser_if->serialize(args[0]);
          return ser_if->deserialize(cloned);
        });

    jsi::Function ser_bridge = jsi::Function::createFromHostFunction(
        jrt,
        jsi::PropNameID::forAscii(jrt, "__hkSer"),
        2,
        [rt](jsi::Runtime &r, const jsi::Value &, const jsi::Value *args, size_t count) -> jsi::Value {
          auto *ser_if = jsi::castInterface<jsi::ISerialization>(&r);
          if (!ser_if || count == 0) {
            throw jsi::JSError(r, "serialize failed");
          }
          auto out = std::make_unique<hk_serialized>();
          if (count >= 2 && args[1].isObject() && args[1].asObject(r).isArray(r)) {
            out->has_transfer = true;
            out->transfer_ser = ser_if->serializeWithTransfer(args[0], args[1].asObject(r).asArray(r));
          } else {
            out->has_transfer = false;
            out->shared_ser = ser_if->serialize(args[0]);
          }
          rt->bridge_ser_slot = out.release();
          return jsi::Value::undefined();
        });

    jsi::Function deser_bridge = jsi::Function::createFromHostFunction(
        jrt,
        jsi::PropNameID::forAscii(jrt, "__hkDeser"),
        0,
        [rt](jsi::Runtime &r, const jsi::Value &, const jsi::Value *, size_t) -> jsi::Value {
          auto *ser_if = jsi::castInterface<jsi::ISerialization>(&r);
          hk_serialized *s = rt->bridge_ser_slot;
          rt->bridge_ser_slot = nullptr;
          if (!ser_if || !s) {
            throw jsi::JSError(r, "deserialize failed");
          }
          if (!s->has_transfer) {
            if (!s->shared_ser) throw jsi::JSError(r, "empty SerializedValue");
            return ser_if->deserialize(s->shared_ser);
          }
          std::lock_guard<std::mutex> lk(s->mu);
          if (!s->transfer_ser) {
            throw jsi::JSError(r, "transferred SerializedValue has already been consumed");
          }
          jsi::Array unpacked = ser_if->deserializeWithTransfer(s->transfer_ser);
          return unpacked.getValueAtIndex(r, 0);
        });

    jsi::Object tmp_bag(jrt);
    tmp_bag.setProperty(jrt, "sc", std::move(sc_fn));
    tmp_bag.setProperty(jrt, "s", std::move(ser_bridge));
    tmp_bag.setProperty(jrt, "d", std::move(deser_bridge));
    jrt.global().setProperty(jrt, "__hk_init_bag__", std::move(tmp_bag));
  }

  /* 2. Bind refs & install `structuredClone`, `crypto`, `performance`, Timers, and `console` via N-API */
  HandleScopeGuard scope(rt->env);
  napi_value g = nullptr;
  napi_get_global(rt->env, &g);

  napi_value bag_key = nullptr;
  napi_create_string_utf8(rt->env, "__hk_init_bag__", NAPI_AUTO_LENGTH, &bag_key);
  napi_value bag = nullptr;
  if (napi_get_property(rt->env, g, bag_key, &bag) == napi_ok && bag) {
    napi_value sc_v = nullptr, s_v = nullptr, d_v = nullptr;
    napi_get_named_property(rt->env, bag, "sc", &sc_v);
    napi_get_named_property(rt->env, bag, "s", &s_v);
    napi_get_named_property(rt->env, bag, "d", &d_v);
    if (sc_v) define_configurable_global(rt->env, g, "structuredClone", sc_v);
    if (s_v) napi_create_reference(rt->env, s_v, 1, &rt->ser_fn_ref);
    if (d_v) napi_create_reference(rt->env, d_v, 1, &rt->deser_fn_ref);
    bool deleted = false;
    napi_delete_property(rt->env, g, bag_key, &deleted);
  }

  /* crypto.{getRandomValues, randomUUID} */
  napi_value crypto_obj = nullptr;
  napi_create_object(rt->env, &crypto_obj);
  napi_property_descriptor crypto_descs[] = {
      {"getRandomValues", nullptr, builtin_crypto_get_random_values, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), nullptr},
      {"randomUUID", nullptr, builtin_crypto_random_uuid, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), nullptr},
  };
  napi_define_properties(rt->env, crypto_obj, 2, crypto_descs);
  define_configurable_global(rt->env, g, "crypto", crypto_obj);

  /* performance.{now, timeOrigin} */
  napi_value perf_obj = nullptr;
  napi_create_object(rt->env, &perf_obj);
  napi_value origin_v = nullptr;
  napi_create_double(rt->env, rt->time_origin_ms, &origin_v);
  napi_property_descriptor perf_descs[] = {
      {"now", nullptr, builtin_performance_now, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), rt},
      {"timeOrigin", nullptr, nullptr, nullptr, nullptr, origin_v,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), nullptr},
  };
  napi_define_properties(rt->env, perf_obj, 2, perf_descs);
  define_configurable_global(rt->env, g, "performance", perf_obj);

  /* Event-loop timers: setTimeout, clearTimeout, setInterval, clearInterval, setImmediate, clearImmediate */
  struct TimerFnSpec {
    const char *name;
    napi_callback cb;
  };
  const TimerFnSpec timer_specs[] = {
      {"setTimeout", builtin_set_timeout},
      {"clearTimeout", builtin_clear_timer},
      {"setInterval", builtin_set_interval},
      {"clearInterval", builtin_clear_timer},
      {"setImmediate", builtin_set_immediate},
      {"clearImmediate", builtin_clear_timer},
  };
  for (const auto &ts : timer_specs) {
    napi_value fn_v = nullptr;
    napi_create_function(rt->env, ts.name, NAPI_AUTO_LENGTH, ts.cb, rt, &fn_v);
    if (fn_v) define_configurable_global(rt->env, g, ts.name, fn_v);
  }

  /* console.{log, info, warn, error, debug, trace, clear, ...} */
#ifdef HERMES_ENABLE_DEBUGGER
  install_inspector_console_globals(rt);
#else
  napi_value con_obj = nullptr;
  napi_create_object(rt->env, &con_obj);
  napi_property_descriptor con_descs[] = {
      {"log", nullptr, builtin_console_method<0>, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), rt},
      {"info", nullptr, builtin_console_method<1>, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), rt},
      {"warn", nullptr, builtin_console_method<2>, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), rt},
      {"error", nullptr, builtin_console_method<3>, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), rt},
      {"debug", nullptr, builtin_console_method<4>, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), rt},
      {"trace", nullptr, builtin_console_method<4>, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), rt},
      {"clear", nullptr, [](napi_env e, napi_callback_info) -> napi_value {
         napi_value u = nullptr;
         napi_get_undefined(e, &u);
         return u;
       }, nullptr, nullptr, nullptr,
       static_cast<napi_property_attributes>(napi_writable | napi_configurable), rt},
  };
  napi_define_properties(rt->env, con_obj, 7, con_descs);
  define_configurable_global(rt->env, g, "console", con_obj);
#endif
}

} // namespace

extern "C" {

int32_t hk_clear_timers(hk_runtime *rt) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  clear_timers_internal(rt);
  return HK_OK;
}

void hk_set_console_handler(
    hk_runtime *rt,
    hk_console_fn fn,
    void *user_data,
    hk_finalizer_fn finalize_user_data) {
  if (!rt || rt->closed) {
    if (finalize_user_data) finalize_user_data(user_data);
    return;
  }
  hk_finalizer_fn old_fin = nullptr;
  void *old_ud = nullptr;
  {
    std::lock_guard<std::mutex> lk(rt->console_mu);
    old_fin = rt->console_finalize;
    old_ud = rt->console_data;
    rt->console_fn = fn;
    rt->console_data = user_data;
    rt->console_finalize = finalize_user_data;
  }
  if (old_fin) old_fin(old_ud);
}

int32_t hk_value_serialize(
    hk_runtime *rt,
    const hk_value *val,
    hk_value *const *transfer_argv,
    size_t transfer_argc,
    hk_serialized **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!val || !out || !rt->ser_fn_ref) return HK_ERR_INVALID_ARG;
  *out = nullptr;

  HandleScopeGuard scope(rt->env);
  napi_value v = nullptr;
  rc = unbox_napi_value(rt, val, &v);
  if (rc != HK_OK) return rc;

  napi_value ser_fn = nullptr;
  napi_get_reference_value(rt->env, rt->ser_fn_ref, &ser_fn);
  napi_value undef = nullptr;
  napi_get_undefined(rt->env, &undef);

  napi_value call_args[2] = {v, undef};
  size_t call_argc = 1;
  if (transfer_argc > 0) {
    if (!transfer_argv) return HK_ERR_INVALID_ARG;
    napi_value tr_arr = nullptr;
    napi_create_array_with_length(rt->env, transfer_argc, &tr_arr);
    for (size_t i = 0; i < transfer_argc; ++i) {
      napi_value tv = nullptr;
      rc = unbox_napi_value(rt, transfer_argv[i], &tv);
      if (rc != HK_OK) return rc;
      napi_set_element(rt->env, tr_arr, static_cast<uint32_t>(i), tv);
    }
    call_args[1] = tr_arr;
    call_argc = 2;
  }

  rt->bridge_ser_slot = nullptr;
  napi_value ignored = nullptr;
  napi_status st = napi_call_function(rt->env, undef, ser_fn, call_argc, call_args, &ignored);
  if (st != napi_ok || !rt->bridge_ser_slot) {
    if (rt->bridge_ser_slot) {
      delete rt->bridge_ser_slot;
      rt->bridge_ser_slot = nullptr;
    }
    return capture_napi_error(rt, st, "structuredClone serialization failed");
  }
  *out = rt->bridge_ser_slot;
  rt->bridge_ser_slot = nullptr;
  return HK_OK;
}

int32_t hk_value_deserialize(
    hk_runtime *rt,
    hk_serialized *ser,
    hk_value **out) {
  int32_t rc = check_rt(rt);
  if (rc != HK_OK) return rc;
  if (!ser || !out || !rt->deser_fn_ref) return HK_ERR_INVALID_ARG;
  *out = nullptr;

  HandleScopeGuard scope(rt->env);
  napi_value deser_fn = nullptr;
  napi_get_reference_value(rt->env, rt->deser_fn_ref, &deser_fn);
  napi_value undef = nullptr;
  napi_get_undefined(rt->env, &undef);

  rt->bridge_ser_slot = ser;
  napi_value js_out = nullptr;
  napi_status st = napi_call_function(rt->env, undef, deser_fn, 0, nullptr, &js_out);
  rt->bridge_ser_slot = nullptr;
  if (st != napi_ok || !js_out) {
    return capture_napi_error(rt, st, "structuredClone deserialization failed");
  }
  return box_napi_value(rt, js_out, out);
}

void hk_serialized_free(hk_serialized *ser) {
  delete ser;
}

} // extern "C"
