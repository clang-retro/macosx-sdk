/*
 * CMMemoryPool.h: a pool of memory blocks that are used again (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMMEMORYPOOL_H
#define CMMEMORYPOOL_H

#include <CoreMedia/CMBase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

#ifdef __cplusplus
extern "C" {
#endif

/* A memory pool. */
typedef struct OpaqueCMMemoryPool *CMMemoryPoolRef;

/* The errors of a memory pool. */
enum {
	kCMMemoryPoolError_AllocationFailed = -15490,
	kCMMemoryPoolError_InvalidParameter = -15491
};

/* The time after which the pool frees a block that it does not use, a CFNumber of seconds. */
CM_EXPORT const CFStringRef kCMMemoryPoolOption_AgeOutPeriod CM_AVAILABLE_10_8;

/* Return the type identifier of a memory pool. */
CM_EXPORT CFTypeID CMMemoryPoolGetTypeID(void) CM_AVAILABLE_10_8;
/* Make a memory pool with OPTIONS. */
CM_EXPORT CMMemoryPoolRef CMMemoryPoolCreate(CFDictionaryRef options) CM_AVAILABLE_10_8;
/* Return the allocator of the pool. */
CM_EXPORT CFAllocatorRef CMMemoryPoolGetAllocator(CMMemoryPoolRef pool) CM_AVAILABLE_10_8;
/* Free the blocks that the pool does not use. */
CM_EXPORT void CMMemoryPoolFlush(CMMemoryPoolRef pool) CM_AVAILABLE_10_8;
/* Stop the pool; the allocator frees all the blocks after this. */
CM_EXPORT void CMMemoryPoolInvalidate(CMMemoryPoolRef pool) CM_AVAILABLE_10_8;

#ifdef __cplusplus
}
#endif

#endif

#endif
