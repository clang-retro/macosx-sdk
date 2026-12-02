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

CG_EXTERN_C_END

#endif
