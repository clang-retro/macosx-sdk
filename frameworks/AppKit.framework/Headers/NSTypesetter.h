/*
 * NSTypesetter.h: the objects that put glyphs into line fragments.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <CoreFoundation/CFBase.h>
#import <AppKit/NSLayoutManager.h>
#import <AppKit/NSParagraphStyle.h>

@class NSAttributedString, NSDictionary, NSFont, NSLayoutManager, NSTextContainer;

/* The actions of a control character. */
typedef enum {
	NSTypesetterZeroAdvancementAction = (1 << 0),
	NSTypesetterWhitespaceAction = (1 << 1),
	NSTypesetterHorizontalTabAction = (1 << 2),
	NSTypesetterLineBreakAction = (1 << 3),
	NSTypesetterParagraphBreakAction = (1 << 4),
	NSTypesetterContainerBreakAction = (1 << 5)
} NSTypesetterControlCharacterAction;

/* The abstract typesetter of the text system. */
@interface NSTypesetter : NSObject {
@private
	void *_retro_NSTypesetter_reserved[2];
}
+ (id)sharedSystemTypesetter;
+ (id)sharedSystemTypesetterForBehavior:(NSTypesetterBehavior)theBehavior AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSTypesetterBehavior)defaultTypesetterBehavior AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSSize)printingAdjustmentInLayoutManager:(NSLayoutManager *)layoutMgr forNominallySpacedGlyphRange:(NSRange)nominallySpacedGlyphsRange packedGlyphs:(const unsigned char *)packedGlyphs count:(unsigned)packedGlyphsCount AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)usesFontLeading AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setUsesFontLeading:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSTypesetterBehavior)typesetterBehavior AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setTypesetterBehavior:(NSTypesetterBehavior)behavior AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)hyphenationFactor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setHyphenationFactor:(float)factor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)lineFragmentPadding AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setLineFragmentPadding:(float)padding AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSFont *)substituteFontForFont:(NSFont *)originalFont AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSArray *)textTabForGlyphLocation:(float)glyphLocation writingDirection:(NSWritingDirection)direction maxLocation:(float)maxLocation AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)bidiProcessingEnabled AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setBidiProcessingEnabled:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setAttributedString:(NSAttributedString *)attrString AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSAttributedString *)attributedString AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setParagraphGlyphRange:(NSRange)paragraphRange separatorGlyphRange:(NSRange)paragraphSeparatorRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSRange)paragraphCharacterRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSRange)paragraphGlyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSRange)paragraphSeparatorCharacterRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSRange)paragraphSeparatorGlyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (unsigned)layoutParagraphAtPoint:(NSPointPointer)lineFragmentOrigin AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)beginParagraph AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)endParagraph AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)beginLineWithGlyphAtIndex:(unsigned)glyphIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)endLineWithGlyphRange:(NSRange)lineGlyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)lineSpacingAfterGlyphAtIndex:(unsigned)glyphIndex withProposedLineFragmentRect:(NSRect)rect AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)paragraphSpacingBeforeGlyphAtIndex:(unsigned)glyphIndex withProposedLineFragmentRect:(NSRect)rect AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)paragraphSpacingAfterGlyphAtIndex:(unsigned)glyphIndex withProposedLineFragmentRect:(NSRect)rect AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)getLineFragmentRect:(NSRectPointer)lineFragmentRect usedRect:(NSRectPointer)lineFragmentUsedRect forParagraphSeparatorGlyphRange:(NSRange)paragraphSeparatorGlyphRange atProposedOrigin:(NSPoint)lineOrigin AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSDictionary *)attributesForExtraLineFragment AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSLayoutManager *)layoutManager AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSArray *)textContainers AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSTextContainer *)currentTextContainer AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSParagraphStyle *)currentParagraphStyle AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setHardInvalidation:(BOOL)flag forGlyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)layoutGlyphsInLayoutManager:(NSLayoutManager *)layoutManager startingAtGlyphIndex:(unsigned)startGlyphIndex maxNumberOfLineFragments:(unsigned)maxNumLines nextGlyphIndex:(unsigned *)nextGlyph;
- (NSRange)layoutCharactersInRange:(NSRange)characterRange forLayoutManager:(NSLayoutManager *)layoutManager maximumNumberOfLineFragments:(unsigned)maxNumLines AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)shouldBreakLineByWordBeforeCharacterAtIndex:(unsigned)charIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)shouldBreakLineByHyphenatingBeforeCharacterAtIndex:(unsigned)charIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)hyphenationFactorForGlyphAtIndex:(unsigned)glyphIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (UTF32Char)hyphenCharacterForGlyphAtIndex:(unsigned)glyphIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSRect)boundingBoxForControlGlyphAtIndex:(unsigned)glyphIndex forTextContainer:(NSTextContainer *)textContainer proposedLineFragment:(NSRect)proposedRect glyphPosition:(NSPoint)glyphPosition characterIndex:(unsigned)charIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSRange)characterRangeForGlyphRange:(NSRange)glyphRange actualGlyphRange:(NSRangePointer)actualGlyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSRange)glyphRangeForCharacterRange:(NSRange)charRange actualCharacterRange:(NSRangePointer)actualCharRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (unsigned)getGlyphsInRange:(NSRange)glyphsRange glyphs:(NSGlyph *)glyphBuffer characterIndexes:(unsigned *)charIndexBuffer glyphInscriptions:(NSGlyphInscription *)inscribeBuffer elasticBits:(BOOL *)elasticBuffer bidiLevels:(unsigned char *)bidiLevelBuffer AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)getLineFragmentRect:(NSRectPointer)lineFragmentRect usedRect:(NSRectPointer)lineFragmentUsedRect remainingRect:(NSRectPointer)remainingRect forStartingGlyphAtIndex:(unsigned)startingGlyphIndex proposedRect:(NSRect)proposedRect lineSpacing:(float)lineSpacing paragraphSpacingBefore:(float)paragraphSpacingBefore paragraphSpacingAfter:(float)paragraphSpacingAfter AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setLineFragmentRect:(NSRect)fragmentRect forGlyphRange:(NSRange)glyphRange usedRect:(NSRect)usedRect baselineOffset:(float)baselineOffset AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)substituteGlyphsInRange:(NSRange)glyphRange withGlyphs:(NSGlyph *)glyphs AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)insertGlyph:(NSGlyph)glyph atGlyphIndex:(unsigned)glyphIndex characterIndex:(unsigned)characterIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)deleteGlyphsInRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setNotShownAttribute:(BOOL)flag forGlyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setDrawsOutsideLineFragment:(BOOL)flag forGlyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setLocation:(NSPoint)location withAdvancements:(const float *)advancements forStartOfGlyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setAttachmentSize:(NSSize)attachmentSize forGlyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setBidiLevels:(const uint8_t *)levels forGlyphRange:(NSRange)glyphRange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSTypesetterControlCharacterAction)actionForControlCharacterAtIndex:(unsigned)charIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (unsigned)getGlyphsInRange:(NSRange)glyphsRange glyphs:(NSGlyph *)glyphBuffer characterIndexes:(unsigned *)charIndexBuffer glyphInscriptions:(NSGlyphInscription *)inscribeBuffer elasticBits:(BOOL *)elasticBuffer AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end
