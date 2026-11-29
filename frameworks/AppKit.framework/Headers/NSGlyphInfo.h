/*
 * NSGlyphInfo.h: a glyph that replaces the glyphs of a range of
 * characters (10.2 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/NSFont.h>

@class NSString;

/* The character collections of the CID glyphs. */
typedef enum {
	NSIdentityMappingCharacterCollection = 0,
	NSAdobeCNS1CharacterCollection = 1,
	NSAdobeGB1CharacterCollection = 2,
	NSAdobeJapan1CharacterCollection = 3,
	NSAdobeJapan2CharacterCollection = 4,
	NSAdobeKorea1CharacterCollection = 5
} NSCharacterCollection;

/* A glyph of a font, by name, number or CID. */
@interface NSGlyphInfo : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSGlyphInfo_reserved[1];
}
+ (NSGlyphInfo *)glyphInfoWithGlyphName:(NSString *)glyphName forFont:(NSFont *)font baseString:(NSString *)theString;
+ (NSGlyphInfo *)glyphInfoWithGlyph:(NSGlyph)glyph forFont:(NSFont *)font baseString:(NSString *)theString;
+ (NSGlyphInfo *)glyphInfoWithCharacterIdentifier:(unsigned int)cid collection:(NSCharacterCollection)characterCollection baseString:(NSString *)theString;
- (NSString *)glyphName;
- (unsigned int)characterIdentifier;
- (NSCharacterCollection)characterCollection;
@end
