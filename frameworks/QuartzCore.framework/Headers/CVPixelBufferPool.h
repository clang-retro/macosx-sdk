/*
 * CVPixelBufferPool.h: pools of pixel buffers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVPIXELBUFFERPOOL_H__
#define __COREVIDEO_CVPIXELBUFFERPOOL_H__

#include <QuartzCore/CVPixelBuffer.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The attributes of a pool. */
CV_EXPORT const CFStringRef kCVPixelBufferPoolMinimumBufferCountKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferPoolMaximumBufferAgeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* A pool of pixel buffers that a program can use again. */
typedef struct __CVPixelBufferPool *CVPixelBufferPoolRef;

/* Return the type of the pixel buffer pools. */
CV_EXPORT CFTypeID CVPixelBufferPoolGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Add a reference to a pool. */
CV_EXPORT CVPixelBufferPoolRef CVPixelBufferPoolRetain(CVPixelBufferPoolRef pixelBufferPool) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove a reference from a pool. */
CV_EXPORT void CVPixelBufferPoolRelease(CVPixelBufferPoolRef pixelBufferPool) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a pool of pixel buffers. */
CV_EXPORT CVReturn CVPixelBufferPoolCreate(CFAllocatorRef allocator, CFDictionaryRef poolAttributes,
    CFDictionaryRef pixelBufferAttributes, CVPixelBufferPoolRef *poolOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the attributes of a pool. */
CV_EXPORT CFDictionaryRef CVPixelBufferPoolGetAttributes(CVPixelBufferPoolRef pool) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the attributes of the pixel buffers of a pool. */
CV_EXPORT CFDictionaryRef CVPixelBufferPoolGetPixelBufferAttributes(CVPixelBufferPoolRef pool) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Get a pixel buffer from a pool. */
CV_EXPORT CVReturn CVPixelBufferPoolCreatePixelBuffer(CFAllocatorRef allocator,
    CVPixelBufferPoolRef pixelBufferPool, CVPixelBufferRef *pixelBufferOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The number of buffers above which the pool does not allocate (10.7 and later). */
CV_EXPORT const CFStringRef kCVPixelBufferPoolAllocationThresholdKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* The notification that a pool sends when a buffer becomes free. */
CV_EXPORT const CFStringRef kCVPixelBufferPoolFreeBufferNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* Make a pixel buffer from the pool, with the auxiliary attributes auxAttributes. */
CV_EXPORT CVReturn CVPixelBufferPoolCreatePixelBufferWithAuxAttributes(CFAllocatorRef allocator,
    CVPixelBufferPoolRef pixelBufferPool, CFDictionaryRef auxAttributes,
    CVPixelBufferRef *pixelBufferOut) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
