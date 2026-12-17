/*
 * MTLCommandEncoder.h: the encoders that write commands into a command
 * buffer: compute, render and blit (macOS 10.11 and later). The headers
 * of Apple put each encoder in its own file; those names include this
 * file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLCommandEncoder_h
#define MTLCommandEncoder_h

#import <Metal/MTLTypes.h>

@protocol MTLDevice, MTLBuffer, MTLTexture, MTLResource, MTLSamplerState,
          MTLComputePipelineState, MTLRenderPipelineState, MTLDepthStencilState;

/* The properties and methods of all encoders. */
@protocol MTLCommandEncoder <NSObject>
@property (readonly) id <MTLDevice> device;
@property (copy) NSString *label;
/* Ends the encoding. Call it before you make the next encoder. */
- (void)endEncoding;
- (void)insertDebugSignpost:(NSString *)string;
- (void)pushDebugGroup:(NSString *)string;
- (void)popDebugGroup;
@end

/* Writes the commands of compute kernels. */
@protocol MTLComputeCommandEncoder <MTLCommandEncoder>
- (void)setComputePipelineState:(id <MTLComputePipelineState>)state;
- (void)setBytes:(const void *)bytes length:(NSUInteger)length atIndex:(NSUInteger)index;
- (void)setBuffer:(id <MTLBuffer>)buffer offset:(NSUInteger)offset atIndex:(NSUInteger)index;
- (void)setBufferOffset:(NSUInteger)offset atIndex:(NSUInteger)index;
- (void)setTexture:(id <MTLTexture>)texture atIndex:(NSUInteger)index;
- (void)setSamplerState:(id <MTLSamplerState>)sampler atIndex:(NSUInteger)index;
- (void)setThreadgroupMemoryLength:(NSUInteger)length atIndex:(NSUInteger)index;
/* Runs the kernel on a grid of whole threadgroups. */
- (void)dispatchThreadgroups:(MTLSize)threadgroupsPerGrid threadsPerThreadgroup:(MTLSize)threadsPerThreadgroup;
/* Runs the kernel on a grid of threads (10.13 and later). */
- (void)dispatchThreads:(MTLSize)threadsPerGrid threadsPerThreadgroup:(MTLSize)threadsPerThreadgroup;
@end

/* The kinds of primitives that a draw makes. */
enum {
	MTLPrimitiveTypePoint = 0,
	MTLPrimitiveTypeLine = 1,
	MTLPrimitiveTypeLineStrip = 2,
	MTLPrimitiveTypeTriangle = 3,
	MTLPrimitiveTypeTriangleStrip = 4
};
typedef NSUInteger MTLPrimitiveType;

enum {
	MTLIndexTypeUInt16 = 0,
	MTLIndexTypeUInt32 = 1
};
typedef NSUInteger MTLIndexType;

enum {
	MTLCullModeNone = 0,
	MTLCullModeFront = 1,
	MTLCullModeBack = 2
};
typedef NSUInteger MTLCullMode;

/* The order of the vertices of a front face. */
enum {
	MTLWindingClockwise = 0,
	MTLWindingCounterClockwise = 1
};
typedef NSUInteger MTLWinding;

enum {
	MTLTriangleFillModeFill = 0,
	MTLTriangleFillModeLines = 1
};
typedef NSUInteger MTLTriangleFillMode;

/* Writes the commands of a render pass. */
@protocol MTLRenderCommandEncoder <MTLCommandEncoder>
- (void)setRenderPipelineState:(id <MTLRenderPipelineState>)pipelineState;
- (void)setVertexBytes:(const void *)bytes length:(NSUInteger)length atIndex:(NSUInteger)index;
- (void)setVertexBuffer:(id <MTLBuffer>)buffer offset:(NSUInteger)offset atIndex:(NSUInteger)index;
- (void)setVertexTexture:(id <MTLTexture>)texture atIndex:(NSUInteger)index;
- (void)setVertexSamplerState:(id <MTLSamplerState>)sampler atIndex:(NSUInteger)index;
- (void)setFragmentBytes:(const void *)bytes length:(NSUInteger)length atIndex:(NSUInteger)index;
- (void)setFragmentBuffer:(id <MTLBuffer>)buffer offset:(NSUInteger)offset atIndex:(NSUInteger)index;
- (void)setFragmentTexture:(id <MTLTexture>)texture atIndex:(NSUInteger)index;
- (void)setFragmentSamplerState:(id <MTLSamplerState>)sampler atIndex:(NSUInteger)index;
- (void)setViewport:(MTLViewport)viewport;
- (void)setScissorRect:(MTLScissorRect)rect;
- (void)setFrontFacingWinding:(MTLWinding)frontFacingWinding;
- (void)setCullMode:(MTLCullMode)cullMode;
- (void)setTriangleFillMode:(MTLTriangleFillMode)fillMode;
- (void)setDepthStencilState:(id <MTLDepthStencilState>)depthStencilState;
- (void)setStencilReferenceValue:(uint32_t)referenceValue;
- (void)setBlendColorRed:(float)red green:(float)green blue:(float)blue alpha:(float)alpha;
- (void)drawPrimitives:(MTLPrimitiveType)primitiveType vertexStart:(NSUInteger)vertexStart
           vertexCount:(NSUInteger)vertexCount;
- (void)drawPrimitives:(MTLPrimitiveType)primitiveType vertexStart:(NSUInteger)vertexStart
           vertexCount:(NSUInteger)vertexCount instanceCount:(NSUInteger)instanceCount;
- (void)drawIndexedPrimitives:(MTLPrimitiveType)primitiveType indexCount:(NSUInteger)indexCount
                    indexType:(MTLIndexType)indexType indexBuffer:(id <MTLBuffer>)indexBuffer
            indexBufferOffset:(NSUInteger)indexBufferOffset;
- (void)drawIndexedPrimitives:(MTLPrimitiveType)primitiveType indexCount:(NSUInteger)indexCount
                    indexType:(MTLIndexType)indexType indexBuffer:(id <MTLBuffer>)indexBuffer
            indexBufferOffset:(NSUInteger)indexBufferOffset instanceCount:(NSUInteger)instanceCount;
@end

/* Writes the copy commands of buffers and textures. */
@protocol MTLBlitCommandEncoder <MTLCommandEncoder>
/* Makes the processor copy of a managed resource the same as the GPU copy. */
- (void)synchronizeResource:(id <MTLResource>)resource;
- (void)copyFromBuffer:(id <MTLBuffer>)sourceBuffer sourceOffset:(NSUInteger)sourceOffset
              toBuffer:(id <MTLBuffer>)destinationBuffer destinationOffset:(NSUInteger)destinationOffset
                  size:(NSUInteger)size;
- (void)copyFromTexture:(id <MTLTexture>)sourceTexture sourceSlice:(NSUInteger)sourceSlice
            sourceLevel:(NSUInteger)sourceLevel sourceOrigin:(MTLOrigin)sourceOrigin
             sourceSize:(MTLSize)sourceSize toTexture:(id <MTLTexture>)destinationTexture
       destinationSlice:(NSUInteger)destinationSlice destinationLevel:(NSUInteger)destinationLevel
      destinationOrigin:(MTLOrigin)destinationOrigin;
- (void)fillBuffer:(id <MTLBuffer>)buffer range:(NSRange)range value:(uint8_t)value;
- (void)generateMipmapsForTexture:(id <MTLTexture>)texture;
@end

#endif
