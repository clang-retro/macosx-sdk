/*
 * CGColorSpace.h: color spaces of Quartz 2D.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGCOLORSPACE_H_
#define CGCOLORSPACE_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

typedef struct CGColorSpace *CGColorSpaceRef;

/* How a color that the destination cannot show is changed. */
enum CGColorRenderingIntent {
	kCGRenderingIntentDefault,
	kCGRenderingIntentAbsoluteColorimetric,
	kCGRenderingIntentRelativeColorimetric,
	kCGRenderingIntentPerceptual,
	kCGRenderingIntentSaturation
};
typedef enum CGColorRenderingIntent CGColorRenderingIntent;

CG_EXTERN CGColorSpaceRef CGColorSpaceCreateDeviceGray(void);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateDeviceRGB(void);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateDeviceCMYK(void);
CG_EXTERN CGColorSpaceRef CGColorSpaceRetain(CGColorSpaceRef cs);
CG_EXTERN void CGColorSpaceRelease(CGColorSpaceRef cs);
CG_EXTERN size_t CGColorSpaceGetNumberOfComponents(CGColorSpaceRef cs);

CG_EXTERN_C_END

#endif
