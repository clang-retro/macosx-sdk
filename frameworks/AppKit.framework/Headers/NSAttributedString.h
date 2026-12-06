/*
 * NSAttributedString.h: the text attributes of AppKit and the AppKit
 * methods of attributed strings.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSAttributedString.h>
#import <AppKit/NSFontManager.h>
#import <AppKit/NSText.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSData, NSDictionary, NSError, NSFileWrapper, NSString, NSTextBlock, NSTextList, NSTextTable, NSURL;

/* The names of the standard attributes of text. */
APPKIT_EXTERN NSString *NSFontAttributeName;
APPKIT_EXTERN NSString *NSParagraphStyleAttributeName;
APPKIT_EXTERN NSString *NSForegroundColorAttributeName;
APPKIT_EXTERN NSString *NSUnderlineStyleAttributeName;
APPKIT_EXTERN NSString *NSSuperscriptAttributeName;
APPKIT_EXTERN NSString *NSBackgroundColorAttributeName;
APPKIT_EXTERN NSString *NSAttachmentAttributeName;
APPKIT_EXTERN NSString *NSLigatureAttributeName;
APPKIT_EXTERN NSString *NSBaselineOffsetAttributeName;
APPKIT_EXTERN NSString *NSKernAttributeName;
APPKIT_EXTERN NSString *NSLinkAttributeName;
APPKIT_EXTERN NSString *NSStrokeWidthAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSStrokeColorAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSUnderlineColorAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSStrikethroughStyleAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSStrikethroughColorAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSShadowAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSObliquenessAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSExpansionAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSCursorAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSToolTipAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSCharacterShapeAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSGlyphInfoAttributeName AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSMarkedClauseSegmentAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The spelling and grammar marks of a range of text (10.5 and later). */
APPKIT_EXTERN NSString *NSSpellingStateAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
enum {
	NSSpellingStateSpellingFlag = (1 << 0),
	NSSpellingStateGrammarFlag = (1 << 1)
};
#endif

/* The styles of underlines and strikethroughs. */
enum {
	NSUnderlineStyleNone = 0x00,
	NSUnderlineStyleSingle = 0x01,
	NSUnderlineStyleThick = 0x02,
	NSUnderlineStyleDouble = 0x09
};

/* The patterns of underlines and strikethroughs. */
enum {
	NSUnderlinePatternSolid = 0x0000,
	NSUnderlinePatternDot = 0x0100,
	NSUnderlinePatternDash = 0x0200,
	NSUnderlinePatternDashDot = 0x0300,
	NSUnderlinePatternDashDotDot = 0x0400
};

/* Underline only the words, not the spaces. */
APPKIT_EXTERN unsigned NSUnderlineByWordMask;

/* The old underline values of 10.0 to 10.2. */
enum {
	NSNoUnderlineStyle = 0,
	NSSingleUnderlineStyle = 1
};
APPKIT_EXTERN unsigned NSUnderlineStrikethroughMask;

