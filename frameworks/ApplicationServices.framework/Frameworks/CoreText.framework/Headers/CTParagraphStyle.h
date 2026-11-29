/*
 * CTParagraphStyle.h: paragraph styles: the alignment, indents, tabs and spacing of a paragraph.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTPARAGRAPHSTYLE_H_
#define CTPARAGRAPHSTYLE_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTParagraphStyle *CTParagraphStyleRef;

CG_EXTERN CFTypeID CTParagraphStyleGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The alignment of text. */
enum {
	kCTLeftTextAlignment = 0,
	kCTRightTextAlignment = 1,
	kCTCenterTextAlignment = 2,
	kCTJustifiedTextAlignment = 3,
	kCTNaturalTextAlignment = 4
};
typedef uint8_t CTTextAlignment;

/* How a line breaks or is truncated. */
enum {
	kCTLineBreakByWordWrapping = 0,
	kCTLineBreakByCharWrapping = 1,
	kCTLineBreakByClipping = 2,
	kCTLineBreakByTruncatingHead = 3,
	kCTLineBreakByTruncatingTail = 4,
	kCTLineBreakByTruncatingMiddle = 5
};
typedef uint8_t CTLineBreakMode;

/* The base writing direction. */
enum {
	kCTWritingDirectionNatural = -1,
	kCTWritingDirectionLeftToRight = 0,
	kCTWritingDirectionRightToLeft = 1
};
typedef int8_t CTWritingDirection;

/* The settings of a paragraph style. */
enum {
	kCTParagraphStyleSpecifierAlignment = 0,
	kCTParagraphStyleSpecifierFirstLineHeadIndent = 1,
	kCTParagraphStyleSpecifierHeadIndent = 2,
	kCTParagraphStyleSpecifierTailIndent = 3,
	kCTParagraphStyleSpecifierTabStops = 4,
	kCTParagraphStyleSpecifierDefaultTabInterval = 5,
	kCTParagraphStyleSpecifierLineBreakMode = 6,
	kCTParagraphStyleSpecifierLineHeightMultiple = 7,
	kCTParagraphStyleSpecifierMaximumLineHeight = 8,
	kCTParagraphStyleSpecifierMinimumLineHeight = 9,
	kCTParagraphStyleSpecifierLineSpacing = 10,
	kCTParagraphStyleSpecifierParagraphSpacing = 11,
	kCTParagraphStyleSpecifierParagraphSpacingBefore = 12,
	kCTParagraphStyleSpecifierBaseWritingDirection = 13,
	kCTParagraphStyleSpecifierCount = 14
};
typedef uint32_t CTParagraphStyleSpecifier;

/* One setting of a paragraph style: the setting and its value. */
struct CTParagraphStyleSetting {
	CTParagraphStyleSpecifier spec;
	size_t valueSize;
	const void *value;
};
typedef struct CTParagraphStyleSetting CTParagraphStyleSetting;

CG_EXTERN CTParagraphStyleRef CTParagraphStyleCreate(const CTParagraphStyleSetting *settings, CFIndex settingCount) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTParagraphStyleRef CTParagraphStyleCreateCopy(CTParagraphStyleRef paragraphStyle) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN bool CTParagraphStyleGetValueForSpecifier(CTParagraphStyleRef paragraphStyle, CTParagraphStyleSpecifier spec, size_t valueBufferSize, void *valueBuffer) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN_C_END

#endif
