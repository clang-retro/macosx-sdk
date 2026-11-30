/*
 * CVOpenGLBufferPool.h: pools of OpenGL buffers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVOPENGLBUFFERPOOL_H__
#define __COREVIDEO_CVOPENGLBUFFERPOOL_H__

#include <QuartzCore/CVOpenGLBuffer.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The attributes of a pool. */
CV_EXPORT const CFStringRef kCVOpenGLBufferPoolMinimumBufferCountKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVOpenGLBufferPoolMaximumBufferAgeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* A pool of OpenGL buffers that a program can use again. */
typedef struct __CVOpenGLBufferPool *CVOpenGLBufferPoolRef;

/* Return the type of the OpenGL buffer pools. */
CV_EXPORT CFTypeID CVOpenGLBufferPoolGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Add a reference to a pool. */
CV_EXPORT CVOpenGLBufferPoolRef CVOpenGLBufferPoolRetain(CVOpenGLBufferPoolRef openGLBufferPool) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove a reference from a pool. */
CV_EXPORT void CVOpenGLBufferPoolRelease(CVOpenGLBufferPoolRef openGLBufferPool) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a pool of OpenGL buffers. */
CV_EXPORT CVReturn CVOpenGLBufferPoolCreate(CFAllocatorRef allocator, CFDictionaryRef poolAttributes,
    CFDictionaryRef openGLBufferAttributes, CVOpenGLBufferPoolRef *poolOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the attributes of a pool. */
CV_EXPORT CFDictionaryRef CVOpenGLBufferPoolGetAttributes(CVOpenGLBufferPoolRef pool) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the attributes of the OpenGL buffers of a pool. */
CV_EXPORT CFDictionaryRef CVOpenGLBufferPoolGetOpenGLBufferAttributes(CVOpenGLBufferPoolRef pool) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Get an OpenGL buffer from a pool. */
CV_EXPORT CVReturn CVOpenGLBufferPoolCreateOpenGLBuffer(CFAllocatorRef allocator,
    CVOpenGLBufferPoolRef openGLBufferPool, CVOpenGLBufferRef *openGLBufferOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
