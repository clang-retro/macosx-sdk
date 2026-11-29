/*
 * NSLayoutManager.h: the object that lays out and draws the glyphs of
 * a text storage.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/NSFont.h>
#import <AppKit/NSImageCell.h>
#import <AppKit/NSGlyphGenerator.h>
#import <AppKit/NSTextStorage.h>

@class NSArray, NSColor, NSDictionary, NSGlyphGenerator, NSParagraphStyle, NSRulerView, NSTextBlock,
	NSTextContainer, NSTextView, NSTypesetter, NSView, NSWindow;

/* The kinds of typesetter. */
typedef enum {
	NSTypesetterLatestBehavior = -1,
	NSTypesetterOriginalBehavior = 0,
	NSTypesetterBehavior_10_2_WithCompatibility = 1,
	NSTypesetterBehavior_10_2 = 2,
	NSTypesetterBehavior_10_3 = 3,
	NSTypesetterBehavior_10_4 = 4
} NSTypesetterBehavior;

/* The values of the glyph attribute NSGlyphAttributeInscribe. */
typedef enum {
	NSGlyphInscribeBase = 0,
	NSGlyphInscribeBelow = 1,
	NSGlyphInscribeAbove = 2,
	NSGlyphInscribeOverstrike = 3,
	NSGlyphInscribeOverBelow = 4
} NSGlyphInscription;

/* The glyph attributes. */
enum {
	NSGlyphAttributeSoft = 0,
	NSGlyphAttributeElastic = 1,
	NSGlyphAttributeBidiLevel = 2,
	NSGlyphAttributeInscribe = 5
};

/* The object that maps characters to glyphs, lays out the glyphs in
   text containers and draws them. */
