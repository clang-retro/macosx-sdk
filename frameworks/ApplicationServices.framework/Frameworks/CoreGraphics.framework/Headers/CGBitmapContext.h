/*
 * CGBitmapContext.h: contexts that draw into memory.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGBITMAPCONTEXT_H_
#define CGBITMAPCONTEXT_H_

#include <CoreGraphics/CGContext.h>

CG_EXTERN_C_BEGIN

CG_EXTERN CGContextRef CGBitmapContextCreate(void *data, size_t width, size_t height, size_t bitsPerComponent, size_t bytesPerRow, CGColorSpaceRef colorspace, CGBitmapInfo bitmapInfo);
CG_EXTERN void *CGBitmapContextGetData(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN size_t CGBitmapContextGetWidth(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN size_t CGBitmapContextGetHeight(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN size_t CGBitmapContextGetBitsPerComponent(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN size_t CGBitmapContextGetBitsPerPixel(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN size_t CGBitmapContextGetBytesPerRow(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGColorSpaceRef CGBitmapContextGetColorSpace(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGImageAlphaInfo CGBitmapContextGetAlphaInfo(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGBitmapInfo CGBitmapContextGetBitmapInfo(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageRef CGBitmapContextCreateImage(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The function that releases the data of a bitmap context. */
typedef void (*CGBitmapContextReleaseDataCallback)(void *releaseInfo, void *data);

/* Make a bitmap context as CGBitmapContextCreate does. When the context is released, it calls RELEASECALLBACK with RELEASEINFO and DATA. */
CG_EXTERN CGContextRef CGBitmapContextCreateWithData(void *data, size_t width, size_t height, size_t bitsPerComponent, size_t bytesPerRow, CGColorSpaceRef space, CGBitmapInfo bitmapInfo, CGBitmapContextReleaseDataCallback releaseCallback, void *releaseInfo) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
