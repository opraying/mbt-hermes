#ifndef HERMES_CATALYST_SHIM_SPAWN_H
#define HERMES_CATALYST_SHIM_SPAWN_H

#include_next <spawn.h>
#include <errno.h>
#include <TargetConditionals.h>

#if !TARGET_OS_OSX
#define posix_spawn_file_actions_addchdir_np(...) (ENOSYS)
#define posix_spawn_file_actions_addchdir(...) (ENOSYS)
#define posix_spawn_file_actions_adddup2(...) (ENOSYS)
#define posix_spawn_file_actions_init(...) (0)
#define posix_spawn_file_actions_destroy(...) (0)
#define posix_spawnattr_init(...) (0)
#define posix_spawnattr_destroy(...) (0)
#define posix_spawnattr_setflags(...) (0)
#define posix_spawnattr_setsigmask(...) (0)
#define posix_spawnattr_setsigdefault(...) (0)
#define posix_spawn(...) (ENOSYS)
#define posix_spawnp(...) (ENOSYS)
#endif

#endif
