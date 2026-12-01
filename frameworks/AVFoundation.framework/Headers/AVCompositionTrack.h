/*
 * AVCompositionTrack.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAssetTrack.h>

@class AVCompositionTrackInternal, AVMutableCompositionTrackInternal;

/* The AVCompositionTrack class. */
@interface AVCompositionTrack : AVAssetTrack
{
@private
	AVCompositionTrackInternal *_priv;
}

@property(readonly, copy, nonatomic) NSArray *segments;

@end

/* The AVMutableCompositionTrack class. */
@interface AVMutableCompositionTrack : AVCompositionTrack
{
@private
	AVMutableCompositionTrackInternal *_mutablePriv;
}

@property(copy, nonatomic) NSString *extendedLanguageTag;
@property(copy, nonatomic) NSString *languageCode;
@property(nonatomic) CMTimeScale naturalTimeScale;
@property(nonatomic) CGAffineTransform preferredTransform;
@property(nonatomic) float preferredVolume;
@property(copy, nonatomic) NSArray *segments;

/* Insert empty time range. */
- (void)insertEmptyTimeRange:(CMTimeRange)emptyTimeRange;

/* Insert time range of track at time error. */
- (BOOL)insertTimeRange:(CMTimeRange)timeRange ofTrack:(AVAssetTrack *)ofTrack atTime:(CMTime)atTime error:(NSError **)error;

/* Remove time range. */
- (void)removeTimeRange:(CMTimeRange)timeRange;

/* Scale time range to duration. */
- (void)scaleTimeRange:(CMTimeRange)scaleTimeRange toDuration:(CMTime)toDuration;

/* Validate track segments error. */
- (BOOL)validateTrackSegments:(NSArray *)validateTrackSegments error:(NSError **)error;

@end
