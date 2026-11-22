#ifndef HERMES_KIT_WATCHOS_UNISTD_SHIM_H
#define HERMES_KIT_WATCHOS_UNISTD_SHIM_H

#include_next <unistd.h>
#include <TargetConditionals.h>
#include <errno.h>

/*
 * LLVM's Unix/Program.inc guards fork/execv/execve under `#if TARGET_OS_TV`
 * but omits `TARGET_OS_WATCH`, where Apple's SDK also marks them
 * `__WATCHOS_PROHIBITED`. Hermes VM never spawns child processes at runtime.
 */
#if defined(TARGET_OS_WATCH) && TARGET_OS_WATCH
static inline int hermes_watchos_no_fork(void) {
  errno = ENOSYS;
  return -1;
}
static inline int hermes_watchos_no_exec(void) {
  errno = ENOSYS;
  return -1;
}
#define fork() hermes_watchos_no_fork()
#define execv(path, argv) hermes_watchos_no_exec()
#define execve(path, argv, envp) hermes_watchos_no_exec()
#endif

#endif
