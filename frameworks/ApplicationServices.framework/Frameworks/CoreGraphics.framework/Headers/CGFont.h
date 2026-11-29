/*
 * CGFont.h: fonts and glyphs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGFONT_H_
#define CGFONT_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGDataProvider.h>
#include <CoreGraphics/CGGeometry.h>

CG_EXTERN_C_BEGIN

typedef struct CGFont *CGFontRef;
typedef unsigned short CGFontIndex;
typedef CGFontIndex CGGlyph;

enum {
	kCGFontIndexMax = ((1 << 16) - 2),
	kCGFontIndexInvalid = ((1 << 16) - 1),
	kCGGlyphMax = kCGFontIndexMax
};

/* The PostScript formats of a font subset (10.5 and later). */
enum CGFontPostScriptFormat {
	kCGFontPostScriptFormatType1 = 1,
	kCGFontPostScriptFormatType3 = 3,
	kCGFontPostScriptFormatType42 = 42
};
typedef enum CGFontPostScriptFormat CGFontPostScriptFormat;

CG_EXTERN CFTypeID CGFontGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGFontRef CGFontCreateWithPlatformFont(void *platformFontReference);
CG_EXTERN CGFontRef CGFontCreateWithDataProvider(CGDataProviderRef provider);
CG_EXTERN CGFontRef CGFontCreateWithFontName(CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFontRef CGFontCreateCopyWithVariations(CGFontRef font, CFDictionaryRef variations) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGFontRef CGFontRetain(CGFontRef font);
CG_EXTERN void CGFontRelease(CGFontRef font);
CG_EXTERN CFStringRef CGFontCopyPostScriptName(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFStringRef CGFontCopyFullName(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CGFontCopyVariationAxes(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFDictionaryRef CGFontCopyVariations(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN size_t CGFontGetNumberOfGlyphs(CGFontRef font);
CG_EXTERN int CGFontGetUnitsPerEm(CGFontRef font);
CG_EXTERN int CGFontGetAscent(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN int CGFontGetDescent(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN int CGFontGetLeading(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN int CGFontGetCapHeight(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN int CGFontGetXHeight(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGRect CGFontGetFontBBox(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN float CGFontGetItalicAngle(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN float CGFontGetStemV(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN bool CGFontGetGlyphAdvances(CGFontRef font, const CGGlyph glyphs[], size_t count, int advances[]);
CG_EXTERN bool CGFontGetGlyphBBoxes(CGFontRef font, const CGGlyph glyphs[], size_t count, CGRect bboxes[]) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGGlyph CGFontGetGlyphWithGlyphName(CGFontRef font, CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFStringRef CGFontCopyGlyphNameForGlyph(CGFontRef font, CGGlyph glyph) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN bool CGFontCanCreatePostScriptSubset(CGFontRef font, CGFontPostScriptFormat format) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFDataRef CGFontCreatePostScriptSubset(CGFontRef font, CFStringRef subsetName, CGFontPostScriptFormat format, const CGGlyph glyphs[], size_t count, const CGGlyph encoding[256]) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFDataRef CGFontCreatePostScriptEncoding(CGFontRef font, const CGGlyph encoding[256]) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFArrayRef CGFontCopyTableTags(CGFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFDataRef CGFontCopyTableForTag(CGFontRef font, uint32_t tag) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of a variation axis dictionary. */
CG_EXTERN const CFStringRef kCGFontVariationAxisName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGFontVariationAxisMinValue AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGFontVariationAxisMaxValue AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGFontVariationAxisDefaultValue AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN_C_END

#endif
