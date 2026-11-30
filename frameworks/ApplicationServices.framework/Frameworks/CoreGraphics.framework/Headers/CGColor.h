/*
 * CGColor.h: colors with a color space and components (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGCOLOR_H_
#define CGCOLOR_H_

#include <CoreGraphics/CGBase.h>

/* CGPattern.h includes CGContext.h, which uses CGColorRef. */
typedef struct CGColor *CGColorRef;

#include <CoreGraphics/CGColorSpace.h>
#include <CoreGraphics/CGPattern.h>

CG_EXTERN_C_BEGIN


CG_EXTERN CGColorRef CGColorCreate(CGColorSpaceRef colorspace, const float components[]) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN CGColorRef CGColorCreateWithPattern(CGColorSpaceRef colorspace, CGPatternRef pattern, const float components[]) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN CGColorRef CGColorCreateCopy(CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGColorRef CGColorCreateCopyWithAlpha(CGColorRef color, float alpha) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGColorRef CGColorRetain(CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN void CGColorRelease(CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN bool CGColorEqualToColor(CGColorRef color1, CGColorRef color2) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN size_t CGColorGetNumberOfComponents(CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN const float *CGColorGetComponents(CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN float CGColorGetAlpha(CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGColorSpaceRef CGColorGetColorSpace(CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN CGPatternRef CGColorGetPattern(CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN CFTypeID CGColorGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The colors in the generic color spaces. */
CG_EXTERN CGColorRef CGColorCreateGenericGray(CGFloat gray, CGFloat alpha) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGColorRef CGColorCreateGenericRGB(CGFloat red, CGFloat green, CGFloat blue, CGFloat alpha) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGColorRef CGColorCreateGenericCMYK(CGFloat cyan, CGFloat magenta, CGFloat yellow, CGFloat black, CGFloat alpha) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The names of the constant colors (10.5 and later). */
CG_EXTERN const CFStringRef kCGColorWhite AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGColorBlack AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGColorClear AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGColorRef CGColorGetConstantColor(CFStringRef colorName) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN_C_END

#endif
