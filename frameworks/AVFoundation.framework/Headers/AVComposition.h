/*
 * AVComposition.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAsset.h>
#import <AVFoundation/AVAssetTrack.h>
#import <AVFoundation/AVCompositionTrack.h>

@class AVCompositionInternal, AVMutableCompositionInternal;

/* The AVComposition class. */
@interface AVComposition : AVAsset <NSMutableCopying>

@property(readonly, nonatomic) NSArray *tracks;

@end

/* The AVMutableComposition class. */
@interface AVMutableComposition : AVComposition
{
@private
	AVMutableCompositionInternal *_mutablePriv;
}

@property(nonatomic) CGSize naturalSize;
@property(readonly, nonatomic) NSArray *tracks;

/* Composition. */
+ (AVMutableComposition *)composition;

@end

@interface AVMutableComposition (AVMutableCompositionCompositionLevelEditing)


/* Insert empty time range. */
- (void)insertEmptyTimeRange:(CMTimeRange)emptyTimeRange;

/* Insert time range of asset at time error. */
- (BOOL)insertTimeRange:(CMTimeRange)timeRange ofAsset:(AVAsset *)ofAsset atTime:(CMTime)atTime error:(NSError **)error;

/* Remove time range. */
- (void)removeTimeRange:(CMTimeRange)timeRange;

/* Scale time range to duration. */
- (void)scaleTimeRange:(CMTimeRange)scaleTimeRange toDuration:(CMTime)toDuration;

@end

@interface AVMutableComposition (AVMutableCompositionTrackLevelEditing)


/* Add mutable track with media type preferred track ID. */
- (AVMutableCompositionTrack *)addMutableTrackWithMediaType:(NSString *)mediaType preferredTrackID:(CMPersistentTrackID)preferredTrackID;

/* Mutable track compatible with track. */
- (AVMutableCompositionTrack *)mutableTrackCompatibleWithTrack:(AVAssetTrack *)track;

/* Remove track. */
- (void)removeTrack:(AVCompositionTrack *)track;

@end
