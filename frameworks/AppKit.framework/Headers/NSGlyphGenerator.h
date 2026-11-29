/*
 * NSGlyphGenerator.h: the object that makes glyphs from characters
 * (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSAttributedString.h>
#import <AppKit/NSFont.h>

/* The options of -generateGlyphsForGlyphStorage:. */
enum {
	NSShowControlGlyphs = (1 << 0),
	NSShowInvisibleGlyphs = (1 << 1),
	NSWantsBidiLevels = (1 << 2)
};

/* The object that receives the glyphs of a glyph generator. */
@protocol NSGlyphStorage
- (void)insertGlyphs:(const NSGlyph *)glyphs length:(unsigned int)length forStartingGlyphAtIndex:(unsigned int)glyphIndex characterIndex:(unsigned int)charIndex;
- (void)setIntAttribute:(int)attributeTag value:(int)val forGlyphAtIndex:(unsigned)glyphIndex;
- (NSAttributedString *)attributedString;
- (unsigned int)layoutOptions;
@end

/* The object that makes the glyphs of a text. */
@interface NSGlyphGenerator : NSObject
- (void)generateGlyphsForGlyphStorage:(id <NSGlyphStorage>)glyphStorage desiredNumberOfCharacters:(unsigned int)nChars glyphIndex:(unsigned int *)glyphIndex characterIndex:(unsigned int *)charIndex;
+ (id)sharedGlyphGenerator;
@end
