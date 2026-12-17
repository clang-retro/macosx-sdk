/*
 * MTLTexture.h: images that the GPU reads, writes and draws into
 * (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLTexture_h
#define MTLTexture_h

#import <Metal/MTLResource.h>
#include <IOSurface/IOSurface.h>

/* The shape of a texture. */
enum {
	MTLTextureType1D = 0,
	MTLTextureType1DArray = 1,
	MTLTextureType2D = 2,
	MTLTextureType2DArray = 3,
	MTLTextureType2DMultisample = 4,
	MTLTextureTypeCube = 5,
	MTLTextureTypeCubeArray = 6,
	MTLTextureType3D = 7
};
typedef NSUInteger MTLTextureType;

/* How the program uses a texture. */
enum {
	MTLTextureUsageUnknown = 0x0000,
	MTLTextureUsageShaderRead = 0x0001,
	MTLTextureUsageShaderWrite = 0x0002,
	MTLTextureUsageRenderTarget = 0x0004,
	MTLTextureUsagePixelFormatView = 0x0010
};
typedef NSUInteger MTLTextureUsage;

/* The properties of a new texture. */
@interface MTLTextureDescriptor : NSObject <NSCopying>
+ (MTLTextureDescriptor *)texture2DDescriptorWithPixelFormat:(MTLPixelFormat)pixelFormat
                                                       width:(NSUInteger)width
                                                      height:(NSUInteger)height
                                                   mipmapped:(BOOL)mipmapped;
+ (MTLTextureDescriptor *)textureCubeDescriptorWithPixelFormat:(MTLPixelFormat)pixelFormat
                                                          size:(NSUInteger)size
                                                     mipmapped:(BOOL)mipmapped;
@property MTLTextureType textureType;
@property MTLPixelFormat pixelFormat;
@property NSUInteger width;
@property NSUInteger height;
@property NSUInteger depth;
@property NSUInteger mipmapLevelCount;
@property NSUInteger sampleCount;
@property NSUInteger arrayLength;
@property MTLResourceOptions resourceOptions;
@property MTLCPUCacheMode cpuCacheMode;
@property MTLStorageMode storageMode;
@property MTLTextureUsage usage;
@end

/* An image in the memory of the GPU. */
@protocol MTLTexture <MTLResource>
@property (readonly) MTLTextureType textureType;
@property (readonly) MTLPixelFormat pixelFormat;
@property (readonly) NSUInteger width;
@property (readonly) NSUInteger height;
@property (readonly) NSUInteger depth;
@property (readonly) NSUInteger mipmapLevelCount;
@property (readonly) NSUInteger sampleCount;
@property (readonly) NSUInteger arrayLength;
@property (readonly) MTLTextureUsage usage;
@property (readonly, getter=isFramebufferOnly) BOOL framebufferOnly;
/* The IOSurface of the texture, or NULL. */
@property (readonly) IOSurfaceRef iosurface;
@property (readonly) NSUInteger iosurfacePlane;
/* Copies pixels from the texture to memory. */
- (void)getBytes:(void *)pixelBytes bytesPerRow:(NSUInteger)bytesPerRow
      fromRegion:(MTLRegion)region mipmapLevel:(NSUInteger)level;
/* Copies pixels from memory to the texture. */
- (void)replaceRegion:(MTLRegion)region mipmapLevel:(NSUInteger)level
            withBytes:(const void *)pixelBytes bytesPerRow:(NSUInteger)bytesPerRow;
/* Returns a texture that shows the same pixels with another format. */
- (id <MTLTexture>)newTextureViewWithPixelFormat:(MTLPixelFormat)pixelFormat;
@end

#endif
