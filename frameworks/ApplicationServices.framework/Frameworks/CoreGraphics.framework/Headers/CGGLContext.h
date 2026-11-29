/*
 * CGGLContext.h: contexts that draw with an OpenGL context (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGGLCONTEXT_H_
#define CGGLCONTEXT_H_

#include <CoreGraphics/CGContext.h>

CG_EXTERN_C_BEGIN

CG_EXTERN CGContextRef CGGLContextCreate(void *glContext, CGSize size, CGColorSpaceRef colorspace) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN void CGGLContextUpdateViewportSize(CGContextRef c, CGSize size) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
