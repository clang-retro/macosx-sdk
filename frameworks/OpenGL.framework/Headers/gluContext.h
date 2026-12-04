/*
 * gluContext.h: GLU functions that use a given CGL context.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the GLU 1.3 specification and the published OpenGL
 * framework documentation.
 *
 * Each function is the GLU function of the same name without "CTX". The
 * first parameter is the CGL context that the function uses, in place of
 * the current context.
 */
#ifndef _GLUCONTEXT_H
#define _GLUCONTEXT_H

#include <OpenGL/glu.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Makes the mipmaps of a 1D texture in context CTX (refer to gluBuild1DMipmaps). */
extern GLint gluBuild1DMipmapsCTX(struct _CGLContextObject *ctx, GLenum target, GLint internalFormat, GLsizei width, GLenum format, GLenum type, const void *data);

/* Makes the mipmaps of a 2D texture in context CTX (refer to gluBuild2DMipmaps). */
extern GLint gluBuild2DMipmapsCTX(struct _CGLContextObject *ctx, GLenum target, GLint internalFormat, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *data);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010
/* Makes the mipmaps of a 3D texture in context CTX (refer to gluBuild3DMipmaps). */
extern GLint gluBuild3DMipmapsCTX(struct _CGLContextObject *ctx, GLenum target, GLint internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *data);

/* Makes the mipmap levels BASE to MAX of a 1D texture in context CTX. */
extern GLint gluBuild1DMipmapLevelsCTX(struct _CGLContextObject *ctx, GLenum target, GLint internalFormat, GLsizei width, GLenum format, GLenum type, GLint level, GLint base, GLint max, const void *data);

/* Makes the mipmap levels BASE to MAX of a 2D texture in context CTX. */
extern GLint gluBuild2DMipmapLevelsCTX(struct _CGLContextObject *ctx, GLenum target, GLint internalFormat, GLsizei width, GLsizei height, GLenum format, GLenum type, GLint level, GLint base, GLint max, const void *data);

/* Makes the mipmap levels BASE to MAX of a 3D texture in context CTX. */
extern GLint gluBuild3DMipmapLevelsCTX(struct _CGLContextObject *ctx, GLenum target, GLint internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, GLint level, GLint base, GLint max, const void *data);
#endif

/* Multiplies the matrix of context CTX by a viewing matrix (refer to gluLookAt). */
extern void gluLookAtCTX(struct _CGLContextObject *ctx, GLdouble eyeX, GLdouble eyeY, GLdouble eyeZ, GLdouble centerX, GLdouble centerY, GLdouble centerZ, GLdouble upX, GLdouble upY, GLdouble upZ);

/* Makes a NURBS object that draws in context CTX. */
extern GLUnurbs *gluNewNurbsRendererCTX(struct _CGLContextObject *ctx);

/* Makes a quadric object that draws in context CTX. */
extern GLUquadric *gluNewQuadricCTX(struct _CGLContextObject *ctx);

/* Makes a tessellation object that draws in context CTX. */
extern GLUtesselator *gluNewTessCTX(struct _CGLContextObject *ctx);

/* Multiplies the matrix of context CTX by a 2D orthographic matrix. */
extern void gluOrtho2DCTX(struct _CGLContextObject *ctx, GLdouble left, GLdouble right, GLdouble bottom, GLdouble top);

/* Multiplies the matrix of context CTX by a perspective matrix. */
extern void gluPerspectiveCTX(struct _CGLContextObject *ctx, GLdouble fovy, GLdouble aspect, GLdouble zNear, GLdouble zFar);

/* Multiplies the matrix of context CTX by a picking matrix. */
extern void gluPickMatrixCTX(struct _CGLContextObject *ctx, GLdouble x, GLdouble y, GLdouble delX, GLdouble delY, GLint *viewport);

/* Scales an image to a new size in context CTX (refer to gluScaleImage). */
extern GLint gluScaleImageCTX(struct _CGLContextObject *ctx, GLenum format, GLsizei wIn, GLsizei hIn, GLenum typeIn, const void *dataIn, GLsizei wOut, GLsizei hOut, GLenum typeOut, void *dataOut);

#ifdef __cplusplus
}
#endif

#endif /* _GLUCONTEXT_H */
