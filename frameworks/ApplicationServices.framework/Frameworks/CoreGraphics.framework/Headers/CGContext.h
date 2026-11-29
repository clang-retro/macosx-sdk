/*
 * CGContext.h: the drawing destinations of Quartz 2D.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGCONTEXT_H_
#define CGCONTEXT_H_

#include <CoreGraphics/CGAffineTransform.h>
#include <CoreGraphics/CGColorSpace.h>
#include <CoreGraphics/CGImage.h>

CG_EXTERN_C_BEGIN

typedef struct CGContext *CGContextRef;

/* How images are scaled when they are drawn. */
enum CGInterpolationQuality {
	kCGInterpolationDefault,
	kCGInterpolationNone,
	kCGInterpolationLow,
	kCGInterpolationHigh
};
typedef enum CGInterpolationQuality CGInterpolationQuality;

/* How a drawing is combined with what is under it. 10.4 has the modes
 * up to kCGBlendModeLuminosity; the Porter-Duff modes came with 10.5. */
enum CGBlendMode {
	kCGBlendModeNormal,
	kCGBlendModeMultiply,
	kCGBlendModeScreen,
	kCGBlendModeOverlay,
	kCGBlendModeDarken,
	kCGBlendModeLighten,
	kCGBlendModeColorDodge,
	kCGBlendModeColorBurn,
	kCGBlendModeSoftLight,
	kCGBlendModeHardLight,
	kCGBlendModeDifference,
	kCGBlendModeExclusion,
	kCGBlendModeHue,
	kCGBlendModeSaturation,
	kCGBlendModeColor,
	kCGBlendModeLuminosity
#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
	,
	kCGBlendModeClear,
	kCGBlendModeCopy,
	kCGBlendModeSourceIn,
	kCGBlendModeSourceOut,
	kCGBlendModeSourceAtop,
	kCGBlendModeDestinationOver,
	kCGBlendModeDestinationIn,
	kCGBlendModeDestinationOut,
	kCGBlendModeDestinationAtop,
	kCGBlendModeXOR,
	kCGBlendModePlusDarker,
	kCGBlendModePlusLighter
#endif
};
typedef enum CGBlendMode CGBlendMode;

CG_EXTERN void CGContextSaveGState(CGContextRef c);
CG_EXTERN void CGContextRestoreGState(CGContextRef c);
CG_EXTERN void CGContextScaleCTM(CGContextRef c, float sx, float sy);
CG_EXTERN void CGContextTranslateCTM(CGContextRef c, float tx, float ty);
CG_EXTERN void CGContextRotateCTM(CGContextRef c, float angle);
CG_EXTERN void CGContextConcatCTM(CGContextRef c, CGAffineTransform transform);
CG_EXTERN CGAffineTransform CGContextGetCTM(CGContextRef c);
CG_EXTERN void CGContextSetLineWidth(CGContextRef c, float width);
CG_EXTERN void CGContextSetAlpha(CGContextRef c, float alpha);
CG_EXTERN void CGContextSetInterpolationQuality(CGContextRef c, CGInterpolationQuality quality);
CG_EXTERN CGInterpolationQuality CGContextGetInterpolationQuality(CGContextRef c);
CG_EXTERN void CGContextSetBlendMode(CGContextRef c, CGBlendMode mode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGContextSetShouldAntialias(CGContextRef c, bool shouldAntialias);
CG_EXTERN void CGContextBeginPath(CGContextRef c);
CG_EXTERN void CGContextMoveToPoint(CGContextRef c, float x, float y);
CG_EXTERN void CGContextAddLineToPoint(CGContextRef c, float x, float y);
CG_EXTERN void CGContextAddRect(CGContextRef c, CGRect rect);
CG_EXTERN void CGContextClosePath(CGContextRef c);
CG_EXTERN void CGContextFillPath(CGContextRef c);
CG_EXTERN void CGContextStrokePath(CGContextRef c);
CG_EXTERN void CGContextFillRect(CGContextRef c, CGRect rect);
CG_EXTERN void CGContextStrokeRect(CGContextRef c, CGRect rect);
CG_EXTERN void CGContextClearRect(CGContextRef c, CGRect rect);
CG_EXTERN void CGContextClip(CGContextRef c);
CG_EXTERN void CGContextClipToRect(CGContextRef c, CGRect rect);
CG_EXTERN CGRect CGContextGetClipBoundingBox(CGContextRef c);
CG_EXTERN void CGContextSetGrayFillColor(CGContextRef c, float gray, float alpha);
CG_EXTERN void CGContextSetGrayStrokeColor(CGContextRef c, float gray, float alpha);
CG_EXTERN void CGContextSetRGBFillColor(CGContextRef c, float red, float green, float blue, float alpha);
CG_EXTERN void CGContextSetRGBStrokeColor(CGContextRef c, float red, float green, float blue, float alpha);
CG_EXTERN void CGContextDrawImage(CGContextRef c, CGRect rect, CGImageRef image);
CG_EXTERN void CGContextFlush(CGContextRef c);
CG_EXTERN void CGContextSynchronize(CGContextRef c);
CG_EXTERN CGContextRef CGContextRetain(CGContextRef c);
CG_EXTERN void CGContextRelease(CGContextRef c);

CG_EXTERN_C_END

#endif
