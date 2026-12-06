/*
 * AVPlayerItemOutput.h: the outputs that give the decoded frames of a
 * player item to the application (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */
#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVPlayerItem.h>
#import <CoreMedia/CMTime.h>
#import <CoreVideo/CoreVideo.h>
#include <dispatch/dispatch.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

@class AVPlayerItemOutputInternal, AVPlayerItemVideoOutputInternal;
@protocol AVPlayerItemOutputPullDelegate;

/* The base class of the outputs of a player item. */
@interface AVPlayerItemOutput : NSObject {
@private
	AVPlayerItemOutputInternal *_outputInternal;
}

/* Convert a host time (mach_absolute_time) to a time of the item. */
- (CMTime)itemTimeForHostTime:(CFTimeInterval)hostTimeInSeconds;
- (CMTime)itemTimeForMachAbsoluteTime:(int64_t)machAbsoluteTime;
- (CMTime)itemTimeForCVTimeStamp:(CVTimeStamp)timestamp;

@property(nonatomic, readwrite) BOOL suppressesPlayerRendering;

@end

/* An output that gives the video frames as pixel buffers. */
@interface AVPlayerItemVideoOutput : AVPlayerItemOutput {
@private
	AVPlayerItemVideoOutputInternal *_videoOutputInternal;
}

/* Initialize with the attributes of the pixel buffers. */
- (id)initWithPixelBufferAttributes:(NSDictionary *)pixelBufferAttributes;
/* Return YES when a new frame is ready for ITEMTIME. */
- (BOOL)hasNewPixelBufferForItemTime:(CMTime)itemTime;
/* Copy the frame for ITEMTIME; the caller releases it. */
- (CVPixelBufferRef)copyPixelBufferForItemTime:(CMTime)itemTime itemTimeForDisplay:(CMTime *)outItemTimeForDisplay;
/* Ask the delegate to be told when frames are ready again. */
- (void)requestNotificationOfMediaDataChangeWithAdvanceInterval:(NSTimeInterval)interval;
/* Set the delegate and the queue that calls it. */
- (void)setDelegate:(id <AVPlayerItemOutputPullDelegate>)delegate queue:(dispatch_queue_t)delegateQueue;

@property(nonatomic, readonly) id <AVPlayerItemOutputPullDelegate> delegate;
@property(nonatomic, readonly) dispatch_queue_t delegateQueue;

@end

/* The delegate of a video output. */
@protocol AVPlayerItemOutputPullDelegate <NSObject>
@optional
- (void)outputMediaDataWillChange:(AVPlayerItemOutput *)sender;
- (void)outputSequenceWasFlushed:(AVPlayerItemOutput *)output;
@end

/* The outputs of a player item. */
@interface AVPlayerItem (AVPlayerItemOutputs)
- (void)addOutput:(AVPlayerItemOutput *)output;
- (void)removeOutput:(AVPlayerItemOutput *)output;
@property(nonatomic, readonly) NSArray *outputs;
@end

#endif
