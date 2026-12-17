/*
 * MPNowPlayingInfoLanguageOption.h: the audio and subtitle language
 * options of the media that plays now.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Player documentation.
 */
#import <MediaPlayer/MediaPlayerDefines.h>

MP_EXTERN NSString * const MPLanguageOptionCharacteristicIsMainProgramContent;
MP_EXTERN NSString * const MPLanguageOptionCharacteristicIsAuxiliaryContent;
MP_EXTERN NSString * const MPLanguageOptionCharacteristicContainsOnlyForcedSubtitles;
MP_EXTERN NSString * const MPLanguageOptionCharacteristicTranscribesSpokenDialog;
MP_EXTERN NSString * const MPLanguageOptionCharacteristicDescribesMusicAndSound;
MP_EXTERN NSString * const MPLanguageOptionCharacteristicEasyToRead;
MP_EXTERN NSString * const MPLanguageOptionCharacteristicDescribesVideo;
MP_EXTERN NSString * const MPLanguageOptionCharacteristicLanguageTranslation;
MP_EXTERN NSString * const MPLanguageOptionCharacteristicDubbedTranslation;
MP_EXTERN NSString * const MPLanguageOptionCharacteristicVoiceOverTranslation;

/* The kind of a language option. */
enum {
	MPNowPlayingInfoLanguageOptionTypeAudible = 0,
	MPNowPlayingInfoLanguageOptionTypeLegible = 1
};
typedef NSUInteger MPNowPlayingInfoLanguageOptionType;

/* One language option. */
@interface MPNowPlayingInfoLanguageOption : NSObject
- (instancetype)initWithType:(MPNowPlayingInfoLanguageOptionType)languageOptionType
		languageTag:(NSString *)languageTag
		characteristics:(NSArray *)languageOptionCharacteristics
		displayName:(NSString *)displayName identifier:(NSString *)identifier;
- (BOOL)isAutomaticLegibleLanguageOption;
- (BOOL)isAutomaticAudibleLanguageOption;
@property (readonly) MPNowPlayingInfoLanguageOptionType languageOptionType;
@property (readonly) NSString *languageTag;
@property (readonly) NSArray *languageOptionCharacteristics;
@property (readonly) NSString *displayName;
@property (readonly) NSString *identifier;
@end

/* A group of language options; the user selects one option. */
@interface MPNowPlayingInfoLanguageOptionGroup : NSObject
- (instancetype)initWithLanguageOptions:(NSArray *)languageOptions
		defaultLanguageOption:(MPNowPlayingInfoLanguageOption *)defaultLanguageOption
		allowEmptySelection:(BOOL)allowEmptySelection;
@property (readonly) NSArray *languageOptions;
@property (readonly) MPNowPlayingInfoLanguageOption *defaultLanguageOption;
@property (readonly) BOOL allowEmptySelection;
@end
