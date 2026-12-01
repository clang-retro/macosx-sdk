/*
 * AVVideoComposition.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAsset.h>
#import <AVFoundation/AVAssetTrack.h>

@class CALayer;
@class AVMutableVideoCompositionInstructionInternal, AVMutableVideoCompositionInternal, AVMutableVideoCompositionLayerInstructionInternal, AVVideoCompositionCoreAnimationToolInternal, AVVideoCompositionInstructionInternal, AVVideoCompositionInternal, AVVideoCompositionLayerInstructionInternal;

@class AVVideoCompositionCoreAnimationTool;

/* The AVVideoComposition class. */
@interface AVVideoComposition : NSObject <NSCopying, NSMutableCopying>

@property(readonly, retain, nonatomic) AVVideoCompositionCoreAnimationTool *animationTool;
@property(readonly, nonatomic) CMTime frameDuration;
@property(readonly, copy, nonatomic) NSArray *instructions;
@property(readonly, nonatomic) CGSize renderSize;

@end

/* The AVMutableVideoComposition class. */
@interface AVMutableVideoComposition : AVVideoComposition
{
@private
	AVMutableVideoCompositionInternal *_mutableVideoComposition;
}

@property(retain, nonatomic) AVVideoCompositionCoreAnimationTool *animationTool;
@property(nonatomic) CMTime frameDuration;
@property(copy, nonatomic) NSArray *instructions;
@property(nonatomic) CGSize renderSize;

/* Video composition. */
+ (AVMutableVideoComposition *)videoComposition;

@end

/* The AVVideoCompositionInstruction class. */
@interface AVVideoCompositionInstruction : NSObject <NSCoding, NSCopying, NSMutableCopying>
{
@private
	AVVideoCompositionInstructionInternal *_instruction;
}

@property(retain, nonatomic) __attribute__((NSObject)) CGColorRef backgroundColor;
@property(readonly, nonatomic) BOOL enablePostProcessing;
@property(readonly, copy, nonatomic) NSArray *layerInstructions;
@property(readonly, nonatomic) CMTimeRange timeRange;

@end

/* The AVMutableVideoCompositionInstruction class. */
@interface AVMutableVideoCompositionInstruction : AVVideoCompositionInstruction
{
@private
	AVMutableVideoCompositionInstructionInternal *_mutableInstruction;
}

@property(retain, nonatomic) __attribute__((NSObject)) CGColorRef backgroundColor;
@property(nonatomic) BOOL enablePostProcessing;
@property(copy, nonatomic) NSArray *layerInstructions;
@property(nonatomic) CMTimeRange timeRange;

/* Video composition instruction. */
+ (AVMutableVideoCompositionInstruction *)videoCompositionInstruction;

@end

/* The AVVideoCompositionLayerInstruction class. */
@interface AVVideoCompositionLayerInstruction : NSObject <NSCoding, NSCopying, NSMutableCopying>
{
@private
	AVVideoCompositionLayerInstructionInternal *_layerInstruction;
}

@property(readonly, assign, nonatomic) CMPersistentTrackID trackID;

/* Get opacity ramp for time start opacity end opacity time range. */
- (BOOL)getOpacityRampForTime:(CMTime)time startOpacity:(float *)startOpacity endOpacity:(float *)endOpacity timeRange:(CMTimeRange *)timeRange;

/* Get transform ramp for time start transform end transform time range. */
- (BOOL)getTransformRampForTime:(CMTime)time startTransform:(CGAffineTransform *)startTransform endTransform:(CGAffineTransform *)endTransform timeRange:(CMTimeRange *)timeRange;

@end

/* The AVMutableVideoCompositionLayerInstruction class. */
@interface AVMutableVideoCompositionLayerInstruction : AVVideoCompositionLayerInstruction
{
@private
	AVMutableVideoCompositionLayerInstructionInternal *_mutableLayerInstruction;
}

@property(nonatomic) CMPersistentTrackID trackID;

/* Video composition layer instruction. */
+ (AVMutableVideoCompositionLayerInstruction *)videoCompositionLayerInstruction;

/* Video composition layer instruction with asset track. */
+ (AVMutableVideoCompositionLayerInstruction *)videoCompositionLayerInstructionWithAssetTrack:(AVAssetTrack *)assetTrack;

/* Set opacity at time. */
- (void)setOpacity:(float)opacity atTime:(CMTime)atTime;

/* Set opacity ramp from start opacity to end opacity time range. */
- (void)setOpacityRampFromStartOpacity:(float)startOpacity toEndOpacity:(float)toEndOpacity timeRange:(CMTimeRange)timeRange;

/* Set transform at time. */
- (void)setTransform:(CGAffineTransform)transform atTime:(CMTime)atTime;

/* Set transform ramp from start transform to end transform time range. */
- (void)setTransformRampFromStartTransform:(CGAffineTransform)startTransform toEndTransform:(CGAffineTransform)toEndTransform timeRange:(CMTimeRange)timeRange;

@end

/* The AVVideoCompositionCoreAnimationTool class. */
@interface AVVideoCompositionCoreAnimationTool : NSObject
{
@private
	AVVideoCompositionCoreAnimationToolInternal *_videoCompositionTool;
}


/* Video composition core animation tool with additional layer as track ID. */
+ (AVVideoCompositionCoreAnimationTool *)videoCompositionCoreAnimationToolWithAdditionalLayer:(CALayer *)additionalLayer asTrackID:(CMPersistentTrackID)asTrackID;

/* Video composition core animation tool with post processing as video layer in layer. */
+ (AVVideoCompositionCoreAnimationTool *)videoCompositionCoreAnimationToolWithPostProcessingAsVideoLayer:(CALayer *)postProcessingAsVideoLayer inLayer:(CALayer *)inLayer;

@end

@interface AVAsset (AVAssetVideoCompositionUtility)


/* Unused track ID. */
- (CMPersistentTrackID)unusedTrackID;

@end
