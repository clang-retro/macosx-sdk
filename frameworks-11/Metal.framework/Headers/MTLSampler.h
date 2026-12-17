/*
 * MTLSampler.h: how shaders read the pixels of a texture
 * (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLSampler_h
#define MTLSampler_h

#import <Metal/MTLTypes.h>

@protocol MTLDevice;

enum {
	MTLSamplerMinMagFilterNearest = 0,
	MTLSamplerMinMagFilterLinear = 1
};
typedef NSUInteger MTLSamplerMinMagFilter;

enum {
	MTLSamplerMipFilterNotMipmapped = 0,
	MTLSamplerMipFilterNearest = 1,
	MTLSamplerMipFilterLinear = 2
};
typedef NSUInteger MTLSamplerMipFilter;

/* What a sampler returns for coordinates outside the texture. */
enum {
	MTLSamplerAddressModeClampToEdge = 0,
	MTLSamplerAddressModeMirrorClampToEdge = 1,
	MTLSamplerAddressModeRepeat = 2,
	MTLSamplerAddressModeMirrorRepeat = 3,
	MTLSamplerAddressModeClampToZero = 4,
	MTLSamplerAddressModeClampToBorderColor = 5
};
typedef NSUInteger MTLSamplerAddressMode;

/* The properties of a new sampler. */
@interface MTLSamplerDescriptor : NSObject <NSCopying>
@property MTLSamplerMinMagFilter minFilter;
@property MTLSamplerMinMagFilter magFilter;
@property MTLSamplerMipFilter mipFilter;
@property NSUInteger maxAnisotropy;
@property MTLSamplerAddressMode sAddressMode;
@property MTLSamplerAddressMode tAddressMode;
@property MTLSamplerAddressMode rAddressMode;
@property BOOL normalizedCoordinates;
@property float lodMinClamp;
@property float lodMaxClamp;
@property MTLCompareFunction compareFunction;
@property (copy) NSString *label;
@end

/* A sampler that shaders use. */
@protocol MTLSamplerState <NSObject>
@property (readonly) NSString *label;
@property (readonly) id <MTLDevice> device;
@end

#endif
