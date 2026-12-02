/*
 * NSGeometry.h: points, sizes and rectangles, and the functions that
 * make and test them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Foundation documentation.
 *
 * On Mac OS X 10.0 to 10.5 for 32-bit processors, the coordinates are
 * float values.
 */
#ifndef _FOUNDATION_NSGEOMETRY_H
#define _FOUNDATION_NSGEOMETRY_H

#import <Foundation/NSValue.h>

@class NSString;

/* A point in a two-dimensional coordinate system. */
typedef struct _NSPoint {
	float x;
	float y;
} NSPoint;

typedef NSPoint *NSPointPointer;
typedef NSPoint *NSPointArray;

/* A width and a height. */
typedef struct _NSSize {
	float width;
	float height;
} NSSize;

typedef NSSize *NSSizePointer;
typedef NSSize *NSSizeArray;

/* A rectangle: the point of its lowest coordinates, and its size. */
typedef struct _NSRect {
	NSPoint origin;
	NSSize size;
} NSRect;

typedef NSRect *NSRectPointer;
typedef NSRect *NSRectArray;

/* The edges of a rectangle, for NSDivideRect. On LP64 they are the
 * edges of CoreGraphics. */
#if __LP64__
#include <ApplicationServices/../Frameworks/CoreGraphics.framework/Headers/CGGeometry.h>
typedef NSUInteger NSRectEdge;
#define NSMinXEdge CGRectMinXEdge
#define NSMinYEdge CGRectMinYEdge
#define NSMaxXEdge CGRectMaxXEdge
#define NSMaxYEdge CGRectMaxYEdge
#else
typedef enum {
	NSMinXEdge = 0,
	NSMinYEdge = 1,
	NSMaxXEdge = 2,
	NSMaxYEdge = 3
} NSRectEdge;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Options for NSIntegralRectWithOptions: for each edge or dimension,
 * move it in, move it out, or move it to the nearest integral value.
 * Give one option for each axis, for example a minimum edge and the
 * width. NSAlignRectFlipped tells that the rectangle is in a flipped
 * coordinate system. */
enum {
	NSAlignMinXInward = 1ULL << 0,
	NSAlignMinYInward = 1ULL << 1,
	NSAlignMaxXInward = 1ULL << 2,
	NSAlignMaxYInward = 1ULL << 3,
	NSAlignWidthInward = 1ULL << 4,
	NSAlignHeightInward = 1ULL << 5,

	NSAlignMinXOutward = 1ULL << 8,
	NSAlignMinYOutward = 1ULL << 9,
	NSAlignMaxXOutward = 1ULL << 10,
	NSAlignMaxYOutward = 1ULL << 11,
	NSAlignWidthOutward = 1ULL << 12,
	NSAlignHeightOutward = 1ULL << 13,

	NSAlignMinXNearest = 1ULL << 16,
	NSAlignMinYNearest = 1ULL << 17,
	NSAlignMaxXNearest = 1ULL << 18,
	NSAlignMaxYNearest = 1ULL << 19,
	NSAlignWidthNearest = 1ULL << 20,
	NSAlignHeightNearest = 1ULL << 21,

	NSAlignRectFlipped = 1ULL << 63,

	NSAlignAllEdgesInward = NSAlignMinXInward | NSAlignMaxXInward | NSAlignMinYInward | NSAlignMaxYInward,
	NSAlignAllEdgesOutward = NSAlignMinXOutward | NSAlignMaxXOutward | NSAlignMinYOutward | NSAlignMaxYOutward,
	NSAlignAllEdgesNearest = NSAlignMinXNearest | NSAlignMaxXNearest | NSAlignMinYNearest | NSAlignMaxYNearest
};
typedef unsigned long long NSAlignmentOptions;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The distances of the edges of a rectangle from the edges of an
 * outer rectangle (10.7). */
typedef struct {
	float top;
	float left;
	float bottom;
	float right;
} NSEdgeInsets;
#endif

FOUNDATION_EXPORT const NSPoint NSZeroPoint;
FOUNDATION_EXPORT const NSSize NSZeroSize;
FOUNDATION_EXPORT const NSRect NSZeroRect;

/* Return the point with the coordinates X and Y. */
FOUNDATION_STATIC_INLINE NSPoint NSMakePoint(float x, float y)
{
	NSPoint p;
	p.x = x;
	p.y = y;
	return p;
}

/* Return the size with the width W and the height H. */
FOUNDATION_STATIC_INLINE NSSize NSMakeSize(float w, float h)
{
	NSSize s;
	s.width = w;
	s.height = h;
	return s;
}

/* Return the rectangle at X, Y with the width W and the height H. */
FOUNDATION_STATIC_INLINE NSRect NSMakeRect(float x, float y, float w, float h)
{
	NSRect r;
	r.origin.x = x;
	r.origin.y = y;
	r.size.width = w;
	r.size.height = h;
	return r;
}

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Return the edge insets with TOP, LEFT, BOTTOM and RIGHT (10.7). */
FOUNDATION_STATIC_INLINE NSEdgeInsets NSEdgeInsetsMake(float top, float left, float bottom, float right)
{
	NSEdgeInsets e;
	e.top = top;
	e.left = left;
	e.bottom = bottom;
	e.right = right;
	return e;
}
#endif

/* Return the largest x coordinate of ARECT. */
FOUNDATION_STATIC_INLINE float NSMaxX(NSRect aRect)
{
	return aRect.origin.x + aRect.size.width;
}

/* Return the largest y coordinate of ARECT. */
FOUNDATION_STATIC_INLINE float NSMaxY(NSRect aRect)
{
	return aRect.origin.y + aRect.size.height;
}

