/*
 * NSOrthography.h: the scripts and the languages of a text (10.6 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

@class NSArray, NSString, NSDictionary;

/* The scripts of a text, and the languages of each script. The scripts
 * and the languages are ISO 15924 and BCP 47 tags. */
@interface NSOrthography : NSObject <NSCopying, NSCoding>
@property (readonly) NSString *dominantScript;
@property (readonly) NSDictionary *languageMap;
- (id)initWithDominantScript:(NSString *)script languageMap:(NSDictionary *)map;
@end

@interface NSOrthography (NSOrthographyExtended)
- (NSArray *)languagesForScript:(NSString *)script;
- (NSString *)dominantLanguageForScript:(NSString *)script;
@property (readonly) NSString *dominantLanguage;
@property (readonly) NSArray *allScripts;
@property (readonly) NSArray *allLanguages;
@end

@interface NSOrthography (NSOrthographyCreation)
+ (id)orthographyWithDominantScript:(NSString *)script languageMap:(NSDictionary *)map;
@end

#endif
