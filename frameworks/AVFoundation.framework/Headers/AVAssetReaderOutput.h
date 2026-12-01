/*
 * AVAssetReaderOutput.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAssetTrack.h>
#import <AVFoundation/AVAudioMix.h>
#import <AVFoundation/AVVideoComposition.h>

@class AVAssetReaderAudioMixOutputInternal, AVAssetReaderOutputInternal, AVAssetReaderTrackOutputInternal, AVAssetReaderVideoCompositionOutputInternal;

/* The AVAssetReaderOutput class. */
@interface AVAssetReaderOutput : NSObject
{
@private
	AVAssetReaderOutputInternal *_internal;
}

@property(readonly, nonatomic) NSString *mediaType;

/* Copy next sample buffer. */
- (CMSampleBufferRef)copyNextSampleBuffer;

@end

/* The AVAssetReaderAudioMixOutput class. */
@interface AVAssetReaderAudioMixOutput : AVAssetReaderOutput
{
@private
	AVAssetReaderAudioMixOutputInternal *_audioMixOutputInternal;
}

@property(copy, nonatomic) AVAudioMix *audioMix;
@property(readonly, nonatomic) NSDictionary *audioSettings;
@property(readonly, nonatomic) NSArray *audioTracks;

/* Asset reader audio mix output with audio tracks audio settings. */
+ (AVAssetReaderAudioMixOutput *)assetReaderAudioMixOutputWithAudioTracks:(NSArray *)audioTracks audioSettings:(NSDictionary *)audioSettings;

/* Initialize the receiver with audio tracks audio settings. */
- (id)initWithAudioTracks:(NSArray *)audioTracks audioSettings:(NSDictionary *)audioSettings;

@end

/* The AVAssetReaderTrackOutput class. */
@interface AVAssetReaderTrackOutput : AVAssetReaderOutput
{
@private
	AVAssetReaderTrackOutputInternal *_trackOutputInternal;
}

@property(readonly, nonatomic) NSDictionary *outputSettings;
@property(readonly, nonatomic) AVAssetTrack *track;

/* Asset reader track output with track output settings. */
+ (AVAssetReaderTrackOutput *)assetReaderTrackOutputWithTrack:(AVAssetTrack *)track outputSettings:(NSDictionary *)outputSettings;

/* Initialize the receiver with track output settings. */
- (id)initWithTrack:(AVAssetTrack *)track outputSettings:(NSDictionary *)outputSettings;

@end

/* The AVAssetReaderVideoCompositionOutput class. */
@interface AVAssetReaderVideoCompositionOutput : AVAssetReaderOutput
{
@private
	AVAssetReaderVideoCompositionOutputInternal *_videoCompositionOutputInternal;
}

@property(copy, nonatomic) AVVideoComposition *videoComposition;
@property(readonly, nonatomic) NSDictionary *videoSettings;
@property(readonly, nonatomic) NSArray *videoTracks;

/* Asset reader video composition output with video tracks video settings. */
+ (AVAssetReaderVideoCompositionOutput *)assetReaderVideoCompositionOutputWithVideoTracks:(NSArray *)videoTracks videoSettings:(NSDictionary *)videoSettings;

/* Initialize the receiver with video tracks video settings. */
- (id)initWithVideoTracks:(NSArray *)videoTracks videoSettings:(NSDictionary *)videoSettings;

@end
