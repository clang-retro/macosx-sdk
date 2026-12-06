/*
 * CTLine.h: lines: one line of text as glyph runs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTLINE_H_
#define CTLINE_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTLine *CTLineRef;

/* Where a line is truncated. */
enum {
	kCTLineTruncationStart = 0,
	kCTLineTruncationEnd = 1,
	kCTLineTruncationMiddle = 2
};
typedef uint32_t CTLineTruncationType;

CG_EXTERN CFTypeID CTLineGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTLineRef CTLineCreateWithAttributedString(CFAttributedStringRef string) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTLineRef CTLineCreateTruncatedLine(CTLineRef line, double width, CTLineTruncationType truncationType, CTLineRef truncationToken) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTLineRef CTLineCreateJustifiedLine(CTLineRef line, CGFloat justificationFactor, double justificationWidth) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFIndex CTLineGetGlyphCount(CTLineRef line) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CTLineGetGlyphRuns(CTLineRef line) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFRange CTLineGetStringRange(CTLineRef line) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN double CTLineGetPenOffsetForFlush(CTLineRef line, CGFloat flushFactor, double flushWidth) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CTLineDraw(CTLineRef line, CGContextRef context) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGRect CTLineGetImageBounds(CTLineRef line, CGContextRef context) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN double CTLineGetTypographicBounds(CTLineRef line, CGFloat *ascent, CGFloat *descent, CGFloat *leading) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN double CTLineGetTrailingWhitespaceWidth(CTLineRef line) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFIndex CTLineGetStringIndexForPosition(CTLineRef line, CGPoint position) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFloat CTLineGetOffsetForStringIndex(CTLineRef line, CFIndex charIndex, CGFloat *secondaryOffset) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* The options of CTLineGetBoundsWithOptions. */
enum {
	kCTLineBoundsExcludeTypographicLeading = 1 << 0,
	kCTLineBoundsExcludeTypographicShifts = 1 << 1,
	kCTLineBoundsUseHangingPunctuation = 1 << 2,
	kCTLineBoundsUseGlyphPathBounds = 1 << 3,
	kCTLineBoundsUseOpticalBounds = 1 << 4
};
typedef CFOptionFlags CTLineBoundsOptions;

/* Return the bounds of LINE. */
CG_EXTERN CGRect CTLineGetBoundsWithOptions(CTLineRef line, CTLineBoundsOptions options) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
