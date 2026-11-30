/*
 * CVOpenGLBuffer.h: OpenGL pixel buffers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVOPENGLBUFFER_H__
#define __COREVIDEO_CVOPENGLBUFFER_H__

#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <QuartzCore/CVImageBuffer.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The attributes of an OpenGL buffer. */
CV_EXPORT const CFStringRef kCVOpenGLBufferWidth AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVOpenGLBufferHeight AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVOpenGLBufferTarget AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVOpenGLBufferInternalFormat AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVOpenGLBufferMaximumMipmapLevel AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* An image buffer in an OpenGL pixel buffer (pbuffer). */
typedef CVImageBufferRef CVOpenGLBufferRef;

/* Return the type of the OpenGL buffers. */
CV_EXPORT CFTypeID CVOpenGLBufferGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Add a reference to an OpenGL buffer. */
CV_EXPORT CVOpenGLBufferRef CVOpenGLBufferRetain(CVOpenGLBufferRef buffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove a reference from an OpenGL buffer. */
CV_EXPORT void CVOpenGLBufferRelease(CVOpenGLBufferRef buffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make an OpenGL buffer. */
CV_EXPORT CVReturn CVOpenGLBufferCreate(CFAllocatorRef allocator, size_t width, size_t height,
    CFDictionaryRef attributes, CVOpenGLBufferRef *bufferOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the attributes of an OpenGL buffer. */
CV_EXPORT CFDictionaryRef CVOpenGLBufferGetAttributes(CVOpenGLBufferRef openGLBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Attach an OpenGL buffer to an OpenGL context. */
CV_EXPORT CVReturn CVOpenGLBufferAttach(CVOpenGLBufferRef openGLBuffer, CGLContextObj cglContext,
    GLenum face, GLint level, GLint screen) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