@interface NSLayoutManager : NSObject <NSCoding, NSGlyphStorage> {
@private
	void *_retro_NSLayoutManager_reserved[80];
}
- (id)init;
- (NSTextStorage *)textStorage;
- (void)setTextStorage:(NSTextStorage *)textStorage;
- (NSAttributedString *)attributedString;
- (void)replaceTextStorage:(NSTextStorage *)newTextStorage;
- (NSGlyphGenerator *)glyphGenerator AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setGlyphGenerator:(NSGlyphGenerator *)glyphGenerator AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSTypesetter *)typesetter;
- (void)setTypesetter:(NSTypesetter *)typesetter;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (NSArray *)textContainers;
- (void)addTextContainer:(NSTextContainer *)container;
- (void)insertTextContainer:(NSTextContainer *)container atIndex:(unsigned)index;
- (void)removeTextContainerAtIndex:(unsigned)index;
- (void)textContainerChangedGeometry:(NSTextContainer *)container;
- (void)textContainerChangedTextView:(NSTextContainer *)container;
- (void)setBackgroundLayoutEnabled:(BOOL)flag;
- (BOOL)backgroundLayoutEnabled;
- (void)setUsesScreenFonts:(BOOL)flag;
- (BOOL)usesScreenFonts;
- (void)setShowsInvisibleCharacters:(BOOL)flag;
- (BOOL)showsInvisibleCharacters;
- (void)setShowsControlCharacters:(BOOL)flag;
- (BOOL)showsControlCharacters;
- (void)setHyphenationFactor:(float)factor;
- (float)hyphenationFactor;
- (void)setDefaultAttachmentScaling:(NSImageScaling)scaling AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSImageScaling)defaultAttachmentScaling AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)setTypesetterBehavior:(NSTypesetterBehavior)theBehavior AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSTypesetterBehavior)typesetterBehavior AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (unsigned)layoutOptions AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)setAllowsNonContiguousLayout:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)allowsNonContiguousLayout AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)hasNonContiguousLayout AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)invalidateGlyphsForCharacterRange:(NSRange)charRange changeInLength:(int)delta actualCharacterRange:(NSRangePointer)actualCharRange;
- (void)invalidateLayoutForCharacterRange:(NSRange)charRange actualCharacterRange:(NSRangePointer)actualCharRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)invalidateLayoutForCharacterRange:(NSRange)charRange isSoft:(BOOL)flag actualCharacterRange:(NSRangePointer)actualCharRange;
- (void)invalidateDisplayForCharacterRange:(NSRange)charRange;
- (void)invalidateDisplayForGlyphRange:(NSRange)glyphRange;
- (void)textStorage:(NSTextStorage *)str edited:(unsigned)editedMask range:(NSRange)newCharRange changeInLength:(int)delta invalidatedRange:(NSRange)invalidatedCharRange;
- (void)ensureGlyphsForCharacterRange:(NSRange)charRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)ensureGlyphsForGlyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)ensureLayoutForCharacterRange:(NSRange)charRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)ensureLayoutForGlyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)ensureLayoutForTextContainer:(NSTextContainer *)container AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)ensureLayoutForBoundingRect:(NSRect)bounds inTextContainer:(NSTextContainer *)container AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)insertGlyphs:(const NSGlyph *)glyphs length:(unsigned)length forStartingGlyphAtIndex:(unsigned)glyphIndex characterIndex:(unsigned)charIndex;
- (void)insertGlyph:(NSGlyph)glyph atGlyphIndex:(unsigned)glyphIndex characterIndex:(unsigned)charIndex;
- (void)replaceGlyphAtIndex:(unsigned)glyphIndex withGlyph:(NSGlyph)newGlyph;
- (void)deleteGlyphsInRange:(NSRange)glyphRange;
- (void)setCharacterIndex:(unsigned)charIndex forGlyphAtIndex:(unsigned)glyphIndex;
- (void)setIntAttribute:(int)attributeTag value:(int)val forGlyphAtIndex:(unsigned)glyphIndex;
- (void)invalidateGlyphsOnLayoutInvalidationForGlyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (unsigned)numberOfGlyphs;
- (NSGlyph)glyphAtIndex:(unsigned)glyphIndex isValidIndex:(BOOL *)isValidIndex;
- (NSGlyph)glyphAtIndex:(unsigned)glyphIndex;
- (BOOL)isValidGlyphIndex:(unsigned)glyphIndex;
- (unsigned)characterIndexForGlyphAtIndex:(unsigned)glyphIndex;
- (unsigned)glyphIndexForCharacterAtIndex:(unsigned)charIndex AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)intAttribute:(int)attributeTag forGlyphAtIndex:(unsigned)glyphIndex;
- (unsigned)getGlyphsInRange:(NSRange)glyphRange glyphs:(NSGlyph *)glyphBuffer characterIndexes:(unsigned *)charIndexBuffer glyphInscriptions:(NSGlyphInscription *)inscribeBuffer elasticBits:(BOOL *)elasticBuffer;
- (unsigned)getGlyphsInRange:(NSRange)glyphRange glyphs:(NSGlyph *)glyphBuffer characterIndexes:(unsigned *)charIndexBuffer glyphInscriptions:(NSGlyphInscription *)inscribeBuffer elasticBits:(BOOL *)elasticBuffer bidiLevels:(unsigned char *)bidiLevelBuffer AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (unsigned)getGlyphs:(NSGlyph *)glyphArray range:(NSRange)glyphRange;
- (void)setTextContainer:(NSTextContainer *)container forGlyphRange:(NSRange)glyphRange;
- (void)setLineFragmentRect:(NSRect)fragmentRect forGlyphRange:(NSRange)glyphRange usedRect:(NSRect)usedRect;
- (void)setExtraLineFragmentRect:(NSRect)fragmentRect usedRect:(NSRect)usedRect textContainer:(NSTextContainer *)container;
- (void)setLocation:(NSPoint)location forStartOfGlyphRange:(NSRange)glyphRange;
- (void)setNotShownAttribute:(BOOL)flag forGlyphAtIndex:(unsigned)glyphIndex;
- (void)setDrawsOutsideLineFragment:(BOOL)flag forGlyphAtIndex:(unsigned)glyphIndex;
- (void)setAttachmentSize:(NSSize)attachmentSize forGlyphRange:(NSRange)glyphRange;
- (void)getFirstUnlaidCharacterIndex:(unsigned *)charIndex glyphIndex:(unsigned *)glyphIndex;
- (unsigned)firstUnlaidCharacterIndex;
- (unsigned)firstUnlaidGlyphIndex;
- (NSTextContainer *)textContainerForGlyphAtIndex:(unsigned)glyphIndex effectiveRange:(NSRangePointer)effectiveGlyphRange;
- (NSTextContainer *)textContainerForGlyphAtIndex:(unsigned)glyphIndex effectiveRange:(NSRangePointer)effectiveGlyphRange withoutAdditionalLayout:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSRect)usedRectForTextContainer:(NSTextContainer *)container;
- (NSRect)lineFragmentRectForGlyphAtIndex:(unsigned)glyphIndex effectiveRange:(NSRangePointer)effectiveGlyphRange;
- (NSRect)lineFragmentRectForGlyphAtIndex:(unsigned)glyphIndex effectiveRange:(NSRangePointer)effectiveGlyphRange withoutAdditionalLayout:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSRect)lineFragmentUsedRectForGlyphAtIndex:(unsigned)glyphIndex effectiveRange:(NSRangePointer)effectiveGlyphRange;
- (NSRect)lineFragmentUsedRectForGlyphAtIndex:(unsigned)glyphIndex effectiveRange:(NSRangePointer)effectiveGlyphRange withoutAdditionalLayout:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSRect)extraLineFragmentRect;
- (NSRect)extraLineFragmentUsedRect;
- (NSTextContainer *)extraLineFragmentTextContainer;
- (NSPoint)locationForGlyphAtIndex:(unsigned)glyphIndex;
- (BOOL)notShownAttributeForGlyphAtIndex:(unsigned)glyphIndex;
- (BOOL)drawsOutsideLineFragmentForGlyphAtIndex:(unsigned)glyphIndex;
- (NSSize)attachmentSizeForGlyphAtIndex:(unsigned)glyphIndex;
- (NSRange)glyphRangeForCharacterRange:(NSRange)charRange actualCharacterRange:(NSRangePointer)actualCharRange;
- (NSRange)characterRangeForGlyphRange:(NSRange)glyphRange actualGlyphRange:(NSRangePointer)actualGlyphRange;
- (NSRange)glyphRangeForTextContainer:(NSTextContainer *)container;
- (NSRange)rangeOfNominallySpacedGlyphsContainingIndex:(unsigned)glyphIndex;
- (NSRectArray)rectArrayForCharacterRange:(NSRange)charRange withinSelectedCharacterRange:(NSRange)selCharRange inTextContainer:(NSTextContainer *)container rectCount:(unsigned *)rectCount;
- (NSRectArray)rectArrayForGlyphRange:(NSRange)glyphRange withinSelectedGlyphRange:(NSRange)selGlyphRange inTextContainer:(NSTextContainer *)container rectCount:(unsigned *)rectCount;
- (NSRect)boundingRectForGlyphRange:(NSRange)glyphRange inTextContainer:(NSTextContainer *)container;
- (NSRange)glyphRangeForBoundingRect:(NSRect)bounds inTextContainer:(NSTextContainer *)container;
- (NSRange)glyphRangeForBoundingRectWithoutAdditionalLayout:(NSRect)bounds inTextContainer:(NSTextContainer *)container;
- (unsigned)glyphIndexForPoint:(NSPoint)point inTextContainer:(NSTextContainer *)container fractionOfDistanceThroughGlyph:(float *)partialFraction;
- (unsigned)glyphIndexForPoint:(NSPoint)point inTextContainer:(NSTextContainer *)container;
- (float)fractionOfDistanceThroughGlyphForPoint:(NSPoint)point inTextContainer:(NSTextContainer *)container;
- (unsigned)characterIndexForPoint:(NSPoint)point inTextContainer:(NSTextContainer *)container fractionOfDistanceBetweenInsertionPoints:(float *)partialFraction AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (unsigned)getLineFragmentInsertionPointsForCharacterAtIndex:(unsigned)charIndex alternatePositions:(BOOL)aFlag inDisplayOrder:(BOOL)dFlag positions:(float *)positions characterIndexes:(unsigned *)charIndexes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDictionary *)temporaryAttributesAtCharacterIndex:(unsigned)charIndex effectiveRange:(NSRangePointer)effectiveCharRange;
- (void)setTemporaryAttributes:(NSDictionary *)attrs forCharacterRange:(NSRange)charRange;
- (void)addTemporaryAttributes:(NSDictionary *)attrs forCharacterRange:(NSRange)charRange;
- (void)removeTemporaryAttribute:(NSString *)attrName forCharacterRange:(NSRange)charRange;
- (void)addTemporaryAttribute:(NSString *)attrName value:(id)value forCharacterRange:(NSRange)charRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSFont *)substituteFontForFont:(NSFont *)originalFont;
- (float)defaultLineHeightForFont:(NSFont *)theFont AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (float)defaultBaselineOffsetForFont:(NSFont *)theFont AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)usesFontLeading AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setUsesFontLeading:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)rulerMarkersForTextView:(NSTextView *)view paragraphStyle:(NSParagraphStyle *)style ruler:(NSRulerView *)ruler;
- (NSView *)rulerAccessoryViewForTextView:(NSTextView *)view paragraphStyle:(NSParagraphStyle *)style ruler:(NSRulerView *)ruler enabled:(BOOL)isEnabled;
- (BOOL)layoutManagerOwnsFirstResponderInWindow:(NSWindow *)window;
- (NSTextView *)firstTextView;
- (NSTextView *)textViewForBeginningOfSelection;
- (void)drawBackgroundForGlyphRange:(NSRange)glyphsToShow atPoint:(NSPoint)origin;
- (void)drawGlyphsForGlyphRange:(NSRange)glyphsToShow atPoint:(NSPoint)origin;
- (void)showPackedGlyphs:(char *)glyphs length:(unsigned)glyphLen glyphRange:(NSRange)glyphRange atPoint:(NSPoint)point font:(NSFont *)font color:(NSColor *)color printingAdjustment:(NSSize)printingAdjustment;
- (void)showAttachmentCell:(NSCell *)cell inRect:(NSRect)rect characterIndex:(unsigned)attachmentIndex;
- (void)fillBackgroundRectArray:(NSRectArray)rectArray count:(unsigned)rectCount forCharacterRange:(NSRange)charRange color:(NSColor *)color AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)drawUnderlineForGlyphRange:(NSRange)glyphRange underlineType:(int)underlineVal baselineOffset:(float)baselineOffset lineFragmentRect:(NSRect)lineRect lineFragmentGlyphRange:(NSRange)lineGlyphRange containerOrigin:(NSPoint)containerOrigin;
- (void)underlineGlyphRange:(NSRange)glyphRange underlineType:(int)underlineVal lineFragmentRect:(NSRect)lineRect lineFragmentGlyphRange:(NSRange)lineGlyphRange containerOrigin:(NSPoint)containerOrigin;
- (void)drawStrikethroughForGlyphRange:(NSRange)glyphRange strikethroughType:(int)strikethroughVal baselineOffset:(float)baselineOffset lineFragmentRect:(NSRect)lineRect lineFragmentGlyphRange:(NSRange)lineGlyphRange containerOrigin:(NSPoint)containerOrigin AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)strikethroughGlyphRange:(NSRange)glyphRange strikethroughType:(int)strikethroughVal lineFragmentRect:(NSRect)lineRect lineFragmentGlyphRange:(NSRange)lineGlyphRange containerOrigin:(NSPoint)containerOrigin AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSRect)layoutRectForTextBlock:(NSTextBlock *)block glyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSRect)boundsRectForTextBlock:(NSTextBlock *)block glyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSRange)glyphRangeForTextBlock:(NSTextBlock *)block atIndex:(unsigned)glyphIndex AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end

/* The methods that the delegate of a layout manager can have. */
@interface NSObject (NSLayoutManagerDelegate)
- (void)layoutManagerDidInvalidateLayout:(NSLayoutManager *)sender;
- (void)layoutManager:(NSLayoutManager *)layoutManager didCompleteLayoutForTextContainer:(NSTextContainer *)textContainer atEnd:(BOOL)layoutFinishedFlag;
- (NSDictionary *)layoutManager:(NSLayoutManager *)layoutManager shouldUseTemporaryAttributes:(NSDictionary *)attrs forDrawingToScreen:(BOOL)toScreen atCharacterIndex:(unsigned)charIndex effectiveRange:(NSRangePointer)effectiveCharRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
