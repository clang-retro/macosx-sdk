/*
 * NLLanguageRecognizer.h: an object that finds the dominant language of
 * a text.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Natural Language documentation.
 */
#import <NaturalLanguage/NLLanguage.h>

@interface NLLanguageRecognizer : NSObject

/* Find the dominant language of STRING in one step. */
+ (NLLanguage)dominantLanguageForString:(NSString *)string;

- (instancetype)init;
- (void)processString:(NSString *)string;
- (NSDictionary *)languageHypothesesWithMaximum:(NSUInteger)maxHypotheses;
- (void)reset;

@property (nonatomic, readonly, copy) NLLanguage dominantLanguage;
@property (nonatomic, copy) NSDictionary *languageHints;
@property (nonatomic, copy) NSArray *languageConstraints;

@end
