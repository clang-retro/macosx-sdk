/*
 * CTFont.h: fonts: a font at a size, with its metrics and glyphs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTFONT_H_
#define CTFONT_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
/* From 10.9, Core Text is a framework at the top level and can come
   without ApplicationServices. Then it declares ATSFontRef itself. */
#if defined(__has_include)
#if __has_include(<ATS/ATSTypes.h>)
#include <ATS/ATSTypes.h>
#define __CT_HAS_ATS_TYPES 1
#endif
#else
#include <ATS/ATSTypes.h>
#define __CT_HAS_ATS_TYPES 1
#endif
#if !defined(__CT_HAS_ATS_TYPES) && !defined(__ATSTYPES__)
typedef UInt32 ATSFontRef;
#endif
#include <CoreText/CTFontDescriptor.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTFont *CTFontRef;

CG_EXTERN CFTypeID CTFontGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the font names. */
CG_EXTERN const CFStringRef kCTFontCopyrightNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFamilyNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontSubFamilyNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontStyleNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontUniqueNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFullNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontVersionNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontPostScriptNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontTrademarkNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontManufacturerNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontDesignerNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontDescriptionNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontVendorURLNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontDesignerURLNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontLicenseNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontLicenseURLNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontSampleTextNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontPostScriptCIDNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CTFontRef CTFontCreateWithName(CFStringRef name, CGFloat size, const CGAffineTransform *matrix) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontRef CTFontCreateWithFontDescriptor(CTFontDescriptorRef descriptor, CGFloat size, const CGAffineTransform *matrix) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The fonts of the user interface. */
enum {
	kCTFontNoFontType = -1,
	kCTFontUserFontType = 0,
	kCTFontUserFixedPitchFontType = 1,
	kCTFontSystemFontType = 2,
	kCTFontEmphasizedSystemFontType = 3,
	kCTFontSmallSystemFontType = 4,
	kCTFontSmallEmphasizedSystemFontType = 5,
	kCTFontMiniSystemFontType = 6,
	kCTFontMiniEmphasizedSystemFontType = 7,
	kCTFontViewsFontType = 8,
	kCTFontApplicationFontType = 9,
	kCTFontLabelFontType = 10,
	kCTFontMenuTitleFontType = 11,
	kCTFontMenuItemFontType = 12,
	kCTFontMenuItemMarkFontType = 13,
	kCTFontMenuItemCmdKeyFontType = 14,
	kCTFontWindowTitleFontType = 15,
	kCTFontPushButtonFontType = 16,
	kCTFontUtilityWindowTitleFontType = 17,
	kCTFontAlertHeaderFontType = 18,
	kCTFontSystemDetailFontType = 19,
	kCTFontEmphasizedSystemDetailFontType = 20,
	kCTFontToolbarFontType = 21,
	kCTFontSmallToolbarFontType = 22,
	kCTFontMessageFontType = 23,
	kCTFontPaletteFontType = 24,
	kCTFontToolTipFontType = 25,
	kCTFontControlContentFontType = 26
};
typedef uint32_t CTFontUIFontType;

