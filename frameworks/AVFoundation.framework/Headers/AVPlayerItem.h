/*
 * AVPlayerItem.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAsset.h>
#import <AVFoundation/AVAudioMix.h>
#import <AVFoundation/AVVideoComposition.h>

@class AVPlayerItemAccessLogEventInternal, AVPlayerItemAccessLogInternal, AVPlayerItemErrorLogEventInternal, AVPlayerItemErrorLogInternal, AVPlayerItemInternal;

@class AVPlayerItemAccessLog, AVPlayerItemErrorLog;

enum {
	AVPlayerItemStatusUnknown = 0,
	AVPlayerItemStatusReadyToPlay = 1,
	AVPlayerItemStatusFailed = 2
};
typedef NSInteger AVPlayerItemStatus;

AVF_EXPORT NSString *const AVPlayerItemDidPlayToEndTimeNotification;
AVF_EXPORT NSString *const AVPlayerItemFailedToPlayToEndTimeErrorKey;
AVF_EXPORT NSString *const AVPlayerItemFailedToPlayToEndTimeNotification;
AVF_EXPORT NSString *const AVPlayerItemTimeJumpedNotification;

/* The AVPlayerItem class. */
@interface AVPlayerItem : NSObject <NSCopying>

@property(readonly, nonatomic) AVAsset *asset;
@property(copy, nonatomic) AVAudioMix *audioMix;
@property(readonly, nonatomic) CMTime duration;
@property(readonly, nonatomic) NSError *error;
@property(nonatomic) CMTime forwardPlaybackEndTime;
@property(readonly, nonatomic) NSArray *loadedTimeRanges;
@property(readonly, nonatomic, getter=isPlaybackBufferEmpty) BOOL playbackBufferEmpty;
@property(readonly, nonatomic, getter=isPlaybackBufferFull) BOOL playbackBufferFull;
@property(readonly, nonatomic, getter=isPlaybackLikelyToKeepUp) BOOL playbackLikelyToKeepUp;
@property(readonly, nonatomic) CGSize presentationSize;
@property(nonatomic) CMTime reversePlaybackEndTime;
@property(readonly, nonatomic) NSArray *seekableTimeRanges;
@property(readonly, nonatomic) AVPlayerItemStatus status;
@property(readonly, nonatomic) NSArray *timedMetadata;
@property(readonly, nonatomic) NSArray *tracks;
@property(copy, nonatomic) AVVideoComposition *videoComposition;

/* Player item with asset. */
+ (AVPlayerItem *)playerItemWithAsset:(AVAsset *)asset;

/* Player item with URL. */
+ (AVPlayerItem *)playerItemWithURL:(NSURL *)URL;

/* Cancel pending seeks. */
- (void)cancelPendingSeeks;

/* Current date. */
- (NSDate *)currentDate;

/* Current time. */
- (CMTime)currentTime;

/* Initialize the receiver with asset. */
- (id)initWithAsset:(AVAsset *)asset;

/* Initialize the receiver with URL. */
- (id)initWithURL:(NSURL *)URL;

/* Seek to date. */
- (BOOL)seekToDate:(NSDate *)date;

/* Seek to time. */
- (void)seekToTime:(CMTime)time;

/* Seek to time completion handler. */
- (void)seekToTime:(CMTime)time completionHandler:(void (^)(BOOL))completionHandler;

/* Seek to time tolerance before tolerance after. */
- (void)seekToTime:(CMTime)time toleranceBefore:(CMTime)toleranceBefore toleranceAfter:(CMTime)toleranceAfter;

/* Seek to time tolerance before tolerance after completion handler. */
- (void)seekToTime:(CMTime)time toleranceBefore:(CMTime)toleranceBefore toleranceAfter:(CMTime)toleranceAfter completionHandler:(void (^)(BOOL))completionHandler;

/* Step by count. */
- (void)stepByCount:(NSInteger)count;

@end

@interface AVPlayerItem (AVPlayerItemLogging)


/* Access log. */
- (AVPlayerItemAccessLog *)accessLog;

/* Error log. */
- (AVPlayerItemErrorLog *)errorLog;

@end

/* The AVPlayerItemAccessLog class. */
@interface AVPlayerItemAccessLog : NSObject <NSCopying>
{
@private
	AVPlayerItemAccessLogInternal *_playerItemAccessLog;
}

@property(readonly, nonatomic) NSArray *events;

/* Extended log data. */
- (NSData *)extendedLogData;

/* Extended log data string encoding. */
- (NSStringEncoding)extendedLogDataStringEncoding;

@end

/* The AVPlayerItemAccessLogEvent class. */
@interface AVPlayerItemAccessLogEvent : NSObject <NSCopying>
{
@private
	AVPlayerItemAccessLogEventInternal *_playerItemAccessLogEvent;
}

@property(readonly, nonatomic) NSTimeInterval durationWatched;
@property(readonly, nonatomic) double indicatedBitrate;
@property(readonly, nonatomic) long long numberOfBytesTransferred;
@property(readonly, nonatomic) NSInteger numberOfDroppedVideoFrames;
@property(readonly, nonatomic) NSInteger numberOfSegmentsDownloaded;
@property(readonly, nonatomic) NSInteger numberOfServerAddressChanges;
@property(readonly, nonatomic) NSInteger numberOfStalls;
@property(readonly, nonatomic) double observedBitrate;
@property(readonly, nonatomic) NSString *playbackSessionID;
@property(readonly, nonatomic) NSDate *playbackStartDate;
@property(readonly, nonatomic) NSTimeInterval playbackStartOffset;
@property(readonly, nonatomic) NSTimeInterval segmentsDownloadedDuration;
@property(readonly, nonatomic) NSString *serverAddress;
@property(readonly, nonatomic) NSString *URI;

@end

/* The AVPlayerItemErrorLog class. */
@interface AVPlayerItemErrorLog : NSObject <NSCopying>
{
@private
	AVPlayerItemErrorLogInternal *_playerItemErrorLog;
}

@property(readonly, nonatomic) NSArray *events;

/* Extended log data. */
- (NSData *)extendedLogData;

/* Extended log data string encoding. */
- (NSStringEncoding)extendedLogDataStringEncoding;

@end

/* The AVPlayerItemErrorLogEvent class. */
@interface AVPlayerItemErrorLogEvent : NSObject <NSCopying>
{
@private
	AVPlayerItemErrorLogEventInternal *_playerItemErrorLogEvent;
}

@property(readonly, nonatomic) NSDate *date;
@property(readonly, nonatomic) NSString *errorComment;
@property(readonly, nonatomic) NSString *errorDomain;
@property(readonly, nonatomic) NSInteger errorStatusCode;
@property(readonly, nonatomic) NSString *playbackSessionID;
@property(readonly, nonatomic) NSString *serverAddress;
@property(readonly, nonatomic) NSString *URI;

@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
@class AVMediaSelectionGroup, AVMediaSelectionOption;

@interface AVPlayerItem (AVPlayerItemMediaSelection)
/* Select MEDIASELECTIONOPTION of MEDIASELECTIONGROUP (nil: no option). */
- (void)selectMediaOption:(AVMediaSelectionOption *)mediaSelectionOption inMediaSelectionGroup:(AVMediaSelectionGroup *)mediaSelectionGroup;
/* Return the selected option of MEDIASELECTIONGROUP. */
- (AVMediaSelectionOption *)selectedMediaOptionInMediaSelectionGroup:(AVMediaSelectionGroup *)mediaSelectionGroup;
@end
#endif
