/*
 * CGLayer.h: layers: offscreen drawings that a context can draw again (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGLAYER_H_
#define CGLAYER_H_

#include <CoreGraphics/CGContext.h>

CG_EXTERN_C_BEGIN

typedef struct CGLayer *CGLayerRef;

CG_EXTERN CGLayerRef CGLayerCreateWithContext(CGContextRef context, CGSize size, CFDictionaryRef auxiliaryInfo) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGLayerRef CGLayerRetain(CGLayerRef layer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGLayerRelease(CGLayerRef layer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGSize CGLayerGetSize(CGLayerRef layer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGContextRef CGLayerGetContext(CGLayerRef layer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGContextDrawLayerInRect(CGContextRef context, CGRect rect, CGLayerRef layer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGContextDrawLayerAtPoint(CGContextRef context, CGPoint point, CGLayerRef layer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFTypeID CGLayerGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN_C_END

#endif
