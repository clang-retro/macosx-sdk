/*
 * CGBitmapContext.h: drawing destinations in memory.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGBITMAPCONTEXT_H_
#define CGBITMAPCONTEXT_H_

#include <CoreGraphics/CGContext.h>

CG_EXTERN_C_BEGIN

CG_EXTERN CGContextRef CGBitmapContextCreate(void *data, size_t width, size_t height, size_t bitsPerComponent,
					     size_t bytesPerRow, CGColorSpaceRef colorspace, CGBitmapInfo bitmapInfo);
CG_EXTERN void *CGBitmapContextGetData(CGContextRef c);
CG_EXTERN size_t CGBitmapContextGetWidth(CGContextRef c);
CG_EXTERN size_t CGBitmapContextGetHeight(CGContextRef c);
CG_EXTERN size_t CGBitmapContextGetBytesPerRow(CGContextRef c);
CG_EXTERN CGImageRef CGBitmapContextCreateImage(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN_C_END

#endif
