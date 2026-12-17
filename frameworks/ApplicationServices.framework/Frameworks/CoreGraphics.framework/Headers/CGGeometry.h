/*
 * CGGeometry.h: points, sizes and rectangles of Quartz 2D.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGGEOMETRY_H_
#define CGGEOMETRY_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

/* A point. */
struct CGPoint {
	float x;
	float y;
};
typedef struct CGPoint CGPoint;

/* A width and a height. */
struct CGSize {
	float width;
	float height;
};
typedef struct CGSize CGSize;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
/* A two-dimensional vector (10.9). Only the sysroots with CGFloat have
 * it. */
struct CGVector {
	CGFloat dx;
	CGFloat dy;
};
typedef struct CGVector CGVector;
#endif

/* A rectangle: its origin and its size. */
struct CGRect {
	CGPoint origin;
	CGSize size;
};
typedef struct CGRect CGRect;

/* The edges of a rectangle, for CGRectDivide. */
typedef enum CGRectEdge {
	CGRectMinXEdge,
	CGRectMinYEdge,
	CGRectMaxXEdge,
	CGRectMaxYEdge
} CGRectEdge;

CG_EXTERN const CGPoint CGPointZero;
CG_EXTERN const CGSize CGSizeZero;
CG_EXTERN const CGRect CGRectZero;
CG_EXTERN const CGRect CGRectNull;
CG_EXTERN const CGRect CGRectInfinite AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Return the point at X and Y. */
CG_INLINE CGPoint CGPointMake(float x, float y)
{
	CGPoint p;
	p.x = x;
	p.y = y;
	return p;
}

/* Return the size of WIDTH and HEIGHT. */
CG_INLINE CGSize CGSizeMake(float width, float height)
{
	CGSize s;
	s.width = width;
	s.height = height;
	return s;
}

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
/* Return the vector of DX and DY. */
CG_INLINE CGVector CGVectorMake(CGFloat dx, CGFloat dy)
{
	CGVector v;
	v.dx = dx;
	v.dy = dy;
	return v;
}
#endif

/* Return the rectangle at X and Y of WIDTH and HEIGHT. */
CG_INLINE CGRect CGRectMake(float x, float y, float width, float height)
{
	CGRect r;
	r.origin.x = x;
	r.origin.y = y;
	r.size.width = width;
	r.size.height = height;
	return r;
}

CG_EXTERN float CGRectGetMinX(CGRect rect);
CG_EXTERN float CGRectGetMidX(CGRect rect);
CG_EXTERN float CGRectGetMaxX(CGRect rect);
CG_EXTERN float CGRectGetMinY(CGRect rect);
CG_EXTERN float CGRectGetMidY(CGRect rect);
CG_EXTERN float CGRectGetMaxY(CGRect rect);
CG_EXTERN float CGRectGetWidth(CGRect rect);
CG_EXTERN float CGRectGetHeight(CGRect rect);
CG_EXTERN bool CGPointEqualToPoint(CGPoint point1, CGPoint point2);
CG_EXTERN bool CGSizeEqualToSize(CGSize size1, CGSize size2);
CG_EXTERN bool CGRectEqualToRect(CGRect rect1, CGRect rect2);
CG_EXTERN CGRect CGRectStandardize(CGRect rect);
CG_EXTERN bool CGRectIsEmpty(CGRect rect);
CG_EXTERN bool CGRectIsNull(CGRect rect);
CG_EXTERN bool CGRectIsInfinite(CGRect rect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGRect CGRectInset(CGRect rect, float dx, float dy);
CG_EXTERN CGRect CGRectIntegral(CGRect rect);
CG_EXTERN CGRect CGRectUnion(CGRect r1, CGRect r2);
CG_EXTERN CGRect CGRectIntersection(CGRect r1, CGRect r2);
CG_EXTERN CGRect CGRectOffset(CGRect rect, float dx, float dy);
CG_EXTERN void CGRectDivide(CGRect rect, CGRect *slice, CGRect *remainder, float amount, CGRectEdge edge);
CG_EXTERN bool CGRectContainsPoint(CGRect rect, CGPoint point);
CG_EXTERN bool CGRectContainsRect(CGRect rect1, CGRect rect2);
CG_EXTERN bool CGRectIntersectsRect(CGRect rect1, CGRect rect2);

/* The dictionary forms of the geometry types (10.5 and later). */
CG_EXTERN CFDictionaryRef CGPointCreateDictionaryRepresentation(CGPoint point) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGPointMakeWithDictionaryRepresentation(CFDictionaryRef dict, CGPoint *point) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFDictionaryRef CGSizeCreateDictionaryRepresentation(CGSize size) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGSizeMakeWithDictionaryRepresentation(CFDictionaryRef dict, CGSize *size) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFDictionaryRef CGRectCreateDictionaryRepresentation(CGRect rect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGRectMakeWithDictionaryRepresentation(CFDictionaryRef dict, CGRect *rect) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN_C_END

#endif
