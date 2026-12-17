/*
 * MTLRenderPass.h: the attachments of a render pass and what the pass
 * does with them (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLRenderPass_h
#define MTLRenderPass_h

#import <Metal/MTLTypes.h>

@protocol MTLTexture, MTLBuffer;

/* What a pass does with an attachment at its start. */
enum {
	MTLLoadActionDontCare = 0,
	MTLLoadActionLoad = 1,
	MTLLoadActionClear = 2
};
typedef NSUInteger MTLLoadAction;

/* What a pass does with an attachment at its end. */
enum {
	MTLStoreActionDontCare = 0,
	MTLStoreActionStore = 1,
	MTLStoreActionMultisampleResolve = 2,
	MTLStoreActionStoreAndMultisampleResolve = 3,
	MTLStoreActionUnknown = 4
};
typedef NSUInteger MTLStoreAction;

/* The properties that all attachments have. */
@interface MTLRenderPassAttachmentDescriptor : NSObject <NSCopying>
@property (retain) id <MTLTexture> texture;
@property NSUInteger level;
@property NSUInteger slice;
@property NSUInteger depthPlane;
@property (retain) id <MTLTexture> resolveTexture;
@property NSUInteger resolveLevel;
@property NSUInteger resolveSlice;
@property NSUInteger resolveDepthPlane;
@property MTLLoadAction loadAction;
@property MTLStoreAction storeAction;
@end

@interface MTLRenderPassColorAttachmentDescriptor : MTLRenderPassAttachmentDescriptor
@property MTLClearColor clearColor;
@end

@interface MTLRenderPassDepthAttachmentDescriptor : MTLRenderPassAttachmentDescriptor
@property double clearDepth;
@end

@interface MTLRenderPassStencilAttachmentDescriptor : MTLRenderPassAttachmentDescriptor
@property uint32_t clearStencil;
@end

/* The color attachments of a render pass, by index. */
@interface MTLRenderPassColorAttachmentDescriptorArray : NSObject
- (MTLRenderPassColorAttachmentDescriptor *)objectAtIndexedSubscript:(NSUInteger)attachmentIndex;
- (void)setObject:(MTLRenderPassColorAttachmentDescriptor *)attachment atIndexedSubscript:(NSUInteger)attachmentIndex;
@end

/* The attachments of a render pass. */
@interface MTLRenderPassDescriptor : NSObject <NSCopying>
+ (MTLRenderPassDescriptor *)renderPassDescriptor;
@property (readonly) MTLRenderPassColorAttachmentDescriptorArray *colorAttachments;
@property (copy) MTLRenderPassDepthAttachmentDescriptor *depthAttachment;
@property (copy) MTLRenderPassStencilAttachmentDescriptor *stencilAttachment;
@property (retain) id <MTLBuffer> visibilityResultBuffer;
@property NSUInteger renderTargetArrayLength;
@end

#endif
