/*
 * MPNowPlayingInfoCenter.h: the information about the media that the
 * app plays now (macOS 10.12.2 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Player documentation.
 */
#import <MediaPlayer/MediaPlayerDefines.h>

/* The playback state of the app. */
enum {
	MPNowPlayingPlaybackStateUnknown = 0,
	MPNowPlayingPlaybackStatePlaying = 1,
	MPNowPlayingPlaybackStatePaused = 2,
	MPNowPlayingPlaybackStateStopped = 3,
	MPNowPlayingPlaybackStateInterrupted = 4
};
typedef NSUInteger MPNowPlayingPlaybackState;

/* The kind of media that plays now. */
enum {
	MPNowPlayingInfoMediaTypeNone = 0,
	MPNowPlayingInfoMediaTypeAudio = 1,
	MPNowPlayingInfoMediaTypeVideo = 2
};
typedef NSUInteger MPNowPlayingInfoMediaType;

MP_EXTERN NSString * const MPNowPlayingInfoPropertyElapsedPlaybackTime;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyPlaybackRate;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyDefaultPlaybackRate;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyPlaybackQueueIndex;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyPlaybackQueueCount;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyChapterNumber;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyChapterCount;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyIsLiveStream;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyAvailableLanguageOptions;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyCurrentLanguageOptions;
MP_EXTERN NSString * const MPNowPlayingInfoCollectionIdentifier;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyExternalContentIdentifier;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyExternalUserProfileIdentifier;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyServiceIdentifier;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyPlaybackProgress;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyMediaType;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyAssetURL;
MP_EXTERN NSString * const MPNowPlayingInfoPropertyCurrentPlaybackDate;

/* The shared object that keeps the now-playing information. */
@interface MPNowPlayingInfoCenter : NSObject
+ (MPNowPlayingInfoCenter *)defaultCenter;
@property (copy) NSDictionary *nowPlayingInfo;
@property MPNowPlayingPlaybackState playbackState;
@end
