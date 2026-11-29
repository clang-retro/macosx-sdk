/*
 * CGDataConsumer.h: destinations of data, for PDF contexts and image output.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGDATACONSUMER_H_
#define CGDATACONSUMER_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

typedef struct CGDataConsumer *CGDataConsumerRef;

typedef size_t (*CGDataConsumerPutBytesCallback)(void *info, const void *buffer, size_t count);
typedef void (*CGDataConsumerReleaseInfoCallback)(void *info);

/* The callbacks of a data consumer. */
struct CGDataConsumerCallbacks {
	CGDataConsumerPutBytesCallback putBytes;
	CGDataConsumerReleaseInfoCallback releaseConsumer;
};
typedef struct CGDataConsumerCallbacks CGDataConsumerCallbacks;

CG_EXTERN CFTypeID CGDataConsumerGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGDataConsumerRef CGDataConsumerCreate(void *info, const CGDataConsumerCallbacks *callbacks);
CG_EXTERN CGDataConsumerRef CGDataConsumerCreateWithURL(CFURLRef url);
CG_EXTERN CGDataConsumerRef CGDataConsumerCreateWithCFData(CFMutableDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGDataConsumerRef CGDataConsumerRetain(CGDataConsumerRef consumer);
CG_EXTERN void CGDataConsumerRelease(CGDataConsumerRef consumer);

CG_EXTERN_C_END

#endif
