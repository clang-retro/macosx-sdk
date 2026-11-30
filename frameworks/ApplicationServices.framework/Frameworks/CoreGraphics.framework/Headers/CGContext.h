/*
 * CGContext.h: the drawing destinations of Quartz 2D.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGCONTEXT_H_
#define CGCONTEXT_H_

#include <CoreGraphics/CGBase.h>

/* The other headers use CGContextRef, so it comes before them. */
typedef struct CGContext *CGContextRef;

#include <CoreGraphics/CGGeometry.h>
#include <CoreGraphics/CGAffineTransform.h>
#include <CoreGraphics/CGColor.h>
#include <CoreGraphics/CGColorSpace.h>
#include <CoreGraphics/CGFont.h>
#include <CoreGraphics/CGImage.h>
#include <CoreGraphics/CGPath.h>
#include <CoreGraphics/CGPattern.h>
#include <CoreGraphics/CGPDFDocument.h>
#include <CoreGraphics/CGShading.h>
#include <CoreGraphics/CGGradient.h>

CG_EXTERN_C_BEGIN

/* How a path is drawn. */
enum CGPathDrawingMode {
	kCGPathFill,
	kCGPathEOFill,
	kCGPathStroke,
	kCGPathFillStroke,
	kCGPathEOFillStroke
};
typedef enum CGPathDrawingMode CGPathDrawingMode;

/* How text is drawn. */
enum CGTextDrawingMode {
	kCGTextFill,
	kCGTextStroke,
	kCGTextFillStroke,
	kCGTextInvisible,
	kCGTextFillClip,
	kCGTextStrokeClip,
	kCGTextFillStrokeClip,
	kCGTextClip
};
typedef enum CGTextDrawingMode CGTextDrawingMode;

/* The encodings of the text of CGContextShowText. */
enum CGTextEncoding {
	kCGEncodingFontSpecific,
	kCGEncodingMacRoman
};
typedef enum CGTextEncoding CGTextEncoding;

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

CG_EXTERN CFTypeID CGContextGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGContextRef CGContextRetain(CGContextRef c);
CG_EXTERN void CGContextRelease(CGContextRef c);
CG_EXTERN void CGContextFlush(CGContextRef c);
CG_EXTERN void CGContextSynchronize(CGContextRef c);

/* The graphics state. */
CG_EXTERN void CGContextSaveGState(CGContextRef c);
CG_EXTERN void CGContextRestoreGState(CGContextRef c);

/* The current transformation matrix. */
CG_EXTERN void CGContextScaleCTM(CGContextRef c, float sx, float sy);
CG_EXTERN void CGContextTranslateCTM(CGContextRef c, float tx, float ty);
CG_EXTERN void CGContextRotateCTM(CGContextRef c, float angle);
CG_EXTERN void CGContextConcatCTM(CGContextRef c, CGAffineTransform transform);
CG_EXTERN CGAffineTransform CGContextGetCTM(CGContextRef c);

