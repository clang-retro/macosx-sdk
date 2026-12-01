/*
 * AVPlayer.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVPlayerItem.h>

@class AVPlayerInternal, AVQueuePlayerInternal;

enum {
	AVPlayerActionAtItemEndAdvance = 0,
	AVPlayerActionAtItemEndPause = 1,
	AVPlayerActionAtItemEndNone = 2
};
typedef NSInteger AVPlayerActionAtItemEnd;

enum {
	AVPlayerStatusUnknown = 0,
	AVPlayerStatusReadyToPlay = 1,
	AVPlayerStatusFailed = 2
};
typedef NSInteger AVPlayerStatus;

/* The AVPlayer class. */
@interface AVPlayer : NSObject

@property(nonatomic) AVPlayerActionAtItemEnd actionAtItemEnd;
@property(nonatomic, getter=isClosedCaptionDisplayEnabled) BOOL closedCaptionDisplayEnabled;
@property(readonly, nonatomic) AVPlayerItem *currentItem;
@property(readonly, nonatomic) NSError *error;
@property(nonatomic, getter=isMuted) BOOL muted;
@property(readonly, nonatomic) AVPlayerStatus status;
@property(nonatomic) float volume;

/* Make a new player with player item. */
+ (id)playerWithPlayerItem:(AVPlayerItem *)playerItem;

/* Make a new player with URL. */
+ (id)playerWithURL:(NSURL *)URL;

/* Current time. */
- (CMTime)currentTime;

/* Initialize the receiver with player item. */
- (id)initWithPlayerItem:(AVPlayerItem *)playerItem;

/* Initialize the receiver with URL. */
- (id)initWithURL:(NSURL *)URL;

/* Replace current item with player item. */
- (void)replaceCurrentItemWithPlayerItem:(AVPlayerItem *)playerItem;

/* Seek to time. */
- (void)seekToTime:(CMTime)time;

/* Seek to time completion handler. */
- (void)seekToTime:(CMTime)time completionHandler:(void (^)(BOOL))completionHandler;

/* Seek to time tolerance before tolerance after. */
- (void)seekToTime:(CMTime)time toleranceBefore:(CMTime)toleranceBefore toleranceAfter:(CMTime)toleranceAfter;

/* Seek to time tolerance before tolerance after completion handler. */
- (void)seekToTime:(CMTime)time toleranceBefore:(CMTime)toleranceBefore toleranceAfter:(CMTime)toleranceAfter completionHandler:(void (^)(BOOL))completionHandler;

@end

@interface AVPlayer (AVPlayerPlaybackControl)

@property(nonatomic) float rate;

/* Pause. */
- (void)pause;

/* Play. */
- (void)play;

@end

@interface AVPlayer (AVPlayerTimeObservation)


/* Add boundary time observer for times queue using block. */
- (id)addBoundaryTimeObserverForTimes:(NSArray *)times queue:(dispatch_queue_t)queue usingBlock:(void (^)(void))usingBlock;

/* Add periodic time observer for interval queue using block. */
- (id)addPeriodicTimeObserverForInterval:(CMTime)interval queue:(dispatch_queue_t)queue usingBlock:(void (^)(CMTime))usingBlock;

/* Remove time observer. */
- (void)removeTimeObserver:(id)timeObserver;

@end

/* The AVQueuePlayer class. */
@interface AVQueuePlayer : AVPlayer
{
@private
	AVQueuePlayerInternal *_queuePlayer;
}


/* Queue player with items. */
+ (id)queuePlayerWithItems:(NSArray *)items;

/* Advance to next item. */
- (void)advanceToNextItem;

/* Tell if the receiver can insert item after item. */
- (BOOL)canInsertItem:(AVPlayerItem *)playerItem afterItem:(AVPlayerItem *)afterItem;

/* Initialize the receiver with items. */
- (id)initWithItems:(NSArray *)items;

/* Insert item after item. */
- (void)insertItem:(AVPlayerItem *)playerItem afterItem:(AVPlayerItem *)afterItem;

/* Items. */
- (NSArray *)items;

/* Remove all items. */
- (void)removeAllItems;

/* Remove item. */
- (void)removeItem:(AVPlayerItem *)item;

@end
