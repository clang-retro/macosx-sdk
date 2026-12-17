/*
 * MTKTextureLoader.h: make Metal textures from image files and image
 * data (10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MetalKit documentation.
 */
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <MetalKit/MTKDefines.h>

/* The error domain and the userInfo key of texture loader errors. */
MTK_EXTERN NSString * const MTKTextureLoaderErrorDomain;
MTK_EXTERN NSString * const MTKTextureLoaderErrorKey;

/* The keys of the options dictionary. */
typedef NSString *MTKTextureLoaderOption;
MTK_EXTERN MTKTextureLoaderOption const MTKTextureLoaderOptionAllocateMipmaps;
MTK_EXTERN MTKTextureLoaderOption const MTKTextureLoaderOptionGenerateMipmaps;
MTK_EXTERN MTKTextureLoaderOption const MTKTextureLoaderOptionSRGB;
MTK_EXTERN MTKTextureLoaderOption const MTKTextureLoaderOptionTextureUsage;
MTK_EXTERN MTKTextureLoaderOption const MTKTextureLoaderOptionTextureCPUCacheMode;
MTK_EXTERN MTKTextureLoaderOption const MTKTextureLoaderOptionTextureStorageMode;
MTK_EXTERN MTKTextureLoaderOption const MTKTextureLoaderOptionCubeLayout;
MTK_EXTERN MTKTextureLoaderOption const MTKTextureLoaderOptionOrigin;

/* The values of MTKTextureLoaderOptionCubeLayout. */
typedef NSString *MTKTextureLoaderCubeLayout;
MTK_EXTERN MTKTextureLoaderCubeLayout const MTKTextureLoaderCubeLayoutVertical;

/* The values of MTKTextureLoaderOptionOrigin. */
typedef NSString *MTKTextureLoaderOrigin;
MTK_EXTERN MTKTextureLoaderOrigin const MTKTextureLoaderOriginTopLeft;
MTK_EXTERN MTKTextureLoaderOrigin const MTKTextureLoaderOriginBottomLeft;
MTK_EXTERN MTKTextureLoaderOrigin const MTKTextureLoaderOriginFlippedVertically;

/* The block that gets the texture or the error of an asynchronous load. */
typedef void (^MTKTextureLoaderCallback)(id <MTLTexture> texture, NSError *error);
/* The block that gets the textures and the error of a load of many files. */
typedef void (^MTKTextureLoaderArrayCallback)(NSArray *textures, NSError *error);

@interface MTKTextureLoader : NSObject

@property (nonatomic, readonly) id <MTLDevice> device;

- (instancetype)initWithDevice:(id <MTLDevice>)device;

- (void)newTextureWithContentsOfURL:(NSURL *)URL options:(NSDictionary *)options
		completionHandler:(MTKTextureLoaderCallback)completionHandler;
- (void)newTexturesWithContentsOfURLs:(NSArray *)URLs options:(NSDictionary *)options
		completionHandler:(MTKTextureLoaderArrayCallback)completionHandler;
- (void)newTextureWithData:(NSData *)data options:(NSDictionary *)options
		completionHandler:(MTKTextureLoaderCallback)completionHandler;
- (void)newTextureWithCGImage:(CGImageRef)cgImage options:(NSDictionary *)options
		completionHandler:(MTKTextureLoaderCallback)completionHandler;
- (void)newTextureWithName:(NSString *)name scaleFactor:(CGFloat)scaleFactor
		bundle:(NSBundle *)bundle options:(NSDictionary *)options
		completionHandler:(MTKTextureLoaderCallback)completionHandler;

- (id <MTLTexture>)newTextureWithContentsOfURL:(NSURL *)URL
		options:(NSDictionary *)options error:(NSError **)error;
- (NSArray *)newTexturesWithContentsOfURLs:(NSArray *)URLs
		options:(NSDictionary *)options error:(NSError **)error;
- (id <MTLTexture>)newTextureWithData:(NSData *)data
		options:(NSDictionary *)options error:(NSError **)error;
- (id <MTLTexture>)newTextureWithCGImage:(CGImageRef)cgImage
		options:(NSDictionary *)options error:(NSError **)error;
- (id <MTLTexture>)newTextureWithName:(NSString *)name scaleFactor:(CGFloat)scaleFactor
		bundle:(NSBundle *)bundle options:(NSDictionary *)options error:(NSError **)error;

@end
