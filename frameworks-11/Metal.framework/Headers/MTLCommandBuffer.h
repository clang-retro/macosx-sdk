/*
 * MTLCommandBuffer.h: command queues and the command buffers that the
 * GPU runs (macOS 10.11 and later). MTLCommandQueue.h and MTLDrawable.h
 * include this file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLCommandBuffer_h
#define MTLCommandBuffer_h

#import <Metal/MTLCommandEncoder.h>

@protocol MTLDevice, MTLCommandQueue, MTLCommandBuffer;
@class MTLRenderPassDescriptor;

/* An image that the program shows on the screen, for example the
 * drawable of a CAMetalLayer. */
@protocol MTLDrawable <NSObject>
- (void)present;
- (void)presentAtTime:(CFTimeInterval)presentationTime;
@end

/* The state of a command buffer. */
enum {
	MTLCommandBufferStatusNotEnqueued = 0,
	MTLCommandBufferStatusEnqueued = 1,
	MTLCommandBufferStatusCommitted = 2,
	MTLCommandBufferStatusScheduled = 3,
	MTLCommandBufferStatusCompleted = 4,
	MTLCommandBufferStatusError = 5
};
typedef NSUInteger MTLCommandBufferStatus;

/* The error domain and codes of a command buffer. */
MTL_EXTERN NSString *const MTLCommandBufferErrorDomain;
enum {
	MTLCommandBufferErrorNone = 0,
	MTLCommandBufferErrorInternal = 1,
	MTLCommandBufferErrorTimeout = 2,
	MTLCommandBufferErrorPageFault = 3,
	MTLCommandBufferErrorBlacklisted = 4,
	MTLCommandBufferErrorNotPermitted = 7,
	MTLCommandBufferErrorOutOfMemory = 8,
	MTLCommandBufferErrorInvalidResource = 9
};
typedef NSUInteger MTLCommandBufferError;

typedef void (^MTLCommandBufferHandler)(id <MTLCommandBuffer> buffer);

/* A list of commands for the GPU. Commit it once. */
@protocol MTLCommandBuffer <NSObject>
@property (readonly) id <MTLDevice> device;
@property (readonly) id <MTLCommandQueue> commandQueue;
@property (readonly) BOOL retainedReferences;
@property (copy) NSString *label;
@property (readonly) MTLCommandBufferStatus status;
@property (readonly) NSError *error;
- (void)enqueue;
- (void)commit;
- (void)addScheduledHandler:(MTLCommandBufferHandler)block;
- (void)addCompletedHandler:(MTLCommandBufferHandler)block;
- (void)presentDrawable:(id <MTLDrawable>)drawable;
- (void)presentDrawable:(id <MTLDrawable>)drawable atTime:(CFTimeInterval)presentationTime;
- (void)waitUntilScheduled;
- (void)waitUntilCompleted;
- (id <MTLBlitCommandEncoder>)blitCommandEncoder;
- (id <MTLRenderCommandEncoder>)renderCommandEncoderWithDescriptor:(MTLRenderPassDescriptor *)renderPassDescriptor;
- (id <MTLComputeCommandEncoder>)computeCommandEncoder;
@end

/* A queue of command buffers for one device. */
@protocol MTLCommandQueue <NSObject>
@property (copy) NSString *label;
@property (readonly) id <MTLDevice> device;
- (id <MTLCommandBuffer>)commandBuffer;
- (id <MTLCommandBuffer>)commandBufferWithUnretainedReferences;
@end

#endif
