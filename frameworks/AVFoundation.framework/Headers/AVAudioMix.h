/*
 * AVAudioMix.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAssetTrack.h>

@class AVAudioMixInputParametersInternal, AVAudioMixInternal, AVMutableAudioMixInputParametersInternal, AVMutableAudioMixInternal;

/* The AVAudioMix class. */
@interface AVAudioMix : NSObject <NSCopying, NSMutableCopying>

@property(readonly, copy, nonatomic) NSArray *inputParameters;

@end

/* The AVAudioMixInputParameters class. */
@interface AVAudioMixInputParameters : NSObject <NSCopying, NSMutableCopying>
{
@private
	AVAudioMixInputParametersInternal *_inputParameters;
}

@property(readonly, nonatomic) CMPersistentTrackID trackID;

/* Get volume ramp for time start volume end volume time range. */
- (BOOL)getVolumeRampForTime:(CMTime)time startVolume:(float *)startVolume endVolume:(float *)endVolume timeRange:(CMTimeRange *)timeRange;

@end

/* The AVMutableAudioMix class. */
@interface AVMutableAudioMix : AVAudioMix
{
@private
	AVMutableAudioMixInternal *_mutableAudioMix;
}

@property(copy, nonatomic) NSArray *inputParameters;

/* Audio mix. */
+ (AVMutableAudioMix *)audioMix;

@end

/* The AVMutableAudioMixInputParameters class. */
@interface AVMutableAudioMixInputParameters : AVAudioMixInputParameters
{
@private
	AVMutableAudioMixInputParametersInternal *_mutableInputParameters;
}

@property(nonatomic) CMPersistentTrackID trackID;

/* Audio mix input parameters. */
+ (AVMutableAudioMixInputParameters *)audioMixInputParameters;

/* Audio mix input parameters with track. */
+ (AVMutableAudioMixInputParameters *)audioMixInputParametersWithTrack:(AVAssetTrack *)track;

/* Set volume at time. */
- (void)setVolume:(float)volume atTime:(CMTime)atTime;

/* Set volume ramp from start volume to end volume time range. */
- (void)setVolumeRampFromStartVolume:(float)startVolume toEndVolume:(float)toEndVolume timeRange:(CMTimeRange)timeRange;

@end
