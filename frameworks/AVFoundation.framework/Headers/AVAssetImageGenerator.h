/*
 * AVAssetImageGenerator.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAsset.h>
#import <AVFoundation/AVVideoComposition.h>

@class AVAssetImageGeneratorInternal;

enum {
	AVAssetImageGeneratorSucceeded = 0,
	AVAssetImageGeneratorFailed = 1,
	AVAssetImageGeneratorCancelled = 2
};
typedef NSInteger AVAssetImageGeneratorResult;

/* The block that generateCGImagesAsynchronouslyForTimes:completionHandler: calls for each image. */
typedef void (^AVAssetImageGeneratorCompletionHandler)(CMTime, CGImageRef, CMTime, AVAssetImageGeneratorResult, NSError *);

AVF_EXPORT NSString *const AVAssetImageGeneratorApertureModeCleanAperture;
AVF_EXPORT NSString *const AVAssetImageGeneratorApertureModeEncodedPixels;
AVF_EXPORT NSString *const AVAssetImageGeneratorApertureModeProductionAperture;

/* The AVAssetImageGenerator class. */
@interface AVAssetImageGenerator : NSObject
{
@private
	AVAssetImageGeneratorInternal *_priv;
}

@property(copy, nonatomic) NSString *apertureMode;
@property(nonatomic) BOOL appliesPreferredTrackTransform;
@property(nonatomic) CGSize maximumSize;
@property(nonatomic) CMTime requestedTimeToleranceAfter;
@property(nonatomic) CMTime requestedTimeToleranceBefore;
@property(copy, nonatomic) AVVideoComposition *videoComposition;

/* Asset image generator with asset. */
+ (AVAssetImageGenerator *)assetImageGeneratorWithAsset:(AVAsset *)asset;

/* Cancel all CG image generation. */
- (void)cancelAllCGImageGeneration;

/* Copy CG image at time actual time error. */
- (CGImageRef)copyCGImageAtTime:(CMTime)time actualTime:(CMTime *)actualTime error:(NSError **)error;

/* Generate CG images asynchronously for times completion handler. */
- (void)generateCGImagesAsynchronouslyForTimes:(NSArray *)times completionHandler:(AVAssetImageGeneratorCompletionHandler)completionHandler;

/* Initialize the receiver with asset. */
- (id)initWithAsset:(AVAsset *)asset;

@end
