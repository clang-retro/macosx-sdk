/*
 * AVSampleBufferDisplayLayer.h: a layer that shows the video frames of
 * sample buffers that the application gives (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */
#import <AVFoundation/AVBase.h>
#import <QuartzCore/CoreAnimation.h>
#import <CoreMedia/CMSampleBuffer.h>
#import <CoreMedia/CMSync.h>
#include <dispatch/dispatch.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

@class AVSampleBufferDisplayLayerInternal;

/* A layer that shows compressed or decompressed video frames. */
@interface AVSampleBufferDisplayLayer : CALayer {
@private
	AVSampleBufferDisplayLayerInternal *_sampleBufferDisplayLayerInternal;
}

@property(retain) __attribute__((NSObject)) CMTimebaseRef controlTimebase;
@property(copy) NSString *videoGravity;
@property(nonatomic, readonly, getter=isReadyForMoreMediaData) BOOL readyForMoreMediaData;

/* Show or queue the frames of SAMPLEBUFFER. */
- (void)enqueueSampleBuffer:(CMSampleBufferRef)sampleBuffer;
/* Discard the queued frames. */
- (void)flush;
/* Discard the queued frames and remove the current frame. */
- (void)flushAndRemoveImage;
/* Call BLOCK on QUEUE when the layer can take more frames. */
- (void)requestMediaDataWhenReadyOnQueue:(dispatch_queue_t)queue usingBlock:(void (^)(void))block;
/* Stop the calls of the block. */
- (void)stopRequestingMediaData;

@end

#endif
