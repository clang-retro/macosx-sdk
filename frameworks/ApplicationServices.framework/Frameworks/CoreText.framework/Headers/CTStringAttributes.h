/*
 * CTStringAttributes.h: the attributes of an attributed string that Core Text uses.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTSTRINGATTRIBUTES_H_
#define CTSTRINGATTRIBUTES_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>

CG_EXTERN_C_BEGIN

CG_EXTERN const CFStringRef kCTFontAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTForegroundColorFromContextAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTKernAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTLigatureAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTForegroundColorAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTParagraphStyleAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTUnderlineStyleAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTSuperscriptAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTVerticalFormsAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTGlyphInfoAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTCharacterShapeAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTRunDelegateAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The styles of an underline. */
enum {
	kCTUnderlineStyleNone = 0x00,
	kCTUnderlineStyleSingle = 0x01,
	kCTUnderlineStyleThick = 0x02,
	kCTUnderlineStyleDouble = 0x09
};
typedef int32_t CTUnderlineStyle;

/* The patterns of an underline. */
enum {
	kCTUnderlinePatternSolid = 0x0000,
	kCTUnderlinePatternDot = 0x0100,
	kCTUnderlinePatternDash = 0x0200,
	kCTUnderlinePatternDashDot = 0x0300,
	kCTUnderlinePatternDashDotDot = 0x0400
};
typedef int32_t CTUnderlineStyleModifiers;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The attributes of 10.6: the stroke width (a percentage of the font size), the stroke color and the underline color. */
CG_EXTERN const CFStringRef kCTStrokeWidthAttributeName AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CG_EXTERN const CFStringRef kCTStrokeColorAttributeName AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CG_EXTERN const CFStringRef kCTUnderlineColorAttributeName AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* The baseline class of the text, a CFString (10.8 and later). */
CG_EXTERN const CFStringRef kCTBaselineClassAttributeName AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* The baseline information of the text and of its reference font, CFDictionaries. */
CG_EXTERN const CFStringRef kCTBaselineInfoAttributeName AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCTBaselineReferenceInfoAttributeName AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* The embedded writing directions of the text, a CFArray of CFNumbers. */
CG_EXTERN const CFStringRef kCTWritingDirectionAttributeName AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The baseline classes. */
CG_EXTERN const CFStringRef kCTBaselineClassRoman AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCTBaselineClassIdeographicCentered AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCTBaselineClassIdeographicLow AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCTBaselineClassIdeographicHigh AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCTBaselineClassHanging AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCTBaselineClassMath AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The keys of a baseline reference information dictionary. */
CG_EXTERN const CFStringRef kCTBaselineReferenceFont AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCTBaselineOriginalFont AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The values of kCTWritingDirectionAttributeName. */
enum {
	kCTWritingDirectionEmbedding = (0 << 1),
	kCTWritingDirectionOverride = (1 << 1)
};
#endif

CG_EXTERN_C_END

#endif
