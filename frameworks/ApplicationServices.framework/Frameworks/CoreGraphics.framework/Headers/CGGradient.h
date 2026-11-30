/*
 * CGGradient.h: the color gradients of Quartz 2D (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGGRADIENT_H_
#define CGGRADIENT_H_

#include <CoreGraphics/CGBase.h>

typedef struct CGGradient *CGGradientRef;

#include <CoreGraphics/CGColor.h>
#include <CoreGraphics/CGColorSpace.h>

CG_EXTERN_C_BEGIN

/* How the gradient fills the area before its start and after its end. */
enum {
	kCGGradientDrawsBeforeStartLocation = (1 << 0),
	kCGGradientDrawsAfterEndLocation = (1 << 1)
};
typedef uint32_t CGGradientDrawingOptions;

CG_EXTERN CFTypeID CGGradientGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGGradientRef CGGradientCreateWithColorComponents(CGColorSpaceRef space, const CGFloat components[], const CGFloat locations[], size_t count) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGGradientRef CGGradientCreateWithColors(CGColorSpaceRef space, CFArrayRef colors, const CGFloat locations[]) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGGradientRef CGGradientRetain(CGGradientRef gradient) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CGGradientRelease(CGGradientRef gradient) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN_C_END

#endif
