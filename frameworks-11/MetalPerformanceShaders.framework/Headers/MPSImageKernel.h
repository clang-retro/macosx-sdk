/*
 * MPSImageKernel.h: the base classes of the kernels that read one or
 * two images and write one image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal Performance Shaders documentation.
 */
#import <MetalPerformanceShaders/MPSImage.h>

/* The block that makes a new texture when a kernel cannot work in place. */
typedef id <MTLTexture> (^MPSCopyAllocator)(id kernel, id <MTLCommandBuffer> commandBuffer,
		id <MTLTexture> sourceTexture);

/* A kernel that reads one image and writes one image. */
@interface MPSUnaryImageKernel : MPSKernel
@property MPSOffset offset;
@property MTLRegion clipRect;
@property MPSImageEdgeMode edgeMode;
- (BOOL)encodeToCommandBuffer:(id <MTLCommandBuffer>)commandBuffer
		inPlaceTexture:(id <MTLTexture> *)texture fallbackCopyAllocator:(MPSCopyAllocator)copyAllocator;
- (void)encodeToCommandBuffer:(id <MTLCommandBuffer>)commandBuffer
		sourceTexture:(id <MTLTexture>)sourceTexture destinationTexture:(id <MTLTexture>)destinationTexture;
- (void)encodeToCommandBuffer:(id <MTLCommandBuffer>)commandBuffer
		sourceImage:(MPSImage *)sourceImage destinationImage:(MPSImage *)destinationImage;
- (MPSRegion)sourceRegionForDestinationSize:(MTLSize)destinationSize;
@end

/* A kernel that reads two images and writes one image. */
@interface MPSBinaryImageKernel : MPSKernel
@property MPSOffset primaryOffset;
@property MPSOffset secondaryOffset;
@property MPSImageEdgeMode primaryEdgeMode;
@property MPSImageEdgeMode secondaryEdgeMode;
@property MTLRegion clipRect;
- (void)encodeToCommandBuffer:(id <MTLCommandBuffer>)commandBuffer
		primaryTexture:(id <MTLTexture>)primaryTexture secondaryTexture:(id <MTLTexture>)secondaryTexture
		destinationTexture:(id <MTLTexture>)destinationTexture;
- (void)encodeToCommandBuffer:(id <MTLCommandBuffer>)commandBuffer
		primaryImage:(MPSImage *)primaryImage secondaryImage:(MPSImage *)secondaryImage
		destinationImage:(MPSImage *)destinationImage;
@end
