/*
 * OpenGL.h: the functions of CGL, the OpenGL interface of the Core
 * OpenGL layer: pixel formats, renderers, contexts and pixel buffers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * CGL documentation.
 *
 * On Mac OS X 10.0 to 10.5 for 32-bit processors, the counts and the
 * values of CGL are long.
 */
#ifndef _OPENGL_H
#define _OPENGL_H

#include <AvailabilityMacros.h>
#include <OpenGL/CGLCurrent.h>
#include <OpenGL/CGLTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

extern CGLError CGLChoosePixelFormat(const CGLPixelFormatAttribute *attribs, CGLPixelFormatObj *pix, long *npix);
extern CGLError CGLDestroyPixelFormat(CGLPixelFormatObj pix);
extern CGLError CGLDescribePixelFormat(CGLPixelFormatObj pix, long pix_num, CGLPixelFormatAttribute attrib,
				       long *value);

extern CGLError CGLQueryRendererInfo(unsigned long display_mask, CGLRendererInfoObj *rend, long *nrend);
extern CGLError CGLDestroyRendererInfo(CGLRendererInfoObj rend);
extern CGLError CGLDescribeRenderer(CGLRendererInfoObj rend, long rend_num, CGLRendererProperty prop, long *value);

extern CGLError CGLCreateContext(CGLPixelFormatObj pix, CGLContextObj share, CGLContextObj *ctx);
extern CGLError CGLDestroyContext(CGLContextObj ctx);
extern CGLError CGLCopyContext(CGLContextObj src, CGLContextObj dst, unsigned long mask);

extern CGLError CGLCreatePBuffer(long width, long height, unsigned long target, unsigned long internalFormat,
				 long max_level, CGLPBufferObj *pbuffer) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CGLError CGLDestroyPBuffer(CGLPBufferObj pbuffer) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CGLError CGLDescribePBuffer(CGLPBufferObj obj, long *width, long *height, unsigned long *target,
				   unsigned long *internalFormat, long *mipmap) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CGLError CGLTexImagePBuffer(CGLContextObj ctx, CGLPBufferObj pbuffer,
				   unsigned long source) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CGLError CGLSetOffScreen(CGLContextObj ctx, long width, long height, long rowbytes, void *baseaddr);
extern CGLError CGLGetOffScreen(CGLContextObj ctx, long *width, long *height, long *rowbytes, void **baseaddr);
extern CGLError CGLSetFullScreen(CGLContextObj ctx);
extern CGLError CGLSetPBuffer(CGLContextObj ctx, CGLPBufferObj pbuffer, unsigned long face, long level,
			      long screen) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CGLError CGLGetPBuffer(CGLContextObj ctx, CGLPBufferObj *pbuffer, unsigned long *face, long *level,
			      long *screen) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CGLError CGLClearDrawable(CGLContextObj ctx);
extern CGLError CGLFlushDrawable(CGLContextObj ctx);

extern CGLError CGLEnable(CGLContextObj ctx, CGLContextEnable pname);
extern CGLError CGLDisable(CGLContextObj ctx, CGLContextEnable pname);
extern CGLError CGLIsEnabled(CGLContextObj ctx, CGLContextEnable pname, long *enable);
extern CGLError CGLSetParameter(CGLContextObj ctx, CGLContextParameter pname, const long *params);
extern CGLError CGLGetParameter(CGLContextObj ctx, CGLContextParameter pname, long *params);
extern CGLError CGLSetVirtualScreen(CGLContextObj ctx, long screen);
extern CGLError CGLGetVirtualScreen(CGLContextObj ctx, long *screen);

extern CGLError CGLSetOption(CGLGlobalOption pname, long param);
extern CGLError CGLGetOption(CGLGlobalOption pname, long *param);
extern CGLError CGLLockContext(CGLContextObj ctx) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CGLError CGLUnlockContext(CGLContextObj ctx) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void CGLGetVersion(long *majorvers, long *minorvers);
extern const char *CGLErrorString(CGLError error);

#ifdef __cplusplus
}
#endif

#endif
