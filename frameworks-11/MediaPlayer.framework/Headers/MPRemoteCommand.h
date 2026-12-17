/*
 * MPRemoteCommand.h: a command that an external control, such as a
 * media key or the Touch Bar, sends to the app.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Player documentation.
 */
#import <MediaPlayer/MediaPlayerDefines.h>
#import <MediaPlayer/MPRemoteCommandEvent.h>

/* The result that a command handler gives. */
enum {
	MPRemoteCommandHandlerStatusSuccess = 0,
	MPRemoteCommandHandlerStatusNoSuchContent = 100,
	MPRemoteCommandHandlerStatusNoActionableNowPlayingItem = 110,
	MPRemoteCommandHandlerStatusDeviceNotFound = 120,
	MPRemoteCommandHandlerStatusCommandFailed = 200
};
typedef NSInteger MPRemoteCommandHandlerStatus;

/* One remote command. */
@interface MPRemoteCommand : NSObject
@property (getter=isEnabled) BOOL enabled;
- (void)addTarget:(id)target action:(SEL)action;
- (void)removeTarget:(id)target action:(SEL)action;
- (void)removeTarget:(id)target;
- (id)addTargetWithHandler:(MPRemoteCommandHandlerStatus (^)(MPRemoteCommandEvent *event))handler;
@end

/* A command that skips by a set of intervals. */
@interface MPSkipIntervalCommand : MPRemoteCommand
@property (copy) NSArray *preferredIntervals;
@end

/* A command that gives feedback on the item. */
@interface MPFeedbackCommand : MPRemoteCommand
@property (getter=isActive) BOOL active;
@property (copy) NSString *localizedTitle;
@property (copy) NSString *localizedShortTitle;
@end

/* A command that rates the item. */
@interface MPRatingCommand : MPRemoteCommand
@property float minimumRating;
@property float maximumRating;
@end

/* A command that changes the playback rate. */
@interface MPChangePlaybackRateCommand : MPRemoteCommand
@property (copy) NSArray *supportedPlaybackRates;
@end

/* A command that moves the playback position. */
@interface MPChangePlaybackPositionCommand : MPRemoteCommand
@end

/* A command that changes the shuffle mode. */
@interface MPChangeShuffleModeCommand : MPRemoteCommand
@property MPShuffleType currentShuffleType;
@end

/* A command that changes the repeat mode. */
@interface MPChangeRepeatModeCommand : MPRemoteCommand
@property MPRepeatType currentRepeatType;
@end
