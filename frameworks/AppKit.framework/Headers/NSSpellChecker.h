/*
 * NSSpellChecker.h: the shared spelling checker of the application.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>
#import <AvailabilityMacros.h>

@class NSArray, NSString, NSPanel, NSView;

/* The interface to the spelling service and the spelling panel. */
@interface NSSpellChecker : NSObject {
@private
	void *_retro_NSSpellChecker_reserved[25];
}
+ (NSSpellChecker *)sharedSpellChecker;
+ (BOOL)sharedSpellCheckerExists;
+ (int)uniqueSpellDocumentTag;
- (NSRange)checkSpellingOfString:(NSString *)stringToCheck startingAt:(int)startingOffset;
- (NSRange)checkSpellingOfString:(NSString *)stringToCheck startingAt:(int)startingOffset language:(NSString *)language wrap:(BOOL)wrapFlag inSpellDocumentWithTag:(int)tag wordCount:(int *)wordCount;
- (int)countWordsInString:(NSString *)stringToCount language:(NSString *)language;
- (NSPanel *)spellingPanel;
- (NSView *)accessoryView;
- (void)setAccessoryView:(NSView *)aView;
- (void)updateSpellingPanelWithMisspelledWord:(NSString *)word;
- (void)ignoreWord:(NSString *)wordToIgnore inSpellDocumentWithTag:(int)tag;
- (NSArray *)ignoredWordsInSpellDocumentWithTag:(int)tag;
- (void)setIgnoredWords:(NSArray *)words inSpellDocumentWithTag:(int)tag;
- (void)closeSpellDocumentWithTag:(int)tag;
- (NSString *)language;
- (BOOL)setLanguage:(NSString *)language;
- (NSArray *)guessesForWord:(NSString *)word;
- (NSRange)checkGrammarOfString:(NSString *)stringToCheck startingAt:(int)startingOffset language:(NSString *)language wrap:(BOOL)wrapFlag inSpellDocumentWithTag:(int)tag details:(NSArray **)details AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)completionsForPartialWordRange:(NSRange)range inString:(NSString *)string language:(NSString *)language inSpellDocumentWithTag:(int)tag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)hasLearnedWord:(NSString *)word AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)unlearnWord:(NSString *)word AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)learnWord:(NSString *)word AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)availableLanguages AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)forgetWord:(NSString *)word DEPRECATED_IN_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
