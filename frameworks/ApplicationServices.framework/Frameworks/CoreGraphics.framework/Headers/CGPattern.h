/*
 * CGPattern.h: patterns that fill or stroke a path.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGPATTERN_H_
#define CGPATTERN_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGAffineTransform.h>

typedef struct CGPattern *CGPatternRef;

/* CGContext.h defines CGContextRef before it includes this header. */
#include <CoreGraphics/CGContext.h>

CG_EXTERN_C_BEGIN

/* How the cells of a pattern are put on the device grid. */
enum CGPatternTiling {
	kCGPatternTilingNoDistortion,
	kCGPatternTilingConstantSpacingMinimalDistortion,
	kCGPatternTilingConstantSpacing
};
typedef enum CGPatternTiling CGPatternTiling;

typedef void (*CGPatternDrawPatternCallback)(void *info, CGContextRef c);
typedef void (*CGPatternReleaseInfoCallback)(void *info);

/* The callbacks of a pattern. VERSION is 0. */
struct CGPatternCallbacks {
	unsigned int version;
	CGPatternDrawPatternCallback drawPattern;
	CGPatternReleaseInfoCallback releaseInfo;
};
typedef struct CGPatternCallbacks CGPatternCallbacks;

CG_EXTERN CFTypeID CGPatternGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGPatternRef CGPatternCreate(void *info, CGRect bounds, CGAffineTransform matrix, float xStep, float yStep, CGPatternTiling tiling, bool isColored, const CGPatternCallbacks *callbacks);
CG_EXTERN CGPatternRef CGPatternRetain(CGPatternRef pattern);
CG_EXTERN void CGPatternRelease(CGPatternRef pattern);

CG_EXTERN_C_END

#endif
