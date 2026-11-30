/*
 * CVOpenGLTexture.h: OpenGL textures.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVOPENGLTEXTURE_H__
#define __COREVIDEO_CVOPENGLTEXTURE_H__

#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <QuartzCore/CVImageBuffer.h>

#ifdef __cplusplus
extern "C" {
#endif

/* An image buffer in an OpenGL texture. */
typedef CVImageBufferRef CVOpenGLTextureRef;

/* Return the type of the OpenGL textures. */
CV_EXPORT CFTypeID CVOpenGLTextureGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Add a reference to a texture. */
CV_EXPORT CVOpenGLTextureRef CVOpenGLTextureRetain(CVOpenGLTextureRef texture) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove a reference from a texture. */
CV_EXPORT void CVOpenGLTextureRelease(CVOpenGLTextureRef texture) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the target of a texture (GL_TEXTURE_2D or GL_TEXTURE_RECTANGLE_EXT). */
CV_EXPORT GLenum CVOpenGLTextureGetTarget(CVOpenGLTextureRef image) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the name of a texture. */
CV_EXPORT GLuint CVOpenGLTextureGetName(CVOpenGLTextureRef image) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Tell if the image of a texture is upside down. */
CV_EXPORT Boolean CVOpenGLTextureIsFlipped(CVOpenGLTextureRef image) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Get the texture coordinates of the clean aperture of a texture. */
CV_EXPORT void CVOpenGLTextureGetCleanTexCoords(CVOpenGLTextureRef image, GLfloat lowerLeft[2],
    GLfloat lowerRight[2], GLfloat upperRight[2], GLfloat upperLeft[2]) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
