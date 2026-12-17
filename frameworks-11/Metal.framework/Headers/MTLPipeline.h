/*
 * MTLPipeline.h: the compiled render and compute pipelines
 * (macOS 10.11 and later). The headers of Apple put them in
 * MTLRenderPipeline.h and MTLComputePipeline.h; these names include
 * this file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLPipeline_h
#define MTLPipeline_h

#import <Metal/MTLPixelFormat.h>
#import <Metal/MTLLibrary.h>
#import <Metal/MTLVertexDescriptor.h>

@protocol MTLDevice;

/* The factors of the blend equation. */
enum {
	MTLBlendFactorZero = 0,
	MTLBlendFactorOne = 1,
	MTLBlendFactorSourceColor = 2,
	MTLBlendFactorOneMinusSourceColor = 3,
	MTLBlendFactorSourceAlpha = 4,
	MTLBlendFactorOneMinusSourceAlpha = 5,
	MTLBlendFactorDestinationColor = 6,
	MTLBlendFactorOneMinusDestinationColor = 7,
	MTLBlendFactorDestinationAlpha = 8,
	MTLBlendFactorOneMinusDestinationAlpha = 9,
	MTLBlendFactorSourceAlphaSaturated = 10,
	MTLBlendFactorBlendColor = 11,
	MTLBlendFactorOneMinusBlendColor = 12,
	MTLBlendFactorBlendAlpha = 13,
	MTLBlendFactorOneMinusBlendAlpha = 14
};
typedef NSUInteger MTLBlendFactor;

enum {
	MTLBlendOperationAdd = 0,
	MTLBlendOperationSubtract = 1,
	MTLBlendOperationReverseSubtract = 2,
	MTLBlendOperationMin = 3,
	MTLBlendOperationMax = 4
};
typedef NSUInteger MTLBlendOperation;

/* The color channels that a pipeline writes. */
enum {
	MTLColorWriteMaskNone = 0,
	MTLColorWriteMaskRed = 0x1 << 3,
	MTLColorWriteMaskGreen = 0x1 << 2,
	MTLColorWriteMaskBlue = 0x1 << 1,
	MTLColorWriteMaskAlpha = 0x1 << 0,
	MTLColorWriteMaskAll = 0xf
};
typedef NSUInteger MTLColorWriteMask;

/* The format and blending of one color attachment of a pipeline. */
@interface MTLRenderPipelineColorAttachmentDescriptor : NSObject <NSCopying>
@property MTLPixelFormat pixelFormat;
@property (getter=isBlendingEnabled) BOOL blendingEnabled;
@property MTLBlendFactor sourceRGBBlendFactor;
@property MTLBlendFactor destinationRGBBlendFactor;
@property MTLBlendOperation rgbBlendOperation;
@property MTLBlendFactor sourceAlphaBlendFactor;
@property MTLBlendFactor destinationAlphaBlendFactor;
@property MTLBlendOperation alphaBlendOperation;
@property MTLColorWriteMask writeMask;
@end

@interface MTLRenderPipelineColorAttachmentDescriptorArray : NSObject
- (MTLRenderPipelineColorAttachmentDescriptor *)objectAtIndexedSubscript:(NSUInteger)attachmentIndex;
- (void)setObject:(MTLRenderPipelineColorAttachmentDescriptor *)attachment atIndexedSubscript:(NSUInteger)attachmentIndex;
@end

/* The properties of a new render pipeline. */
@interface MTLRenderPipelineDescriptor : NSObject <NSCopying>
@property (copy) NSString *label;
@property (retain) id <MTLFunction> vertexFunction;
@property (retain) id <MTLFunction> fragmentFunction;
@property (copy) MTLVertexDescriptor *vertexDescriptor;
@property NSUInteger sampleCount;
@property (getter=isAlphaToCoverageEnabled) BOOL alphaToCoverageEnabled;
@property (getter=isRasterizationEnabled) BOOL rasterizationEnabled;
@property (readonly) MTLRenderPipelineColorAttachmentDescriptorArray *colorAttachments;
@property MTLPixelFormat depthAttachmentPixelFormat;
@property MTLPixelFormat stencilAttachmentPixelFormat;
- (void)reset;
@end

/* A compiled render pipeline. */
@protocol MTLRenderPipelineState <NSObject>
@property (readonly) NSString *label;
@property (readonly) id <MTLDevice> device;
@end

/* The properties of a new compute pipeline (10.11; the device method
 * that takes it is of 10.11 too). */
@interface MTLComputePipelineDescriptor : NSObject <NSCopying>
@property (copy) NSString *label;
@property (retain) id <MTLFunction> computeFunction;
@property BOOL threadGroupSizeIsMultipleOfThreadExecutionWidth;
- (void)reset;
@end

/* A compiled compute pipeline. */
@protocol MTLComputePipelineState <NSObject>
@property (readonly) id <MTLDevice> device;
/* The most threads in one threadgroup. */
@property (readonly) NSUInteger maxTotalThreadsPerThreadgroup;
/* The count of threads that the GPU runs together. */
@property (readonly) NSUInteger threadExecutionWidth;
@end

#endif
