/*
 * MPRemoteCommandEvent.h: the events that a remote command sends to
 * its handler.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Player documentation.
 */
#import <MediaPlayer/MediaPlayerDefines.h>

@class MPRemoteCommand, MPNowPlayingInfoLanguageOption;

/* The kind of a seek event. */
enum {
	MPSeekCommandEventTypeBeginSeeking = 0,
	MPSeekCommandEventTypeEndSeeking = 1
};
typedef NSUInteger MPSeekCommandEventType;

/* The repeat mode of playback. */
enum {
	MPRepeatTypeOff = 0,
	MPRepeatTypeOne = 1,
	MPRepeatTypeAll = 2
};
typedef NSInteger MPRepeatType;

/* The shuffle mode of playback. */
enum {
	MPShuffleTypeOff = 0,
	MPShuffleTypeItems = 1,
	MPShuffleTypeCollections = 2
};
typedef NSInteger MPShuffleType;

/* The persistence of a language option change. */
enum {
	MPChangeLanguageOptionSettingNone = 0,
	MPChangeLanguageOptionSettingNowPlayingItemOnly = 1,
	MPChangeLanguageOptionSettingPermanent = 2
};
typedef NSInteger MPChangeLanguageOptionSetting;

/* The base class of all command events. */
@interface MPRemoteCommandEvent : NSObject
@property (readonly) MPRemoteCommand *command;
@property (readonly) NSTimeInterval timestamp;
@end

/* An event that skips forward or back by an interval. */
@interface MPSkipIntervalCommandEvent : MPRemoteCommandEvent
@property (readonly) NSTimeInterval interval;
@end

/* An event that starts or stops a seek. */
@interface MPSeekCommandEvent : MPRemoteCommandEvent
@property (readonly) MPSeekCommandEventType type;
@end

/* An event that rates the item. */
@interface MPRatingCommandEvent : MPRemoteCommandEvent
@property (readonly) float rating;
@end

/* An event that changes the playback rate. */
@interface MPChangePlaybackRateCommandEvent : MPRemoteCommandEvent
@property (readonly) float playbackRate;
@end

/* An event that gives feedback on the item. */
@interface MPFeedbackCommandEvent : MPRemoteCommandEvent
@property (readonly, getter=isNegative) BOOL negative;
@end

/* An event that changes the language option. */
@interface MPChangeLanguageOptionCommandEvent : MPRemoteCommandEvent
@property (readonly) MPNowPlayingInfoLanguageOption *languageOption;
@property (readonly) MPChangeLanguageOptionSetting setting;
@end

/* An event that moves the playback position. */
@interface MPChangePlaybackPositionCommandEvent : MPRemoteCommandEvent
@property (readonly) NSTimeInterval positionTime;
@end

/* An event that changes the shuffle mode. */
@interface MPChangeShuffleModeCommandEvent : MPRemoteCommandEvent
@property (readonly) MPShuffleType shuffleType;
@property (readonly) BOOL preservesShuffleMode;
@end

/* An event that changes the repeat mode. */
@interface MPChangeRepeatModeCommandEvent : MPRemoteCommandEvent
@property (readonly) MPRepeatType repeatType;
@property (readonly) BOOL preservesRepeatMode;
@end
