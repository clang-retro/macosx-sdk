/*
 * CTRun.h: glyph runs: glyphs with the same attributes and direction.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTRUN_H_
#define CTRUN_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTRun *CTRunRef;

/* The status of a run. */
enum {
	kCTRunStatusNoStatus = 0,
	kCTRunStatusRightToLeft = (1U << 0),
	kCTRunStatusNonMonotonic = (1U << 1),
	kCTRunStatusHasNonIdentityMatrix = (1U << 2)
};
typedef uint32_t CTRunStatus;

CG_EXTERN CFTypeID CTRunGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFIndex CTRunGetGlyphCount(CTRunRef run) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFDictionaryRef CTRunGetAttributes(CTRunRef run) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTRunStatus CTRunGetStatus(CTRunRef run) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CGGlyph *CTRunGetGlyphsPtr(CTRunRef run) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CTRunGetGlyphs(CTRunRef run, CFRange range, CGGlyph buffer[]) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CGPoint *CTRunGetPositionsPtr(CTRunRef run) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CTRunGetPositions(CTRunRef run, CFRange range, CGPoint buffer[]) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFIndex *CTRunGetStringIndicesPtr(CTRunRef run) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CTRunGetStringIndices(CTRunRef run, CFRange range, CFIndex buffer[]) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFRange CTRunGetStringRange(CTRunRef run) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN double CTRunGetTypographicBounds(CTRunRef run, CFRange range, CGFloat *ascent, CGFloat *descent, CGFloat *leading) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGRect CTRunGetImageBounds(CTRunRef run, CGContextRef context, CFRange range) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGAffineTransform CTRunGetTextMatrix(CTRunRef run) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CTRunDraw(CTRunRef run, CGContextRef context, CFRange range) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Copy the advances of the glyphs in RANGE of RUN to BUFFER. */
CG_EXTERN void CTRunGetAdvances(CTRunRef run, CFRange range, CGSize buffer[]) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return a pointer to the advances of the glyphs of RUN, or NULL. */
CG_EXTERN const CGSize *CTRunGetAdvancesPtr(CTRunRef run) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
