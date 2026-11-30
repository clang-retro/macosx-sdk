/*
 * OSCacheControl.h: functions that make the processor caches agree with
 * memory, for example after a program writes machine code.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published libkern documentation.
 */
#ifndef _OS_CACHE_CONTROL_H_
#define _OS_CACHE_CONTROL_H_

#include <stddef.h>
#include <sys/cdefs.h>
#include <stdint.h>
#include <AvailabilityMacros.h>

__BEGIN_DECLS

/* The functions of sys_cache_control. */
#define kCacheFunctionPrepareForExecution 1
#define kCacheFunctionFlushDcache         2

/* Do FUNCTION on the LEN bytes at START. Returns 0, or ENOTSUP. */
int sys_cache_control(int function, void *start, size_t len);

/* Make the instruction cache agree with memory for the LEN bytes at START. */
void sys_icache_invalidate(void *start, size_t len);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Write the data cache back to memory for the LEN bytes at START. */
void sys_dcache_flush(void *start, size_t len);
#endif

__END_DECLS

#endif /* _OS_CACHE_CONTROL_H_ */
