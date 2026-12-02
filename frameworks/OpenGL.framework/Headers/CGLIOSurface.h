/*
 * CGLIOSurface.h: use an IOSurface as the image of an OpenGL texture.
 * Mac OS X 10.6 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * CGL and IOSurface documentation.
 */
#ifndef _CGLIOSURFACE_H
#define _CGLIOSURFACE_H

#include <AvailabilityMacros.h>
#include <OpenGL/CGLTypes.h>
#include <OpenGL/gl.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#include <IOSurface/IOSurfaceAPI.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Use the plane PLANE of IOSURFACE as the image of the texture TARGET of CTX, with the given size, format and type. */
extern CGLError CGLTexImageIOSurface2D(CGLContextObj ctx, GLenum target, GLenum internal_format, GLsizei width, GLsizei height, GLenum format, GLenum type, IOSurfaceRef ioSurface, GLuint plane) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
