/*
 * CTFrame.h: frames: lines of text in a path.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTFRAME_H_
#define CTFRAME_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CTLine.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTFrame *CTFrameRef;

CG_EXTERN CFTypeID CTFrameGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The direction in which the lines of a frame go. */
enum {
	kCTFrameProgressionTopToBottom = 0,
	kCTFrameProgressionRightToLeft = 1
};
typedef uint32_t CTFrameProgression;

/* The keys of the frame attributes dictionary. */
CG_EXTERN const CFStringRef kCTFrameProgressionAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CFRange CTFrameGetStringRange(CTFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFRange CTFrameGetVisibleStringRange(CTFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGPathRef CTFrameGetPath(CTFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFDictionaryRef CTFrameGetFrameAttributes(CTFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CTFrameGetLines(CTFrameRef frame) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CTFrameGetLineOrigins(CTFrameRef frame, CFRange range, CGPoint origins[]) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CTFrameDraw(CTFrameRef frame, CGContextRef context) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The fill rules of the path of a frame. */
enum {
	kCTFramePathFillEvenOdd = 0,
	kCTFramePathFillWindingNumber = 1
};
typedef uint32_t CTFramePathFillRule;

/* The frame attributes of 10.7: the fill rule, the width, the clipping paths, and the path of a clipping path. */
CG_EXTERN const CFStringRef kCTFramePathFillRuleAttributeName AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
CG_EXTERN const CFStringRef kCTFramePathWidthAttributeName AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
CG_EXTERN const CFStringRef kCTFrameClippingPathsAttributeName AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
CG_EXTERN const CFStringRef kCTFramePathClippingPathAttributeName AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
