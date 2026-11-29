/*
 * CTRunDelegate.h: run delegates: callbacks that give the metrics of a run.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTRUNDELEGATE_H_
#define CTRUNDELEGATE_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTRunDelegate *CTRunDelegateRef;

typedef void (*CTRunDelegateDeallocateCallback)(void *refCon);
typedef CGFloat (*CTRunDelegateGetAscentCallback)(void *refCon);
typedef CGFloat (*CTRunDelegateGetDescentCallback)(void *refCon);
typedef CGFloat (*CTRunDelegateGetWidthCallback)(void *refCon);

/* The callbacks of a run delegate. VERSION is kCTRunDelegateCurrentVersion. */
struct CTRunDelegateCallbacks {
	CFIndex version;
	CTRunDelegateDeallocateCallback dealloc;
	CTRunDelegateGetAscentCallback getAscent;
	CTRunDelegateGetDescentCallback getDescent;
	CTRunDelegateGetWidthCallback getWidth;
};
typedef struct CTRunDelegateCallbacks CTRunDelegateCallbacks;

enum {
	kCTRunDelegateVersion1 = 1,
	kCTRunDelegateCurrentVersion = kCTRunDelegateVersion1
};

CG_EXTERN CTRunDelegateRef CTRunDelegateCreate(const CTRunDelegateCallbacks *callbacks, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void *CTRunDelegateGetRefCon(CTRunDelegateRef runDelegate) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN_C_END

#endif
