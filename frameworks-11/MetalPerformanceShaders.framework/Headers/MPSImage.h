/*
 * MPSImage.h: an image for kernels, its descriptor and the temporary
 * image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal Performance Shaders documentation.
 */
#import <MetalPerformanceShaders/MPSKernel.h>

/* The description of an image. */
@interface MPSImageDescriptor : NSObject <NSCopying>
@property NSUInteger width;
@property NSUInteger height;
@property NSUInteger featureChannels;
@property NSUInteger numberOfImages;
@property (readonly) MTLPixelFormat pixelFormat;
@property MPSImageFeatureChannelFormat channelFormat;
@property MTLCPUCacheMode cpuCacheMode;
@property MTLStorageMode storageMode;
@property MTLTextureUsage usage;
+ (MPSImageDescriptor *)imageDescriptorWithChannelFormat:(MPSImageFeatureChannelFormat)channelFormat
		width:(NSUInteger)width height:(NSUInteger)height featureChannels:(NSUInteger)featureChannels;
+ (MPSImageDescriptor *)imageDescriptorWithChannelFormat:(MPSImageFeatureChannelFormat)channelFormat
		width:(NSUInteger)width height:(NSUInteger)height featureChannels:(NSUInteger)featureChannels
		numberOfImages:(NSUInteger)numberOfImages usage:(MTLTextureUsage)usage;
@end

/* An image that a kernel reads or writes. */
@interface MPSImage : NSObject
@property (readonly, retain) id <MTLDevice> device;
@property (readonly) NSUInteger width;
@property (readonly) NSUInteger height;
@property (readonly) NSUInteger featureChannels;
@property (readonly) NSUInteger numberOfImages;
@property (readonly) MTLTextureType textureType;
@property (readonly) MTLPixelFormat pixelFormat;
@property (readonly) NSUInteger precision;
@property (readonly) MTLTextureUsage usage;
@property (readonly) size_t pixelSize;
@property (readonly) id <MTLTexture> texture;
@property (copy) NSString *label;
- (instancetype)initWithDevice:(id <MTLDevice>)device imageDescriptor:(MPSImageDescriptor *)imageDescriptor;
- (instancetype)initWithTexture:(id <MTLTexture>)texture featureChannels:(NSUInteger)featureChannels;
- (void)readBytes:(void *)dataBytes dataLayout:(NSUInteger)dataLayout imageIndex:(NSUInteger)imageIndex;
- (void)writeBytes:(const void *)dataBytes dataLayout:(NSUInteger)dataLayout imageIndex:(NSUInteger)imageIndex;
- (void)synchronizeOnCommandBuffer:(id <MTLCommandBuffer>)commandBuffer;
- (NSUInteger)resourceSize;
@end

/* An image that lives only for the duration of one command buffer. */
@interface MPSTemporaryImage : MPSImage
+ (MPSTemporaryImage *)temporaryImageWithCommandBuffer:(id <MTLCommandBuffer>)commandBuffer
		imageDescriptor:(MPSImageDescriptor *)imageDescriptor;
+ (void)prefetchStorageWithCommandBuffer:(id <MTLCommandBuffer>)commandBuffer
		imageDescriptorList:(NSArray *)descriptorList;
@property NSUInteger readCount;
@end
