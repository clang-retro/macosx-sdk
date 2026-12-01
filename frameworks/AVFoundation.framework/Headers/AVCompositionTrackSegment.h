/*
 * AVCompositionTrackSegment.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAssetTrackSegment.h>

@class AVCompositionTrackSegmentInternal;

/* The AVCompositionTrackSegment class. */
@interface AVCompositionTrackSegment : AVAssetTrackSegment
{
@private
	AVCompositionTrackSegmentInternal *_priv;
}

@property(readonly, nonatomic, getter=isEmpty) BOOL empty;
@property(readonly, nonatomic) CMPersistentTrackID sourceTrackID;
@property(readonly, nonatomic) NSURL *sourceURL;

/* Composition track segment with time range. */
+ (AVCompositionTrackSegment *)compositionTrackSegmentWithTimeRange:(CMTimeRange)timeRange;

/* Composition track segment with URL track ID source time range target time range. */
+ (AVCompositionTrackSegment *)compositionTrackSegmentWithURL:(NSURL *)URL trackID:(CMPersistentTrackID)trackID sourceTimeRange:(CMTimeRange)sourceTimeRange targetTimeRange:(CMTimeRange)targetTimeRange;

/* Initialize the receiver with time range. */
- (id)initWithTimeRange:(CMTimeRange)timeRange;

/* Initialize the receiver with URL track ID source time range target time range. */
- (id)initWithURL:(NSURL *)URL trackID:(CMPersistentTrackID)trackID sourceTimeRange:(CMTimeRange)sourceTimeRange targetTimeRange:(CMTimeRange)targetTimeRange;

@end