/* The drawing parameters. */
CG_EXTERN void CGContextSetLineWidth(CGContextRef c, float width);
CG_EXTERN void CGContextSetLineCap(CGContextRef c, CGLineCap cap);
CG_EXTERN void CGContextSetLineJoin(CGContextRef c, CGLineJoin join);
CG_EXTERN void CGContextSetMiterLimit(CGContextRef c, float limit);
CG_EXTERN void CGContextSetLineDash(CGContextRef c, float phase, const float lengths[], size_t count);
CG_EXTERN void CGContextSetFlatness(CGContextRef c, float flatness);
CG_EXTERN void CGContextSetAlpha(CGContextRef c, float alpha);
CG_EXTERN void CGContextSetBlendMode(CGContextRef c, CGBlendMode mode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Path construction. */
CG_EXTERN void CGContextBeginPath(CGContextRef c);
CG_EXTERN void CGContextMoveToPoint(CGContextRef c, float x, float y);
CG_EXTERN void CGContextAddLineToPoint(CGContextRef c, float x, float y);
CG_EXTERN void CGContextAddCurveToPoint(CGContextRef c, float cp1x, float cp1y, float cp2x, float cp2y, float x, float y);
CG_EXTERN void CGContextAddQuadCurveToPoint(CGContextRef c, float cpx, float cpy, float x, float y);
CG_EXTERN void CGContextClosePath(CGContextRef c);
CG_EXTERN void CGContextAddRect(CGContextRef c, CGRect rect);
CG_EXTERN void CGContextAddRects(CGContextRef c, const CGRect rects[], size_t count);
CG_EXTERN void CGContextAddLines(CGContextRef c, const CGPoint points[], size_t count);
CG_EXTERN void CGContextAddEllipseInRect(CGContextRef c, CGRect rect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGContextAddArc(CGContextRef c, float x, float y, float radius, float startAngle, float endAngle, int clockwise);
CG_EXTERN void CGContextAddArcToPoint(CGContextRef c, float x1, float y1, float x2, float y2, float radius);
CG_EXTERN void CGContextAddPath(CGContextRef c, CGPathRef path) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGContextReplacePathWithStrokedPath(CGContextRef c);

/* Path information. */
CG_EXTERN bool CGContextIsPathEmpty(CGContextRef c);
CG_EXTERN CGPoint CGContextGetPathCurrentPoint(CGContextRef c);
CG_EXTERN CGRect CGContextGetPathBoundingBox(CGContextRef c);
CG_EXTERN bool CGContextPathContainsPoint(CGContextRef c, CGPoint point, CGPathDrawingMode mode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGPathRef CGContextCopyPath(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Path drawing. */
CG_EXTERN void CGContextDrawPath(CGContextRef c, CGPathDrawingMode mode);
CG_EXTERN void CGContextFillPath(CGContextRef c);
CG_EXTERN void CGContextEOFillPath(CGContextRef c);
CG_EXTERN void CGContextStrokePath(CGContextRef c);
CG_EXTERN void CGContextFillRect(CGContextRef c, CGRect rect);
CG_EXTERN void CGContextFillRects(CGContextRef c, const CGRect rects[], size_t count);
CG_EXTERN void CGContextStrokeRect(CGContextRef c, CGRect rect);
CG_EXTERN void CGContextStrokeRectWithWidth(CGContextRef c, CGRect rect, float width);
CG_EXTERN void CGContextClearRect(CGContextRef c, CGRect rect);
CG_EXTERN void CGContextFillEllipseInRect(CGContextRef c, CGRect rect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGContextStrokeEllipseInRect(CGContextRef c, CGRect rect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGContextStrokeLineSegments(CGContextRef c, const CGPoint points[], size_t count) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Clipping. */
CG_EXTERN void CGContextClip(CGContextRef c);
CG_EXTERN void CGContextEOClip(CGContextRef c);
CG_EXTERN void CGContextClipToMask(CGContextRef c, CGRect rect, CGImageRef mask) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGRect CGContextGetClipBoundingBox(CGContextRef c);
CG_EXTERN void CGContextClipToRect(CGContextRef c, CGRect rect);
CG_EXTERN void CGContextClipToRects(CGContextRef c, const CGRect rects[], size_t count);

/* Colors, color spaces and patterns. */
CG_EXTERN void CGContextSetFillColorWithColor(CGContextRef c, CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN void CGContextSetStrokeColorWithColor(CGContextRef c, CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN void CGContextSetFillColorSpace(CGContextRef c, CGColorSpaceRef colorspace);
CG_EXTERN void CGContextSetStrokeColorSpace(CGContextRef c, CGColorSpaceRef colorspace);
CG_EXTERN void CGContextSetFillColor(CGContextRef c, const float components[]);
CG_EXTERN void CGContextSetStrokeColor(CGContextRef c, const float components[]);
CG_EXTERN void CGContextSetFillPattern(CGContextRef c, CGPatternRef pattern, const float components[]);
CG_EXTERN void CGContextSetStrokePattern(CGContextRef c, CGPatternRef pattern, const float components[]);
CG_EXTERN void CGContextSetPatternPhase(CGContextRef c, CGSize phase) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
CG_EXTERN void CGContextSetGrayFillColor(CGContextRef c, float gray, float alpha);
CG_EXTERN void CGContextSetGrayStrokeColor(CGContextRef c, float gray, float alpha);
CG_EXTERN void CGContextSetRGBFillColor(CGContextRef c, float red, float green, float blue, float alpha);
CG_EXTERN void CGContextSetRGBStrokeColor(CGContextRef c, float red, float green, float blue, float alpha);
CG_EXTERN void CGContextSetCMYKFillColor(CGContextRef c, float cyan, float magenta, float yellow, float black, float alpha);
CG_EXTERN void CGContextSetCMYKStrokeColor(CGContextRef c, float cyan, float magenta, float yellow, float black, float alpha);
CG_EXTERN void CGContextSetRenderingIntent(CGContextRef c, CGColorRenderingIntent intent);

/* Images. */
CG_EXTERN void CGContextDrawImage(CGContextRef c, CGRect rect, CGImageRef image);
CG_EXTERN void CGContextDrawTiledImage(CGContextRef c, CGRect rect, CGImageRef image) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGInterpolationQuality CGContextGetInterpolationQuality(CGContextRef c);
CG_EXTERN void CGContextSetInterpolationQuality(CGContextRef c, CGInterpolationQuality quality);

/* Shadows. */
CG_EXTERN void CGContextSetShadowWithColor(CGContextRef c, CGSize offset, float blur, CGColorRef color) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN void CGContextSetShadow(CGContextRef c, CGSize offset, float blur) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Shadings. */
CG_EXTERN void CGContextDrawShading(CGContextRef c, CGShadingRef shading) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Gradients. */
CG_EXTERN void CGContextDrawLinearGradient(CGContextRef c, CGGradientRef gradient, CGPoint startPoint, CGPoint endPoint, CGGradientDrawingOptions options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CGContextDrawRadialGradient(CGContextRef c, CGGradientRef gradient, CGPoint startCenter, CGFloat startRadius, CGPoint endCenter, CGFloat endRadius, CGGradientDrawingOptions options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Text. */
CG_EXTERN void CGContextSetCharacterSpacing(CGContextRef c, float spacing);
CG_EXTERN void CGContextSetTextPosition(CGContextRef c, float x, float y);
CG_EXTERN CGPoint CGContextGetTextPosition(CGContextRef c);
CG_EXTERN void CGContextSetTextMatrix(CGContextRef c, CGAffineTransform t);
CG_EXTERN CGAffineTransform CGContextGetTextMatrix(CGContextRef c);
CG_EXTERN void CGContextSetTextDrawingMode(CGContextRef c, CGTextDrawingMode mode);
CG_EXTERN void CGContextSetFont(CGContextRef c, CGFontRef font);
CG_EXTERN void CGContextSetFontSize(CGContextRef c, float size);
CG_EXTERN void CGContextSelectFont(CGContextRef c, const char *name, float size, CGTextEncoding textEncoding);
CG_EXTERN void CGContextShowText(CGContextRef c, const char *string, size_t length);
CG_EXTERN void CGContextShowTextAtPoint(CGContextRef c, float x, float y, const char *string, size_t length);
CG_EXTERN void CGContextShowGlyphs(CGContextRef c, const CGGlyph g[], size_t count);
CG_EXTERN void CGContextShowGlyphsAtPoint(CGContextRef c, float x, float y, const CGGlyph glyphs[], size_t count);
CG_EXTERN void CGContextShowGlyphsWithAdvances(CGContextRef c, const CGGlyph glyphs[], const CGSize advances[], size_t count) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGContextShowGlyphsAtPositions(CGContextRef c, const CGGlyph glyphs[], const CGPoint positions[], size_t count) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* PDF documents. */
CG_EXTERN void CGContextDrawPDFPage(CGContextRef c, CGPDFPageRef page) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGContextDrawPDFDocument(CGContextRef c, CGRect rect, CGPDFDocumentRef document, int page);

/* Pages. */
CG_EXTERN void CGContextBeginPage(CGContextRef c, const CGRect *mediaBox);
CG_EXTERN void CGContextEndPage(CGContextRef c);

/* Antialiasing and font smoothing. */
CG_EXTERN void CGContextSetShouldAntialias(CGContextRef c, bool shouldAntialias);
CG_EXTERN void CGContextSetAllowsAntialiasing(CGContextRef c, bool allowsAntialiasing);
CG_EXTERN void CGContextSetShouldSmoothFonts(CGContextRef c, bool shouldSmoothFonts) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGContextSetAllowsFontSmoothing(CGContextRef c, bool allowsFontSmoothing) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGContextSetShouldSubpixelPositionFonts(CGContextRef c, bool shouldSubpixelPositionFonts) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CGContextSetAllowsFontSubpixelPositioning(CGContextRef c, bool allowsFontSubpixelPositioning) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CGContextSetShouldSubpixelQuantizeFonts(CGContextRef c, bool shouldSubpixelQuantizeFonts) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CGContextSetAllowsFontSubpixelQuantization(CGContextRef c, bool allowsFontSubpixelQuantization) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Transparency layers. */
CG_EXTERN void CGContextBeginTransparencyLayer(CGContextRef c, CFDictionaryRef auxiliaryInfo) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN void CGContextBeginTransparencyLayerWithRect(CGContextRef c, CGRect rect, CFDictionaryRef auxiliaryInfo) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CGContextEndTransparencyLayer(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The conversions between user space and device space. */
CG_EXTERN CGAffineTransform CGContextGetUserSpaceToDeviceSpaceTransform(CGContextRef c) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGPoint CGContextConvertPointToDeviceSpace(CGContextRef c, CGPoint point) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGPoint CGContextConvertPointToUserSpace(CGContextRef c, CGPoint point) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGSize CGContextConvertSizeToDeviceSpace(CGContextRef c, CGSize size) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGSize CGContextConvertSizeToUserSpace(CGContextRef c, CGSize size) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGRect CGContextConvertRectToDeviceSpace(CGContextRef c, CGRect rect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGRect CGContextConvertRectToUserSpace(CGContextRef c, CGRect rect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN_C_END

#endif
