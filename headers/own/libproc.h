/*
 * libproc.h: information about processes (process lists, paths and
 * names), of Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published documentation of libproc. The structures
 * of sys/proc_info.h that proc_pidinfo and proc_pidfdinfo fill are not
 * given: pass a buffer of the size that the flavor needs.
 */
#ifndef _LIBPROC_H_
#define _LIBPROC_H_

#include <AvailabilityMacros.h>
#include <sys/cdefs.h>
#include <sys/param.h>
#include <stdint.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

__BEGIN_DECLS

/* The TYPE values of proc_listpids. */
#define PROC_ALL_PIDS		1
#define PROC_PGRP_ONLY		2
#define PROC_TTY_ONLY		3
#define PROC_UID_ONLY		4
#define PROC_RUID_ONLY		5

/* The size of the buffer for proc_pidpath. */
#define PROC_PIDPATHINFO_MAXSIZE	(4 * MAXPATHLEN)

int	proc_listpids(uint32_t type, uint32_t typeinfo, void *buffer, int buffersize);
int	proc_listpidspath(uint32_t type, uint32_t typeinfo, const char *path,
	    uint32_t pathflags, void *buffer, int buffersize);
int	proc_pidinfo(int pid, int flavor, uint64_t arg, void *buffer, int buffersize);
int	proc_pidfdinfo(int pid, int fd, int flavor, void *buffer, int buffersize);
int	proc_name(int pid, void *buffer, uint32_t buffersize);
int	proc_regionfilename(int pid, uint64_t address, void *buffer, uint32_t buffersize);
int	proc_kmsgbuf(void *buffer, uint32_t buffersize);
int	proc_pidpath(int pid, void *buffer, uint32_t buffersize);
int	proc_libversion(int *major, int *minor);

__END_DECLS

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _LIBPROC_H_ */
