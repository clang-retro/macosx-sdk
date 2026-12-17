/*
 * NLTagger.h: an object that tags the tokens of a text with linguistic
 * information (word class, name type, lemma, language or script).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Natural Language documentation.
 */
#import <NaturalLanguage/NLTokenizer.h>
#import <NaturalLanguage/NLTagScheme.h>

@class NLModel;

/* The tokens that the tagger skips or joins. */
enum {
	NLTaggerOmitWords = 1 << 0,
	NLTaggerOmitPunctuation = 1 << 1,
	NLTaggerOmitWhitespace = 1 << 2,
	NLTaggerOmitOther = 1 << 3,
	NLTaggerJoinNames = 1 << 4,
	NLTaggerJoinContractions = 1 << 5
};
typedef NSUInteger NLTaggerOptions;

@interface NLTagger : NSObject

- (instancetype)initWithTagSchemes:(NSArray *)tagSchemes;
+ (NSArray *)availableTagSchemesForUnit:(NLTokenUnit)unit language:(NLLanguage)language;

- (NSRange)tokenRangeAtIndex:(NSUInteger)characterIndex unit:(NLTokenUnit)unit;
- (void)enumerateTagsInRange:(NSRange)range unit:(NLTokenUnit)unit scheme:(NLTagScheme)scheme
		options:(NLTaggerOptions)options
		usingBlock:(void (^)(NLTag tag, NSRange tokenRange, BOOL *stop))block;
- (NLTag)tagAtIndex:(NSUInteger)characterIndex unit:(NLTokenUnit)unit
		scheme:(NLTagScheme)scheme tokenRange:(NSRangePointer)tokenRange;
- (NSArray *)tagsInRange:(NSRange)range unit:(NLTokenUnit)unit scheme:(NLTagScheme)scheme
		options:(NLTaggerOptions)options tokenRanges:(NSArray **)tokenRanges;
- (void)setLanguage:(NLLanguage)language range:(NSRange)range;
- (void)setOrthography:(NSOrthography *)orthography range:(NSRange)range;
- (void)setModels:(NSArray *)models forTagScheme:(NLTagScheme)tagScheme;
- (NSArray *)modelsForTagScheme:(NLTagScheme)tagScheme;

@property (nonatomic, readonly, copy) NSArray *tagSchemes;
@property (nonatomic, retain) NSString *string;
@property (nonatomic, readonly, copy) NLLanguage dominantLanguage;

@end
