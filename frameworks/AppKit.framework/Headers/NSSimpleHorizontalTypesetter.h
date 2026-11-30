/*
 * NSSimpleHorizontalTypesetter.h: the old typesetter of the text system
 * (deprecated in 10.4).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <Foundation/NSRange.h>
#import <AppKit/NSFont.h>
#import <AppKit/NSTypesetter.h>

@class NSParagraphStyle, NSTextContainer, NSTextStorage;

/* The result of the layout of a line fragment. */
typedef enum {
	NSLayoutNotDone = 0,
	NSLayoutDone,
	NSLayoutCantFit,
	NSLayoutOutOfGlyphs
} NSLayoutStatus;

/* How a glyph is put relative to the glyph before it. */
typedef enum {
	NSGlyphLayoutAtAPoint = 0,
	NSGlyphLayoutAgainstAPoint,
	NSGlyphLayoutWithPrevious
} NSGlyphLayoutMode;

/* The direction of the layout. */
typedef enum {
	NSLayoutLeftToRight = 0,
	NSLayoutRightToLeft
} NSLayoutDirection;

/* The value of a baseline that is not yet known. */
#define NSBaselineNotSet (-1.0)

/* The number of glyphs that the typesetter gets at one time. */
#define NumGlyphsToGetEachTime (20)

/* The data that the typesetter keeps for each glyph of a line. */
typedef struct _NSTypesetterGlyphInfo {
	NSPoint curLocation;
	float extent;
	float belowBaseline;
	float aboveBaseline;
	unsigned glyphCharacterIndex;
	NSFont *font;
	NSSize attachmentSize;
	struct {
		unsigned int defaultPositioning:1;
		unsigned int dontShow:1;
		unsigned int isAttachment:1;
	} _giflags;
} NSTypesetterGlyphInfo;

/* The glyph info at index IX of the array GLYPHS. */
#define NSGlyphInfoAtIndex(IX) ((NSTypesetterGlyphInfo *)((void *)glyphs + (sizeof(NSTypesetterGlyphInfo) * (IX))))

/* A typesetter for horizontal text. */
@interface NSSimpleHorizontalTypesetter : NSTypesetter {
@private
	void *_retro_NSSimpleHorizontalTypesetter_reserved[68];
}
+ (id)sharedInstance;
- (NSTextContainer *)currentContainer;
- (NSParagraphStyle *)currentParagraphStyle;
- (NSTextStorage *)currentTextStorage;
- (NSTypesetterGlyphInfo *)baseOfTypesetterGlyphInfo;
- (unsigned)sizeOfTypesetterGlyphInfo;
- (unsigned)capacityOfTypesetterGlyphInfo;
- (unsigned)firstGlyphIndexOfCurrentLineFragment;
- (NSLayoutStatus)layoutGlyphsInHorizontalLineFragment:(NSRect *)lineFragmentRect baseline:(float *)baseline;
- (NSLayoutStatus)layoutControlGlyphForLineFragment:(NSRect)lineFrag;
- (void)layoutTab;
- (void)breakLineAtIndex:(unsigned)location;
- (unsigned)glyphIndexToBreakLineByHyphenatingWordAtIndex:(unsigned)charIndex;
- (unsigned)glyphIndexToBreakLineByWordWrappingAtIndex:(unsigned)charIndex;
- (void)fullJustifyLineAtGlyphIndex:(unsigned)glyphIndexForLineBreak;
- (void)clearGlyphCache;
- (void)fillAttributesCache;
- (void)clearAttributesCache;
- (unsigned)growGlyphCaches:(unsigned)desiredCapacity fillGlyphInfo:(BOOL)fillGlyphInfo;
- (void)updateCurGlyphOffset;
- (void)insertGlyph:(NSGlyph)glyph atGlyphIndex:(unsigned)glyphIndex characterIndex:(unsigned)charIndex;
- (void)typesetterLaidOneGlyph:(NSTypesetterGlyphInfo *)gl;
- (void)willSetLineFragmentRect:(NSRect *)aRect forGlyphRange:(NSRange)aRange usedRect:(NSRect *)bRect;
@end
