/*
 * AVAssetWriterInput.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

@class AVAssetWriterInputInternal, AVAssetWriterInputPixelBufferAdaptorInternal;

/* The AVAssetWriterInput class. */
@interface AVAssetWriterInput : NSObject
{
@private
	AVAssetWriterInputInternal *_internal;
}

@property(nonatomic) BOOL expectsMediaDataInRealTime;
@property(readonly, nonatomic) NSString *mediaType;
@property(copy, nonatomic) NSArray *metadata;
@property(readonly, nonatomic) NSDictionary *outputSettings;
@property(readonly, nonatomic, getter=isReadyForMoreMediaData) BOOL readyForMoreMediaData;

/* Asset writer input with media type output settings. */
+ (AVAssetWriterInput *)assetWriterInputWithMediaType:(NSString *)mediaType outputSettings:(NSDictionary *)outputSettings;

/* Append sample buffer. */
- (BOOL)appendSampleBuffer:(CMSampleBufferRef)sampleBuffer;

/* Initialize the receiver with media type output settings. */
- (id)initWithMediaType:(NSString *)mediaType outputSettings:(NSDictionary *)outputSettings;

/* Mark as finished. */
- (void)markAsFinished;

/* Request media data when ready on queue using block. */
- (void)requestMediaDataWhenReadyOnQueue:(dispatch_queue_t)queue usingBlock:(void (^)(void))usingBlock;

@end

@interface AVAssetWriterInput (AVAssetWriterInputFileTypeSpecificProperties)

@property(nonatomic) CMTimeScale mediaTimeScale;

@end

@interface AVAssetWriterInput (AVAssetWriterInputPropertiesForVisualCharacteristic)

@property(nonatomic) CGAffineTransform transform;

@end

/* The AVAssetWriterInputPixelBufferAdaptor class. */
@interface AVAssetWriterInputPixelBufferAdaptor : NSObject
{
@private
	AVAssetWriterInputPixelBufferAdaptorInternal *_internal;
}

@property(readonly, nonatomic) AVAssetWriterInput *assetWriterInput;
@property(readonly, nonatomic) CVPixelBufferPoolRef pixelBufferPool;
@property(readonly, nonatomic) NSDictionary *sourcePixelBufferAttributes;

/* Asset writer input pixel buffer adaptor with asset writer input source pixel buffer attributes. */
+ (AVAssetWriterInputPixelBufferAdaptor *)assetWriterInputPixelBufferAdaptorWithAssetWriterInput:(AVAssetWriterInput *)assetWriterInput sourcePixelBufferAttributes:(NSDictionary *)sourcePixelBufferAttributes;

/* Append pixel buffer with presentation time. */
- (BOOL)appendPixelBuffer:(CVPixelBufferRef)pixelBuffer withPresentationTime:(CMTime)withPresentationTime;

/* Initialize the receiver with asset writer input source pixel buffer attributes. */
- (id)initWithAssetWriterInput:(AVAssetWriterInput *)assetWriterInput sourcePixelBufferAttributes:(NSDictionary *)sourcePixelBufferAttributes;

@end
