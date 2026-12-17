/*
 * SKTexture.h: an image that sprites and shapes draw.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SpriteKitBase.h>

@class CIFilter;

/* How SpriteKit samples a texture that it scales. */
enum {
	SKTextureFilteringNearest = 0,
	SKTextureFilteringLinear = 1
};
typedef NSInteger SKTextureFilteringMode;

@interface SKTexture : NSObject <NSCopying, NSSecureCoding>

+ (SKTexture *)textureWithImageNamed:(NSString *)name;
+ (SKTexture *)textureWithRect:(CGRect)rect inTexture:(SKTexture *)texture;
+ (SKTexture *)textureWithCGImage:(CGImageRef)image;
+ (SKTexture *)textureWithImage:(NSImage *)image;
+ (SKTexture *)textureWithData:(NSData *)pixelData size:(CGSize)size;
+ (SKTexture *)textureWithData:(NSData *)pixelData size:(CGSize)size flipped:(BOOL)flipped;
+ (SKTexture *)textureVectorNoiseWithSmoothness:(CGFloat)smoothness size:(CGSize)size;
+ (SKTexture *)textureNoiseWithSmoothness:(CGFloat)smoothness size:(CGSize)size grayscale:(BOOL)grayscale;

- (SKTexture *)textureByApplyingCIFilter:(CIFilter *)filter;
- (SKTexture *)textureByGeneratingNormalMap;
- (CGRect)textureRect;
- (CGSize)size;
- (CGImageRef)CGImage;

+ (void)preloadTextures:(NSArray *)textures withCompletionHandler:(void (^)(void))completionHandler;
- (void)preloadWithCompletionHandler:(void (^)(void))completionHandler;

@property (nonatomic) SKTextureFilteringMode filteringMode;
@property (nonatomic) BOOL usesMipmaps;

@end
