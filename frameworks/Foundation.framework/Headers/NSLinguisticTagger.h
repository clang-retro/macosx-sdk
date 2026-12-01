/*
 * NSLinguisticTagger.h: divide a string into words, sentences and
 * paragraphs, and find the language, the word class and the names of
 * each part (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSString.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class NSArray, NSOrthography;

/* The tag schemes. A tag scheme is a kind of tag that a tagger gives. */
FOUNDATION_EXPORT NSString *const NSLinguisticTagSchemeTokenType;
FOUNDATION_EXPORT NSString *const NSLinguisticTagSchemeLexicalClass;
FOUNDATION_EXPORT NSString *const NSLinguisticTagSchemeNameType;
FOUNDATION_EXPORT NSString *const NSLinguisticTagSchemeNameTypeOrLexicalClass;
FOUNDATION_EXPORT NSString *const NSLinguisticTagSchemeLemma;
FOUNDATION_EXPORT NSString *const NSLinguisticTagSchemeLanguage;
FOUNDATION_EXPORT NSString *const NSLinguisticTagSchemeScript;

/* The tags of the token type scheme. */
FOUNDATION_EXPORT NSString *const NSLinguisticTagWord;
FOUNDATION_EXPORT NSString *const NSLinguisticTagPunctuation;
FOUNDATION_EXPORT NSString *const NSLinguisticTagWhitespace;
FOUNDATION_EXPORT NSString *const NSLinguisticTagOther;

/* The tags of the lexical class scheme. */
FOUNDATION_EXPORT NSString *const NSLinguisticTagNoun;
FOUNDATION_EXPORT NSString *const NSLinguisticTagVerb;
FOUNDATION_EXPORT NSString *const NSLinguisticTagAdjective;
FOUNDATION_EXPORT NSString *const NSLinguisticTagAdverb;
FOUNDATION_EXPORT NSString *const NSLinguisticTagPronoun;
FOUNDATION_EXPORT NSString *const NSLinguisticTagDeterminer;
FOUNDATION_EXPORT NSString *const NSLinguisticTagParticle;
FOUNDATION_EXPORT NSString *const NSLinguisticTagPreposition;
FOUNDATION_EXPORT NSString *const NSLinguisticTagNumber;
FOUNDATION_EXPORT NSString *const NSLinguisticTagConjunction;
FOUNDATION_EXPORT NSString *const NSLinguisticTagInterjection;
FOUNDATION_EXPORT NSString *const NSLinguisticTagClassifier;
FOUNDATION_EXPORT NSString *const NSLinguisticTagIdiom;
FOUNDATION_EXPORT NSString *const NSLinguisticTagOtherWord;
FOUNDATION_EXPORT NSString *const NSLinguisticTagSentenceTerminator;
FOUNDATION_EXPORT NSString *const NSLinguisticTagOpenQuote;
FOUNDATION_EXPORT NSString *const NSLinguisticTagCloseQuote;
FOUNDATION_EXPORT NSString *const NSLinguisticTagOpenParenthesis;
FOUNDATION_EXPORT NSString *const NSLinguisticTagCloseParenthesis;
FOUNDATION_EXPORT NSString *const NSLinguisticTagWordJoiner;
FOUNDATION_EXPORT NSString *const NSLinguisticTagDash;
FOUNDATION_EXPORT NSString *const NSLinguisticTagOtherPunctuation;
FOUNDATION_EXPORT NSString *const NSLinguisticTagParagraphBreak;
FOUNDATION_EXPORT NSString *const NSLinguisticTagOtherWhitespace;

/* The tags of the name type scheme. */
FOUNDATION_EXPORT NSString *const NSLinguisticTagPersonalName;
FOUNDATION_EXPORT NSString *const NSLinguisticTagPlaceName;
FOUNDATION_EXPORT NSString *const NSLinguisticTagOrganizationName;

/* Options that tell a tagger which tokens to omit and how to join them. */
enum {
	NSLinguisticTaggerOmitWords = 1 << 0,
	NSLinguisticTaggerOmitPunctuation = 1 << 1,
	NSLinguisticTaggerOmitWhitespace = 1 << 2,
	NSLinguisticTaggerOmitOther = 1 << 3,
	NSLinguisticTaggerJoinNames = 1 << 4
};
typedef NSUInteger NSLinguisticTaggerOptions;

/* Divides a string into tokens and gives a tag of each scheme to each
 * token. */
@interface NSLinguisticTagger : NSObject {
@private
	NSArray *_retro_schemes;
	NSUInteger _retro_options;
	NSString *_retro_string;
	id _retro_orthographyArray;
	id _retro_tokenArray;
	void *_retro_reserved;
}
- (id)initWithTagSchemes:(NSArray *)tagSchemes options:(NSUInteger)opts;
- (NSArray *)tagSchemes;
- (void)setString:(NSString *)string;
- (NSString *)string;
+ (NSArray *)availableTagSchemesForLanguage:(NSString *)language;
- (void)setOrthography:(NSOrthography *)orthography range:(NSRange)range;
- (NSOrthography *)orthographyAtIndex:(NSUInteger)charIndex effectiveRange:(NSRangePointer)effectiveRange;
- (void)stringEditedInRange:(NSRange)newRange changeInLength:(NSInteger)delta;
#if NS_BLOCKS_AVAILABLE
- (void)enumerateTagsInRange:(NSRange)range scheme:(NSString *)tagScheme options:(NSLinguisticTaggerOptions)opts usingBlock:(void (^)(NSString *tag, NSRange tokenRange, NSRange sentenceRange, BOOL *stop))block;
#endif
- (NSRange)sentenceRangeForRange:(NSRange)range;
- (NSString *)tagAtIndex:(NSUInteger)charIndex scheme:(NSString *)tagScheme tokenRange:(NSRangePointer)tokenRange sentenceRange:(NSRangePointer)sentenceRange;
- (NSArray *)tagsInRange:(NSRange)range scheme:(NSString *)tagScheme options:(NSLinguisticTaggerOptions)opts tokenRanges:(NSArray **)tokenRanges;
- (NSArray *)possibleTagsAtIndex:(NSUInteger)charIndex scheme:(NSString *)tagScheme tokenRange:(NSRangePointer)tokenRange sentenceRange:(NSRangePointer)sentenceRange scores:(NSArray **)scores;
@end

/* Linguistic tags of the parts of a string, without a tagger object. */
@interface NSString (NSLinguisticAnalysis)
- (NSArray *)linguisticTagsInRange:(NSRange)range scheme:(NSString *)tagScheme options:(NSLinguisticTaggerOptions)opts orthography:(NSOrthography *)orthography tokenRanges:(NSArray **)tokenRanges;
#if NS_BLOCKS_AVAILABLE
- (void)enumerateLinguisticTagsInRange:(NSRange)range scheme:(NSString *)tagScheme options:(NSLinguisticTaggerOptions)opts orthography:(NSOrthography *)orthography usingBlock:(void (^)(NSString *tag, NSRange tokenRange, NSRange sentenceRange, BOOL *stop))block;
#endif
@end

#endif