CG_EXTERN CTFontRef CTFontCreateUIFontForLanguage(CTFontUIFontType uiType, CGFloat size, CFStringRef language) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontRef CTFontCreateCopyWithAttributes(CTFontRef font, CGFloat size, const CGAffineTransform *matrix, CTFontDescriptorRef attributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontRef CTFontCreateCopyWithSymbolicTraits(CTFontRef font, CGFloat size, const CGAffineTransform *matrix, CTFontSymbolicTraits symTraitValue, CTFontSymbolicTraits symTraitMask) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontRef CTFontCreateCopyWithFamily(CTFontRef font, CGFloat size, const CGAffineTransform *matrix, CFStringRef family) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontRef CTFontCreateForString(CTFontRef currentFont, CFStringRef string, CFRange range) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CTFontDescriptorRef CTFontCopyFontDescriptor(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFTypeRef CTFontCopyAttribute(CTFontRef font, CFStringRef attribute) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFloat CTFontGetSize(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGAffineTransform CTFontGetMatrix(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontSymbolicTraits CTFontGetSymbolicTraits(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFDictionaryRef CTFontCopyTraits(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CFStringRef CTFontCopyPostScriptName(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFStringRef CTFontCopyFamilyName(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFStringRef CTFontCopyFullName(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFStringRef CTFontCopyDisplayName(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFStringRef CTFontCopyName(CTFontRef font, CFStringRef nameKey) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFStringRef CTFontCopyLocalizedName(CTFontRef font, CFStringRef nameKey, CFStringRef *language) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CFCharacterSetRef CTFontCopyCharacterSet(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFStringEncoding CTFontGetStringEncoding(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CTFontCopySupportedLanguages(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN bool CTFontGetGlyphsForCharacters(CTFontRef font, const UniChar characters[], CGGlyph glyphs[], CFIndex count) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CGFloat CTFontGetAscent(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFloat CTFontGetDescent(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFloat CTFontGetLeading(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN unsigned CTFontGetUnitsPerEm(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFIndex CTFontGetGlyphCount(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGRect CTFontGetBoundingBox(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFloat CTFontGetUnderlinePosition(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFloat CTFontGetUnderlineThickness(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFloat CTFontGetSlantAngle(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFloat CTFontGetCapHeight(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFloat CTFontGetXHeight(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CGGlyph CTFontGetGlyphWithName(CTFontRef font, CFStringRef glyphName) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGRect CTFontGetBoundingRectsForGlyphs(CTFontRef font, CTFontOrientation orientation, const CGGlyph glyphs[], CGRect boundingRects[], CFIndex count) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN double CTFontGetAdvancesForGlyphs(CTFontRef font, CTFontOrientation orientation, const CGGlyph glyphs[], CGSize advances[], CFIndex count) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CTFontGetVerticalTranslationsForGlyphs(CTFontRef font, const CGGlyph glyphs[], CGSize translations[], CFIndex count) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGPathRef CTFontCreatePathForGlyph(CTFontRef font, CGGlyph glyph, const CGAffineTransform *transform) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of a variation axis dictionary. */
CG_EXTERN const CFStringRef kCTFontVariationAxisIdentifierKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontVariationAxisMinimumValueKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontVariationAxisMaximumValueKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontVariationAxisDefaultValueKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontVariationAxisNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CFArrayRef CTFontCopyVariationAxes(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFDictionaryRef CTFontCopyVariation(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of a feature dictionary. */
CG_EXTERN const CFStringRef kCTFontFeatureTypeIdentifierKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFeatureTypeNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFeatureTypeExclusiveKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFeatureTypeSelectorsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFeatureSelectorIdentifierKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFeatureSelectorNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFeatureSelectorDefaultKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFeatureSelectorSettingKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CFArrayRef CTFontCopyFeatures(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CTFontCopyFeatureSettings(CTFontRef font) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CGFontRef CTFontCopyGraphicsFont(CTFontRef font, CTFontDescriptorRef *attributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontRef CTFontCreateWithGraphicsFont(CGFontRef graphicsFont, CGFloat size, const CGAffineTransform *matrix, CTFontDescriptorRef attributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN ATSFontRef CTFontGetPlatformFont(CTFontRef font, CTFontDescriptorRef *attributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontRef CTFontCreateWithPlatformFont(ATSFontRef platformFont, CGFloat size, const CGAffineTransform *matrix, CTFontDescriptorRef attributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontRef CTFontCreateWithQuickdrawInstance(ConstStr255Param name, int16_t identifier, uint8_t style, CGFloat size) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The tags of the font tables. */
enum {
	kCTFontTableBASE = 0x42415345U /* 'BASE' */,
	kCTFontTableCFF = 0x43464620U /* 'CFF ' */,
	kCTFontTableDSIG = 0x44534947U /* 'DSIG' */,
	kCTFontTableEBDT = 0x45424454U /* 'EBDT' */,
	kCTFontTableEBLC = 0x45424C43U /* 'EBLC' */,
	kCTFontTableEBSC = 0x45425343U /* 'EBSC' */,
	kCTFontTableGDEF = 0x47444546U /* 'GDEF' */,
	kCTFontTableGPOS = 0x47504F53U /* 'GPOS' */,
	kCTFontTableGSUB = 0x47535542U /* 'GSUB' */,
	kCTFontTableJSTF = 0x4A535446U /* 'JSTF' */,
	kCTFontTableLTSH = 0x4C545348U /* 'LTSH' */,
	kCTFontTableOS2 = 0x4F532F32U /* 'OS/2' */,
	kCTFontTablePCLT = 0x50434C54U /* 'PCLT' */,
	kCTFontTableVDMX = 0x56444D58U /* 'VDMX' */,
	kCTFontTableVORG = 0x564F5247U /* 'VORG' */,
	kCTFontTableZapf = 0x5A617066U /* 'Zapf' */,
	kCTFontTableacnt = 0x61636E74U /* 'acnt' */,
	kCTFontTableavar = 0x61766172U /* 'avar' */,
	kCTFontTablebdat = 0x62646174U /* 'bdat' */,
	kCTFontTablebhed = 0x62686564U /* 'bhed' */,
	kCTFontTablebloc = 0x626C6F63U /* 'bloc' */,
	kCTFontTablebsln = 0x62736C6EU /* 'bsln' */,
	kCTFontTablecmap = 0x636D6170U /* 'cmap' */,
	kCTFontTablecvar = 0x63766172U /* 'cvar' */,
	kCTFontTablecvt = 0x63767420U /* 'cvt ' */,
	kCTFontTablefdsc = 0x66647363U /* 'fdsc' */,
	kCTFontTablefeat = 0x66656174U /* 'feat' */,
	kCTFontTablefmtx = 0x666D7478U /* 'fmtx' */,
	kCTFontTablefpgm = 0x6670676DU /* 'fpgm' */,
	kCTFontTablefvar = 0x66766172U /* 'fvar' */,
	kCTFontTablegasp = 0x67617370U /* 'gasp' */,
	kCTFontTableglyf = 0x676C7966U /* 'glyf' */,
	kCTFontTablegvar = 0x67766172U /* 'gvar' */,
	kCTFontTablehdmx = 0x68646D78U /* 'hdmx' */,
	kCTFontTablehead = 0x68656164U /* 'head' */,
	kCTFontTablehhea = 0x68686561U /* 'hhea' */,
	kCTFontTablehmtx = 0x686D7478U /* 'hmtx' */,
	kCTFontTablehsty = 0x68737479U /* 'hsty' */,
	kCTFontTablejust = 0x6A757374U /* 'just' */,
	kCTFontTablekern = 0x6B65726EU /* 'kern' */,
	kCTFontTablelcar = 0x6C636172U /* 'lcar' */,
	kCTFontTableloca = 0x6C6F6361U /* 'loca' */,
	kCTFontTablemaxp = 0x6D617870U /* 'maxp' */,
	kCTFontTablemort = 0x6D6F7274U /* 'mort' */,
	kCTFontTablemorx = 0x6D6F7278U /* 'morx' */,
	kCTFontTablename = 0x6E616D65U /* 'name' */,
	kCTFontTableopbd = 0x6F706264U /* 'opbd' */,
	kCTFontTablepost = 0x706F7374U /* 'post' */,
	kCTFontTableprep = 0x70726570U /* 'prep' */,
	kCTFontTableprop = 0x70726F70U /* 'prop' */,
	kCTFontTablesbit = 0x73626974U /* 'sbit' */,
	kCTFontTablesbix = 0x73626978U /* 'sbix' */,
	kCTFontTabletrak = 0x7472616BU /* 'trak' */,
	kCTFontTablevhea = 0x76686561U /* 'vhea' */,
	kCTFontTablevmtx = 0x766D7478U /* 'vmtx' */
};
typedef FourCharCode CTFontTableTag;

typedef uint32_t CTFontTableOptions;
enum {
	kCTFontTableOptionNoOptions = 0,
	kCTFontTableOptionExcludeSynthetic = (1U << 0)
};

CG_EXTERN CFArrayRef CTFontCopyAvailableTables(CTFontRef font, CTFontTableOptions options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFDataRef CTFontCopyTable(CTFontRef font, CTFontTableTag table, CTFontTableOptions options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFIndex CTFontGetLigatureCaretPositions(CTFontRef font, CGGlyph glyph, CGFloat positions[], CFIndex maxPositions) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The options of CTFontCreateWithNameAndOptions and CTFontCreateWithFontDescriptorAndOptions. */
enum {
	kCTFontOptionsDefault = 0,
	kCTFontOptionsPreventAutoActivation = 1 << 0,
	kCTFontOptionsPreferSystemFont = 1 << 2
};
typedef CFOptionFlags CTFontOptions;

/* Make the font NAME of SIZE, changed by MATRIX (it can be NULL), with OPTIONS. */
CG_EXTERN CTFontRef CTFontCreateWithNameAndOptions(CFStringRef name, CGFloat size, const CGAffineTransform *matrix, CTFontOptions options) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Make the font of DESCRIPTOR of SIZE, changed by MATRIX (it can be NULL), with OPTIONS. */
CG_EXTERN CTFontRef CTFontCreateWithFontDescriptorAndOptions(CTFontDescriptorRef descriptor, CGFloat size, const CGAffineTransform *matrix, CTFontOptions options) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Draw COUNT glyphs of FONT at POSITIONS in CONTEXT. */
CG_EXTERN void CTFontDrawGlyphs(CTFontRef font, const CGGlyph glyphs[], const CGPoint positions[], size_t count, CGContextRef context) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* Return the cascade list of FONT for the languages LANGUAGEPREFLIST. */
CG_EXTERN CFArrayRef CTFontCopyDefaultCascadeListForLanguages(CTFontRef font, CFArrayRef languagePrefList) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* Return the optical bounds of the glyphs, and their union. */
CG_EXTERN CGRect CTFontGetOpticalBoundsForGlyphs(CTFontRef font, const CGGlyph glyphs[], CGRect boundingRects[], CFIndex count, CFOptionFlags options) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
