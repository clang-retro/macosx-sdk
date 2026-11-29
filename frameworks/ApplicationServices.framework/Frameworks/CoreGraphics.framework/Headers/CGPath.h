/*
 * CGPath.h: paths that are not part of a context.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPATH_H_
#define CGPATH_H_

#include <CoreGraphics/CGAffineTransform.h>

CG_EXTERN_C_BEGIN

typedef struct CGPath *CGMutablePathRef;
typedef const struct CGPath *CGPathRef;

/* How the segments of a stroked path join. */
enum CGLineJoin {
	kCGLineJoinMiter,
	kCGLineJoinRound,
	kCGLineJoinBevel
};
typedef enum CGLineJoin CGLineJoin;

/* How the ends of a stroked path are drawn. */
enum CGLineCap {
	kCGLineCapButt,
	kCGLineCapRound,
	kCGLineCapSquare
};
typedef enum CGLineCap CGLineCap;

CG_EXTERN CFTypeID CGPathGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGMutablePathRef CGPathCreateMutable(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGPathRef CGPathCreateCopy(CGPathRef path) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGMutablePathRef CGPathCreateMutableCopy(CGPathRef path) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGPathRef CGPathRetain(CGPathRef path) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathRelease(CGPathRef path) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN bool CGPathEqualToPath(CGPathRef path1, CGPathRef path2) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathMoveToPoint(CGMutablePathRef path, const CGAffineTransform *m, float x, float y) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathAddLineToPoint(CGMutablePathRef path, const CGAffineTransform *m, float x, float y) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathAddQuadCurveToPoint(CGMutablePathRef path, const CGAffineTransform *m, float cpx, float cpy, float x, float y) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathAddCurveToPoint(CGMutablePathRef path, const CGAffineTransform *m, float cp1x, float cp1y, float cp2x, float cp2y, float x, float y) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathCloseSubpath(CGMutablePathRef path) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathAddRect(CGMutablePathRef path, const CGAffineTransform *m, CGRect rect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathAddRects(CGMutablePathRef path, const CGAffineTransform *m, const CGRect rects[], size_t count) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathAddLines(CGMutablePathRef path, const CGAffineTransform *m, const CGPoint points[], size_t count) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathAddEllipseInRect(CGMutablePathRef path, const CGAffineTransform *m, CGRect rect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGPathAddArc(CGMutablePathRef path, const CGAffineTransform *m, float x, float y, float radius, float startAngle, float endAngle, bool clockwise) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathAddArcToPoint(CGMutablePathRef path, const CGAffineTransform *m, float x1, float y1, float x2, float y2, float radius) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGPathAddPath(CGMutablePathRef path1, const CGAffineTransform *m, CGPathRef path2) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN bool CGPathIsEmpty(CGPathRef path) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN bool CGPathIsRect(CGPathRef path, CGRect *rect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGPoint CGPathGetCurrentPoint(CGPathRef path) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGRect CGPathGetBoundingBox(CGPathRef path) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN bool CGPathContainsPoint(CGPathRef path, const CGAffineTransform *m, CGPoint point, bool eoFill) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The kinds of the elements of a path. */
enum CGPathElementType {
	kCGPathElementMoveToPoint,
	kCGPathElementAddLineToPoint,
	kCGPathElementAddQuadCurveToPoint,
	kCGPathElementAddCurveToPoint,
	kCGPathElementCloseSubpath
};
typedef enum CGPathElementType CGPathElementType;

/* One element of a path, for CGPathApply. */
struct CGPathElement {
	CGPathElementType type;
	CGPoint *points;
};
typedef struct CGPathElement CGPathElement;

typedef void (*CGPathApplierFunction)(void *info, const CGPathElement *element);

CG_EXTERN void CGPathApply(CGPathRef path, void *info, CGPathApplierFunction function) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

CG_EXTERN_C_END

#endif
