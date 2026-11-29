/*
 * CTGlyphInfo.h: glyph info objects: a glyph for a character sequence.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTGLYPHINFO_H_
#define CTGLYPHINFO_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CTFont.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTGlyphInfo *CTGlyphInfoRef;

CG_EXTERN CFTypeID CTGlyphInfoGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The character collections of a character identifier. */
enum {
	kCTIdentityMappingCharacterCollection = 0,
	kCTAdobeCNS1CharacterCollection = 1,
	kCTAdobeGB1CharacterCollection = 2,
	kCTAdobeJapan1CharacterCollection = 3,
	kCTAdobeJapan2CharacterCollection = 4,
	kCTAdobeKorea1CharacterCollection = 5
};
typedef uint16_t CTCharacterCollection;

CG_EXTERN CTGlyphInfoRef CTGlyphInfoCreateWithGlyphName(CFStringRef glyphName, CTFontRef font, CFStringRef baseString) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTGlyphInfoRef CTGlyphInfoCreateWithGlyph(CGGlyph glyph, CTFontRef font, CFStringRef baseString) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTGlyphInfoRef CTGlyphInfoCreateWithCharacterIdentifier(CGFontIndex cid, CTCharacterCollection collection, CFStringRef baseString) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFStringRef CTGlyphInfoGetGlyphName(CTGlyphInfoRef glyphInfo) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGFontIndex CTGlyphInfoGetCharacterIdentifier(CTGlyphInfoRef glyphInfo) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTCharacterCollection CTGlyphInfoGetCharacterCollection(CTGlyphInfoRef glyphInfo) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN_C_END

#endif
