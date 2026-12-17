/*
 * MPRemoteCommandCenter.h: the shared object that holds all remote
 * commands (macOS 10.12.2 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Player documentation.
 */
#import <MediaPlayer/MPRemoteCommand.h>

/* The shared set of remote commands. */
@interface MPRemoteCommandCenter : NSObject
@property (readonly) MPRemoteCommand *pauseCommand;
@property (readonly) MPRemoteCommand *playCommand;
@property (readonly) MPRemoteCommand *stopCommand;
@property (readonly) MPRemoteCommand *togglePlayPauseCommand;
@property (readonly) MPRemoteCommand *enableLanguageOptionCommand;
@property (readonly) MPRemoteCommand *disableLanguageOptionCommand;
@property (readonly) MPChangePlaybackRateCommand *changePlaybackRateCommand;
@property (readonly) MPChangeRepeatModeCommand *changeRepeatModeCommand;
@property (readonly) MPChangeShuffleModeCommand *changeShuffleModeCommand;
@property (readonly) MPRemoteCommand *nextTrackCommand;
@property (readonly) MPRemoteCommand *previousTrackCommand;
@property (readonly) MPSkipIntervalCommand *skipForwardCommand;
@property (readonly) MPSkipIntervalCommand *skipBackwardCommand;
@property (readonly) MPRemoteCommand *seekForwardCommand;
@property (readonly) MPRemoteCommand *seekBackwardCommand;
@property (readonly) MPChangePlaybackPositionCommand *changePlaybackPositionCommand;
@property (readonly) MPRatingCommand *ratingCommand;
@property (readonly) MPFeedbackCommand *likeCommand;
@property (readonly) MPFeedbackCommand *dislikeCommand;
@property (readonly) MPFeedbackCommand *bookmarkCommand;
+ (MPRemoteCommandCenter *)sharedCommandCenter;
@end
