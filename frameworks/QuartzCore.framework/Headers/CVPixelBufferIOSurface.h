/*
 * CVPixelBufferIOSurface.h: pixel buffers that an IOSurface backs (Mac OS X
 * 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVPIXELBUFFERIOSURFACE_H__
#define __COREVIDEO_CVPIXELBUFFERIOSURFACE_H__

#include <QuartzCore/CVPixelBuffer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if !defined(__has_include) || __has_include(<IOSurface/IOSurfaceAPI.h>)
#include <IOSurface/IOSurfaceAPI.h>
#else
typedef struct __IOSurface *IOSurfaceRef;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* The attributes of a pixel buffer that an IOSurface backs. */
CV_EXPORT const CFStringRef kCVPixelBufferIOSurfacePropertiesKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferIOSurfaceOpenGLTextureCompatibilityKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferIOSurfaceOpenGLFBOCompatibilityKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferIOSurfaceCoreAnimationCompatibilityKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the IOSurface of pixelBuffer, or NULL if no IOSurface backs it. */
CV_EXPORT IOSurfaceRef CVPixelBufferGetIOSurface(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Make a pixel buffer that the IOSurface surface backs. */
CV_EXPORT CVReturn CVPixelBufferCreateWithIOSurface(CFAllocatorRef allocator, IOSurfaceRef surface,
    CFDictionaryRef pixelBufferAttributes, CVPixelBufferRef *pixelBufferOut) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif

#endif
