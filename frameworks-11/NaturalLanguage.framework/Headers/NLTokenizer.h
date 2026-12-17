/*
 * NLTokenizer.h: an object that splits a text in words, sentences or
 * paragraphs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Natural Language documentation.
 */
#import <NaturalLanguage/NLLanguage.h>

/* The size of the tokens. */
enum {
	NLTokenUnitWord = 0,
	NLTokenUnitSentence = 1,
	NLTokenUnitParagraph = 2,
	NLTokenUnitDocument = 3
};
typedef NSInteger NLTokenUnit;

/* The properties of a token. */
enum {
	NLTokenizerAttributeNumeric = 1 << 0,
	NLTokenizerAttributeSymbolic = 1 << 1,
	NLTokenizerAttributeEmoji = 1 << 2
};
typedef NSUInteger NLTokenizerAttributes;

@interface NLTokenizer : NSObject

- (instancetype)initWithUnit:(NLTokenUnit)unit;
- (void)setLanguage:(NLLanguage)language;
- (NSRange)tokenRangeAtIndex:(NSUInteger)characterIndex;
- (NSArray *)tokensForRange:(NSRange)range;
- (void)enumerateTokensInRange:(NSRange)range
		usingBlock:(void (^)(NSRange tokenRange, NLTokenizerAttributes flags, BOOL *stop))block;

@property (nonatomic, readonly) NLTokenUnit unit;
@property (nonatomic, retain) NSString *string;

@end
