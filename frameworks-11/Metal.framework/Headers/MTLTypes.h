/*
 * MTLTypes.h: the small value types of Metal (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLTypes_h
#define MTLTypes_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define MTL_EXTERN extern "C"
#else
#define MTL_EXTERN extern
#endif

/* A position in a texture, in pixels. */
typedef struct {
	NSUInteger x, y, z;
} MTLOrigin;

/* A size in pixels, or a count of threads. */
typedef struct {
	NSUInteger width, height, depth;
} MTLSize;

/* A box in a texture. */
typedef struct {
	MTLOrigin origin;
	MTLSize size;
} MTLRegion;

/* Return an MTLOrigin. */
static inline MTLOrigin MTLOriginMake(NSUInteger x, NSUInteger y, NSUInteger z)
{
	MTLOrigin o = {x, y, z};
	return o;
}

/* Return an MTLSize. */
static inline MTLSize MTLSizeMake(NSUInteger width, NSUInteger height, NSUInteger depth)
{
	MTLSize s = {width, height, depth};
	return s;
}

/* Return a one-dimensional region. */
static inline MTLRegion MTLRegionMake1D(NSUInteger x, NSUInteger width)
{
	MTLRegion r = {{x, 0, 0}, {width, 1, 1}};
	return r;
}

/* Return a two-dimensional region. */
static inline MTLRegion MTLRegionMake2D(NSUInteger x, NSUInteger y, NSUInteger width, NSUInteger height)
{
	MTLRegion r = {{x, y, 0}, {width, height, 1}};
	return r;
}

/* Return a three-dimensional region. */
static inline MTLRegion MTLRegionMake3D(NSUInteger x, NSUInteger y, NSUInteger z,
                                        NSUInteger width, NSUInteger height, NSUInteger depth)
{
	MTLRegion r = {{x, y, z}, {width, height, depth}};
	return r;
}

/* A color that clears a color attachment. */
typedef struct {
	double red, green, blue, alpha;
} MTLClearColor;

/* Return an MTLClearColor. */
static inline MTLClearColor MTLClearColorMake(double red, double green, double blue, double alpha)
{
	MTLClearColor c = {red, green, blue, alpha};
	return c;
}

/* The area of the render target that a render pass draws in. */
typedef struct {
	double originX, originY, width, height, znear, zfar;
} MTLViewport;

/* A rectangle of the render target, in pixels. */
typedef struct {
	NSUInteger x, y, width, height;
} MTLScissorRect;

/* The comparison of a depth or stencil test or of a sampler. */
enum {
	MTLCompareFunctionNever = 0,
	MTLCompareFunctionLess = 1,
	MTLCompareFunctionEqual = 2,
	MTLCompareFunctionLessEqual = 3,
	MTLCompareFunctionGreater = 4,
	MTLCompareFunctionNotEqual = 5,
	MTLCompareFunctionGreaterEqual = 6,
	MTLCompareFunctionAlways = 7
};
typedef NSUInteger MTLCompareFunction;

#endif