/* The keys of the document attributes of RTF, HTML and other formats. */
APPKIT_EXTERN NSString *NSPlainTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSRTFTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSRTFDTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSMacSimpleTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSHTMLTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSDocFormatTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSWordMLTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSWebArchiveTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSOfficeOpenXMLTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSOpenDocumentTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSDocumentTypeDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSCharacterEncodingDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSPaperSizeDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSLeftMarginDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSRightMarginDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSTopMarginDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSBottomMarginDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSViewSizeDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSViewZoomDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSViewModeDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSReadOnlyDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSBackgroundColorDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSHyphenationFactorDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSDefaultTabIntervalDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSCharacterEncodingDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSBaseURLDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSDefaultAttributesDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSTimeoutDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSWebPreferencesDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSWebResourceLoadDelegateDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSTextSizeMultiplierDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSTitleDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSCompanyDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSAuthorDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSCopyrightDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSSubjectDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSCommentDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSKeywordsDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSEditorDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSCreationTimeDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSModificationTimeDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSExcludedElementsDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSTextEncodingNameDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSPrefixSpacesDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSManagerDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSTextEncodingNameDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The AppKit methods to read the attributes of an attributed string. */
@interface NSAttributedString (NSAttributedStringKitAdditions)
- (NSDictionary *)fontAttributesInRange:(NSRange)range;
- (NSDictionary *)rulerAttributesInRange:(NSRange)range;
- (BOOL)containsAttachments;
- (unsigned)lineBreakBeforeIndex:(unsigned)location withinRange:(NSRange)aRange;
- (unsigned)lineBreakByHyphenatingBeforeIndex:(unsigned)location withinRange:(NSRange)aRange AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSRange)doubleClickAtIndex:(unsigned)location;
- (unsigned)nextWordFromIndex:(unsigned)location forward:(BOOL)isForward;
- (NSURL *)URLAtIndex:(unsigned)location effectiveRange:(NSRangePointer)effectiveRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSRange)rangeOfTextBlock:(NSTextBlock *)block atIndex:(unsigned)location AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSRange)rangeOfTextTable:(NSTextTable *)table atIndex:(unsigned)location AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSRange)rangeOfTextList:(NSTextList *)list atIndex:(unsigned)location AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (int)itemNumberInTextList:(NSTextList *)list atIndex:(unsigned)location AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)initWithURL:(NSURL *)url options:(NSDictionary *)options documentAttributes:(NSDictionary **)dict error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)initWithData:(NSData *)data options:(NSDictionary *)options documentAttributes:(NSDictionary **)dict error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)initWithPath:(NSString *)path documentAttributes:(NSDictionary **)dict;
- (id)initWithURL:(NSURL *)url documentAttributes:(NSDictionary **)dict;
- (id)initWithRTF:(NSData *)data documentAttributes:(NSDictionary **)dict;
- (id)initWithRTFD:(NSData *)data documentAttributes:(NSDictionary **)dict;
- (id)initWithHTML:(NSData *)data documentAttributes:(NSDictionary **)dict;
- (id)initWithHTML:(NSData *)data baseURL:(NSURL *)base documentAttributes:(NSDictionary **)dict;
- (id)initWithDocFormat:(NSData *)data documentAttributes:(NSDictionary **)dict;
- (id)initWithHTML:(NSData *)data options:(NSDictionary *)options documentAttributes:(NSDictionary **)dict;
- (id)initWithRTFDFileWrapper:(NSFileWrapper *)wrapper documentAttributes:(NSDictionary **)dict;
- (NSData *)dataFromRange:(NSRange)range documentAttributes:(NSDictionary *)dict error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFileWrapper *)fileWrapperFromRange:(NSRange)range documentAttributes:(NSDictionary *)dict error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSData *)RTFFromRange:(NSRange)range documentAttributes:(NSDictionary *)dict;
- (NSData *)RTFDFromRange:(NSRange)range documentAttributes:(NSDictionary *)dict;
- (NSFileWrapper *)RTFDFileWrapperFromRange:(NSRange)range documentAttributes:(NSDictionary *)dict;
- (NSData *)docFormatFromRange:(NSRange)range documentAttributes:(NSDictionary *)dict;
@end

/* The file types and pasteboard types that attributed strings can
   read. */
@interface NSAttributedString (NSAttributedStringKitAdditions2)
+ (NSArray *)textTypes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSArray *)textUnfilteredTypes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSArray *)textFileTypes;
+ (NSArray *)textPasteboardTypes;
+ (NSArray *)textUnfilteredFileTypes;
+ (NSArray *)textUnfilteredPasteboardTypes;
@end

/* The AppKit methods to change the attributes of an attributed
   string. */
@interface NSMutableAttributedString (NSMutableAttributedStringKitAdditions)
- (BOOL)readFromURL:(NSURL *)url options:(NSDictionary *)opts documentAttributes:(NSDictionary **)dict error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)readFromData:(NSData *)data options:(NSDictionary *)opts documentAttributes:(NSDictionary **)dict error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)readFromURL:(NSURL *)url options:(NSDictionary *)options documentAttributes:(NSDictionary **)dict;
- (BOOL)readFromData:(NSData *)data options:(NSDictionary *)options documentAttributes:(NSDictionary **)dict;
- (void)superscriptRange:(NSRange)range;
- (void)subscriptRange:(NSRange)range;
- (void)unscriptRange:(NSRange)range;
- (void)applyFontTraits:(NSFontTraitMask)traitMask range:(NSRange)range;
- (void)setAlignment:(NSTextAlignment)alignment range:(NSRange)range;
- (void)setBaseWritingDirection:(NSWritingDirection)writingDirection range:(NSRange)range AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)fixAttributesInRange:(NSRange)range;
- (void)fixFontAttributeInRange:(NSRange)range;
- (void)fixParagraphStyleAttributeInRange:(NSRange)range;
- (void)fixAttachmentAttributeInRange:(NSRange)range;
@end

/* More document attributes and the document type option (10.4). */
APPKIT_EXTERN NSString *NSCocoaVersionDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSConvertedDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSDocumentTypeDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The writing direction attribute: an array of NSNumber (10.6). */
APPKIT_EXTERN NSString *const NSWritingDirectionAttributeName AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The document attributes and options of 10.6. */
APPKIT_EXTERN NSString *const NSCategoryDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSFileTypeDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSFileTypeDocumentOption AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The vertical glyph form attribute: an NSNumber (10.7). */
APPKIT_EXTERN NSString *const NSVerticalGlyphFormAttributeName AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The text layout sections document attribute and the keys of one section (10.7). */
APPKIT_EXTERN NSString *const NSTextLayoutSectionsAttribute AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSTextLayoutSectionOrientation AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSTextLayoutSectionRange AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* The alternatives of a text range, an NSTextAlternatives object (10.8 and later). */
APPKIT_EXTERN NSString *const NSTextAlternativesAttributeName AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* Use screen fonts to show the document, an NSNumber (10.8 and later). */
APPKIT_EXTERN NSString *const NSUsesScreenFontsDocumentAttribute AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif
