/*
 * NSSpellServer.h: the server side of a spelling checker.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>
#import <Foundation/NSTextCheckingResult.h>

@class NSArray, NSString, NSDictionary, NSOrthography;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSSpellServerDelegate;
#endif

/* A spelling server: it registers languages and sends the requests of
   the clients to its delegate. */
@interface NSSpellServer : NSObject {
@private
	id _retro_delegate;
	NSInteger _retro_caseSensitive;
	id _retro_spellServerConnection;
	id _retro_dictionaries;
	NSArray *_retro_learnedDictionaries;
	struct {
		unsigned int delegateLearnsWords:1;
		unsigned int delegateForgetsWords:1;
		unsigned int busy:1;
		unsigned int _reserved:29;
	} _retro_ssFlags;
	id _retro_checker;
	void *_retro_reserved;
}
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (void)setDelegate:(id <NSSpellServerDelegate>)anObject;
- (id <NSSpellServerDelegate>)delegate;
#else
- (void)setDelegate:(id)anObject;
- (id)delegate;
#endif
- (BOOL)registerLanguage:(NSString *)language byVendor:(NSString *)vendor;
- (BOOL)isWordInUserDictionaries:(NSString *)word caseSensitive:(BOOL)flag;
- (void)run;
@end

/* The methods that the delegate of a spelling server can have. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSSpellServerDelegate <NSObject>
@optional
#else
@interface NSObject (NSSpellServerDelegate)
#endif
- (NSRange)spellServer:(NSSpellServer *)sender findMisspelledWordInString:(NSString *)stringToCheck language:(NSString *)language wordCount:(NSInteger *)wordCount countOnly:(BOOL)countOnly;
- (NSArray *)spellServer:(NSSpellServer *)sender suggestGuessesForWord:(NSString *)word inLanguage:(NSString *)language;
- (void)spellServer:(NSSpellServer *)sender didLearnWord:(NSString *)word inLanguage:(NSString *)language;
- (void)spellServer:(NSSpellServer *)sender didForgetWord:(NSString *)word inLanguage:(NSString *)language;
- (NSArray *)spellServer:(NSSpellServer *)sender suggestCompletionsForPartialWordRange:(NSRange)range inString:(NSString *)string language:(NSString *)language AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSRange)spellServer:(NSSpellServer *)sender checkGrammarInString:(NSString *)stringToCheck language:(NSString *)language details:(NSArray **)details;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSArray *)spellServer:(NSSpellServer *)sender checkString:(NSString *)stringToCheck offset:(NSUInteger)offset types:(NSTextCheckingTypes)types options:(NSDictionary *)opts orthography:(NSOrthography *)orthography wordCount:(NSInteger *)wordCount;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)spellServer:(NSSpellServer *)sender recordResponse:(NSUInteger)response toCorrection:(NSString *)correction forWord:(NSString *)word language:(NSString *)language;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The keys of the dictionaries that give the grammar errors of a
   sentence (10.5 and later). */
FOUNDATION_EXPORT NSString * const NSGrammarRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
FOUNDATION_EXPORT NSString * const NSGrammarUserDescription AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
FOUNDATION_EXPORT NSString * const NSGrammarCorrections AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The grammar method of the delegate of a spelling server (10.5 and
   later). */
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
@interface NSObject (NSSpellServerGrammarDelegate)
- (NSRange)spellServer:(NSSpellServer *)sender checkGrammarInString:(NSString *)stringToCheck language:(NSString *)language details:(NSArray **)details AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
#endif
#endif
