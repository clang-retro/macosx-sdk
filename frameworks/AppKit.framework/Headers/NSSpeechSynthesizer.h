/*
 * NSSpeechSynthesizer.h: speak text with the voices of the system
 * (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
@class NSArray, NSDictionary, NSError, NSString, NSURL;

/* The keys of the dictionary of +attributesForVoice:. */
APPKIT_EXTERN NSString *const NSVoiceIdentifier AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceAge AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceGender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceDemoText AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceLanguage AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceLocaleIdentifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceSupportedCharacters AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceIndividuallySpokenCharacters AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The values of NSVoiceGender. */
APPKIT_EXTERN NSString *const NSVoiceGenderNeuter AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceGenderMale AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *const NSVoiceGenderFemale AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Where speech stops or pauses. */
enum {
	NSSpeechImmediateBoundary = 0,
	NSSpeechWordBoundary,
	NSSpeechSentenceBoundary
};
typedef NSUInteger NSSpeechBoundary;

/* The properties of -objectForProperty:error: and
   -setObject:forProperty:error:. */
APPKIT_EXTERN NSString *const NSSpeechStatusProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechErrorsProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechInputModeProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechCharacterModeProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechNumberModeProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechRateProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechPitchBaseProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechPitchModProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechVolumeProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechSynthesizerInfoProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechRecentSyncProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechPhonemeSymbolsProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechCurrentVoiceProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechCommandDelimiterProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechResetProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechOutputToFileURLProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The values of NSSpeechInputModeProperty and NSSpeechCharacterModeProperty. */
APPKIT_EXTERN NSString *const NSSpeechModeText AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechModePhoneme AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechModeNormal AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechModeLiteral AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the dictionary of NSSpeechStatusProperty. */
APPKIT_EXTERN NSString *const NSSpeechStatusOutputBusy AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechStatusOutputPaused AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechStatusNumberOfCharactersLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechStatusPhonemeCode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the dictionary of NSSpeechErrorsProperty. */
APPKIT_EXTERN NSString *const NSSpeechErrorCount AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechErrorOldestCode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechErrorOldestCharacterOffset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechErrorNewestCode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechErrorNewestCharacterOffset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the dictionary of NSSpeechSynthesizerInfoProperty. */
APPKIT_EXTERN NSString *const NSSpeechSynthesizerInfoIdentifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechSynthesizerInfoVersion AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the dictionaries of NSSpeechPhonemeSymbolsProperty. */
APPKIT_EXTERN NSString *const NSSpeechPhonemeInfoOpcode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechPhonemeInfoSymbol AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechPhonemeInfoExample AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechPhonemeInfoHiliteStart AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechPhonemeInfoHiliteEnd AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of NSSpeechCommandDelimiterProperty. */
APPKIT_EXTERN NSString *const NSSpeechCommandPrefix AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechCommandSuffix AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of a dictionary of -addSpeechDictionary:. */
APPKIT_EXTERN NSString *const NSSpeechDictionaryLocaleIdentifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechDictionaryModificationDate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechDictionaryPronunciations AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechDictionaryAbbreviations AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechDictionaryEntrySpelling AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSSpeechDictionaryEntryPhonemes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Speaks text with a voice. */
@interface NSSpeechSynthesizer : NSObject {
@private
	void *_retro_NSSpeechSynthesizer_reserved[1];
}
- (id)initWithVoice:(NSString *)voice;
- (BOOL)startSpeakingString:(NSString *)string;
- (BOOL)startSpeakingString:(NSString *)string toURL:(NSURL *)url;
- (BOOL)isSpeaking;
- (void)stopSpeaking;
- (NSString *)voice;
- (BOOL)setVoice:(NSString *)voice;
- (BOOL)usesFeedbackWindow;
- (void)setUsesFeedbackWindow:(BOOL)flag;
- (id)delegate;
- (void)setDelegate:(id)delegate;
+ (BOOL)isAnyApplicationSpeaking;
+ (NSString *)defaultVoice;
+ (NSArray *)availableVoices;
+ (NSDictionary *)attributesForVoice:(NSString *)voice;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (float)rate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setRate:(float)rate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (float)volume AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setVolume:(float)volume AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)stopSpeakingAtBoundary:(NSSpeechBoundary)boundary AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)pauseSpeakingAtBoundary:(NSSpeechBoundary)boundary AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)continueSpeaking AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)addSpeechDictionary:(NSDictionary *)speechDictionary AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)phonemesFromText:(NSString *)text AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)objectForProperty:(NSString *)property error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)setObject:(id)object forProperty:(NSString *)property error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* The messages that the delegate of a speech synthesizer can get. */
@interface NSObject (NSSpeechSynthesizerDelegate)
- (void)speechSynthesizer:(NSSpeechSynthesizer *)sender didFinishSpeaking:(BOOL)finishedSpeaking;
- (void)speechSynthesizer:(NSSpeechSynthesizer *)sender willSpeakWord:(NSRange)characterRange ofString:(NSString *)string;
- (void)speechSynthesizer:(NSSpeechSynthesizer *)sender willSpeakPhoneme:(short)phonemeOpcode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)speechSynthesizer:(NSSpeechSynthesizer *)sender didEncounterErrorAtIndex:(NSUInteger)characterIndex ofString:(NSString *)string message:(NSString *)message AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)speechSynthesizer:(NSSpeechSynthesizer *)sender didEncounterSyncMessage:(NSString *)message AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
#endif