/* Return the x coordinate of the center of ARECT. */
FOUNDATION_STATIC_INLINE float NSMidX(NSRect aRect)
{
	return aRect.origin.x + aRect.size.width * 0.5f;
}

/* Return the y coordinate of the center of ARECT. */
FOUNDATION_STATIC_INLINE float NSMidY(NSRect aRect)
{
	return aRect.origin.y + aRect.size.height * 0.5f;
}

/* Return the smallest x coordinate of ARECT. */
FOUNDATION_STATIC_INLINE float NSMinX(NSRect aRect)
{
	return aRect.origin.x;
}

/* Return the smallest y coordinate of ARECT. */
FOUNDATION_STATIC_INLINE float NSMinY(NSRect aRect)
{
	return aRect.origin.y;
}

/* Return the width of ARECT. */
FOUNDATION_STATIC_INLINE float NSWidth(NSRect aRect)
{
	return aRect.size.width;
}

/* Return the height of ARECT. */
FOUNDATION_STATIC_INLINE float NSHeight(NSRect aRect)
{
	return aRect.size.height;
}

FOUNDATION_EXPORT BOOL NSEqualPoints(NSPoint aPoint, NSPoint bPoint);
FOUNDATION_EXPORT BOOL NSEqualSizes(NSSize aSize, NSSize bSize);
FOUNDATION_EXPORT BOOL NSEqualRects(NSRect aRect, NSRect bRect);
FOUNDATION_EXPORT BOOL NSIsEmptyRect(NSRect aRect);
FOUNDATION_EXPORT NSRect NSInsetRect(NSRect aRect, float dX, float dY);
FOUNDATION_EXPORT NSRect NSIntegralRect(NSRect aRect);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
FOUNDATION_EXPORT NSRect NSIntegralRectWithOptions(NSRect aRect, NSAlignmentOptions opts);
#endif
FOUNDATION_EXPORT NSRect NSUnionRect(NSRect aRect, NSRect bRect);
FOUNDATION_EXPORT NSRect NSIntersectionRect(NSRect aRect, NSRect bRect);
FOUNDATION_EXPORT NSRect NSOffsetRect(NSRect aRect, float dX, float dY);
FOUNDATION_EXPORT void NSDivideRect(NSRect inRect, NSRect *slice, NSRect *rem, float amount, NSRectEdge edge);
FOUNDATION_EXPORT BOOL NSPointInRect(NSPoint aPoint, NSRect aRect);
FOUNDATION_EXPORT BOOL NSMouseInRect(NSPoint aPoint, NSRect aRect, BOOL flipped);
FOUNDATION_EXPORT BOOL NSContainsRect(NSRect aRect, NSRect bRect);
FOUNDATION_EXPORT BOOL NSIntersectsRect(NSRect aRect, NSRect bRect);

FOUNDATION_EXPORT NSString *NSStringFromPoint(NSPoint aPoint);
FOUNDATION_EXPORT NSString *NSStringFromSize(NSSize aSize);
FOUNDATION_EXPORT NSString *NSStringFromRect(NSRect aRect);
FOUNDATION_EXPORT NSPoint NSPointFromString(NSString *aString);
FOUNDATION_EXPORT NSSize NSSizeFromString(NSString *aString);
FOUNDATION_EXPORT NSRect NSRectFromString(NSString *aString);

/* NSValue objects that hold a point, a size, a rectangle or a range. */
@interface NSValue (NSValueGeometryExtensions)
+ (NSValue *)valueWithPoint:(NSPoint)point;
+ (NSValue *)valueWithSize:(NSSize)size;
+ (NSValue *)valueWithRect:(NSRect)rect;
- (NSPoint)pointValue;
- (NSSize)sizeValue;
- (NSRect)rectValue;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#include <ApplicationServices/../Frameworks/CoreGraphics.framework/Headers/CGGeometry.h>

/* NSRect and CGRect (and the point and size types) have the same memory
 * layout. These functions change one type into the other. */

/* Return the NSRect that has the same value as CGRECT. */
FOUNDATION_STATIC_INLINE NSRect NSRectFromCGRect(CGRect cgrect)
{
	union { NSRect ns; CGRect cg; } u;
	u.cg = cgrect;
	return u.ns;
}

/* Return the CGRect that has the same value as NSRECT. */
FOUNDATION_STATIC_INLINE CGRect NSRectToCGRect(NSRect nsrect)
{
	union { NSRect ns; CGRect cg; } u;
	u.ns = nsrect;
	return u.cg;
}

/* Return the NSPoint that has the same value as CGPOINT. */
FOUNDATION_STATIC_INLINE NSPoint NSPointFromCGPoint(CGPoint cgpoint)
{
	union { NSPoint ns; CGPoint cg; } u;
	u.cg = cgpoint;
	return u.ns;
}

/* Return the CGPoint that has the same value as NSPOINT. */
FOUNDATION_STATIC_INLINE CGPoint NSPointToCGPoint(NSPoint nspoint)
{
	union { NSPoint ns; CGPoint cg; } u;
	u.ns = nspoint;
	return u.cg;
}

/* Return the NSSize that has the same value as CGSIZE. */
FOUNDATION_STATIC_INLINE NSSize NSSizeFromCGSize(CGSize cgsize)
{
	union { NSSize ns; CGSize cg; } u;
	u.cg = cgsize;
	return u.ns;
}

/* Return the CGSize that has the same value as NSSIZE. */
FOUNDATION_STATIC_INLINE CGSize NSSizeToCGSize(NSSize nssize)
{
	union { NSSize ns; CGSize cg; } u;
	u.ns = nssize;
	return u.cg;
}
#endif

#endif
