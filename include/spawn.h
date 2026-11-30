/*
 * spawn.h: posix_spawn and its attributes and file actions, of
 * Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published posix_spawn(2) documentation and the
 * POSIX standard.
 */
#ifndef _SPAWN_H_
#define _SPAWN_H_

#include <AvailabilityMacros.h>
#include <sys/cdefs.h>
#include <sys/types.h>
#include <signal.h>
#include <mach/machine.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The flags of posix_spawnattr_setflags. */
#define	POSIX_SPAWN_RESETIDS		0x0001
#define	POSIX_SPAWN_SETPGROUP		0x0002
#define	POSIX_SPAWN_SETSIGDEF		0x0004
#define	POSIX_SPAWN_SETSIGMASK		0x0008
#define	POSIX_SPAWN_SETEXEC		0x0040

typedef void *posix_spawnattr_t;
typedef void *posix_spawn_file_actions_t;

__BEGIN_DECLS

int	posix_spawn(pid_t * __restrict, const char * __restrict,
	    const posix_spawn_file_actions_t *,
	    const posix_spawnattr_t * __restrict,
	    char *const __argv[__restrict], char *const __envp[__restrict]);
int	posix_spawnp(pid_t * __restrict, const char * __restrict,
	    const posix_spawn_file_actions_t *,
	    const posix_spawnattr_t * __restrict,
	    char *const __argv[__restrict], char *const __envp[__restrict]);

int	posix_spawn_file_actions_addclose(posix_spawn_file_actions_t *, int);
int	posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t *, int, int);
int	posix_spawn_file_actions_addopen(posix_spawn_file_actions_t * __restrict,
	    int, const char * __restrict, int, mode_t);
int	posix_spawn_file_actions_destroy(posix_spawn_file_actions_t *);
int	posix_spawn_file_actions_init(posix_spawn_file_actions_t *);

int	posix_spawnattr_destroy(posix_spawnattr_t *);
int	posix_spawnattr_getflags(const posix_spawnattr_t * __restrict,
	    short * __restrict);
int	posix_spawnattr_getpgroup(const posix_spawnattr_t * __restrict,
	    pid_t * __restrict);
int	posix_spawnattr_getsigdefault(const posix_spawnattr_t * __restrict,
	    sigset_t * __restrict);
int	posix_spawnattr_getsigmask(const posix_spawnattr_t * __restrict,
	    sigset_t * __restrict);
int	posix_spawnattr_init(posix_spawnattr_t *);
int	posix_spawnattr_setflags(posix_spawnattr_t *, short);
int	posix_spawnattr_setpgroup(posix_spawnattr_t *, pid_t);
int	posix_spawnattr_setsigdefault(posix_spawnattr_t * __restrict,
	    const sigset_t * __restrict);
int	posix_spawnattr_setsigmask(posix_spawnattr_t * __restrict,
	    const sigset_t * __restrict);

#if !defined(_POSIX_C_SOURCE)
#include <mach/port.h>
#include <mach/exception_types.h>
#include <mach/thread_status.h>

/* The Darwin extensions: the preferred architectures and the special
 * and exception ports of the new process. */
int	posix_spawnattr_getbinpref_np(const posix_spawnattr_t * __restrict,
	    size_t, cpu_type_t * __restrict, size_t * __restrict);
int	posix_spawnattr_setbinpref_np(posix_spawnattr_t * __restrict,
	    size_t, cpu_type_t * __restrict, size_t * __restrict);
int	posix_spawnattr_setspecialport_np(posix_spawnattr_t * __restrict,
	    mach_port_t, int);
int	posix_spawnattr_setexceptionports_np(posix_spawnattr_t * __restrict,
	    exception_mask_t, mach_port_t, exception_behavior_t,
	    thread_state_flavor_t);
#endif /* !_POSIX_C_SOURCE */

__END_DECLS

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _SPAWN_H_ */
