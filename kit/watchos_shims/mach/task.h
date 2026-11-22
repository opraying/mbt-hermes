#ifndef HERMES_KIT_WATCHOS_MACH_TASK_SHIM_H
#define HERMES_KIT_WATCHOS_MACH_TASK_SHIM_H

#include_next <mach/task.h>
#include <TargetConditionals.h>

/*
 * LLVM's Unix/Process.inc PreventCoreFiles() guards task_get_exception_ports /
 * task_set_exception_ports under `#if !TARGET_OS_TV` and omits `TARGET_OS_WATCH`.
 */
#if defined(TARGET_OS_WATCH) && TARGET_OS_WATCH
#undef task_get_exception_ports
#undef task_set_exception_ports
#define task_get_exception_ports(...) (KERN_FAILURE)
#define task_set_exception_ports(...) (KERN_FAILURE)
#endif

#endif
