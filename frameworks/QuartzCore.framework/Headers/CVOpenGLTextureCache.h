/*
 * CVOpenGLTextureCache.h: caches of OpenGL textures.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVOPENGLTEXTURECACHE_H__
#define __COREVIDEO_CVOPENGLTEXTURECACHE_H__

#include <QuartzCore/CVOpenGLTexture.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A cache of OpenGL textures for one OpenGL context. */
typedef struct __CVOpenGLTextureCache *CVOpenGLTextureCacheRef;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The attribute of a cache that selects how it samples the chroma of
   YCbCr images, and its values (Mac OS X 10.5 and later). */
CV_EXPORT const CFStringRef kCVOpenGLTextureCacheChromaSamplingModeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CV_EXPORT const CFStringRef kCVOpenGLTextureCacheChromaSamplingModeAutomatic AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CV_EXPORT const CFStringRef kCVOpenGLTextureCacheChromaSamplingModeHighestQuality AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CV_EXPORT const CFStringRef kCVOpenGLTextureCacheChromaSamplingModeBestPerformance AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Return the type of the texture caches. */
CV_EXPORT CFTypeID CVOpenGLTextureCacheGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Add a reference to a texture cache. */
CV_EXPORT CVOpenGLTextureCacheRef CVOpenGLTextureCacheRetain(CVOpenGLTextureCacheRef textureCache) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove a reference from a texture cache. */
CV_EXPORT void CVOpenGLTextureCacheRelease(CVOpenGLTextureCacheRef textureCache) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a texture cache for an OpenGL context. */
CV_EXPORT CVReturn CVOpenGLTextureCacheCreate(CFAllocatorRef allocator, CFDictionaryRef cacheAttributes,
    CGLContextObj cglContext, CGLPixelFormatObj cglPixelFormat, CFDictionaryRef textureAttributes,
    CVOpenGLTextureCacheRef *cacheOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a texture from an image buffer. */
CV_EXPORT CVReturn CVOpenGLTextureCacheCreateTextureFromImage(CFAllocatorRef allocator,
    CVOpenGLTextureCacheRef textureCache, CVImageBufferRef sourceImage, CFDictionaryRef attributes,
    CVOpenGLTextureRef *textureOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Release the textures of a cache that no program uses. */
CV_EXPORT void CVOpenGLTextureCacheFlush(CVOpenGLTextureCacheRef textureCache, CVOptionFlags options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
