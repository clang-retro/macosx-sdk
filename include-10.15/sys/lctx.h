/*
 * clang-retro macosx-sdk changed this file on 2026-12-22: the kernel-only, private, iOS, DriverKit and ARM blocks were removed with unifdef, as the xnu build and the SDK do for the user headers of macOS 10.15.
 * The original file is xnu-6153.141.1/bsd/sys/lctx.h of the Darwin sources.
 */
/*
 * TODO: remove this file
 */
#ifndef _SYS_LCTX_H_
#define _SYS_LCTX_H_

#include <sys/errno.h> /* errno, ENOSYS */
#include <sys/_types/_pid_t.h> /* pid_t */
static __inline pid_t
getlcid(pid_t pid)
{
	errno = ENOSYS;
	return -1;
}

static __inline int
setlcid(pid_t pid, pid_t lcid)
{
	errno = ENOSYS;
	return -1;
}

#define LCID_PROC_SELF  (0)
#define LCID_REMOVE     (-1)
#define LCID_CREATE     (0)

#endif  /* !_SYS_LCTX_H_ */
