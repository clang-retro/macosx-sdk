/*
 * MDLTexture.h: textures that Model I/O loads from files or makes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLTypes.h>
#import <CoreGraphics/CoreGraphics.h>

/* The format of the texels of a texture. */
enum {
	MDLTextureChannelEncodingUInt8 = 1,
	MDLTextureChannelEncodingUint8 = 1,
	MDLTextureChannelEncodingUInt16 = 2,
	MDLTextureChannelEncodingUint16 = 2,
	MDLTextureChannelEncodingUInt24 = 3,
	MDLTextureChannelEncodingUint24 = 3,
	MDLTextureChannelEncodingUInt32 = 4,
	MDLTextureChannelEncodingUint32 = 4,
	MDLTextureChannelEncodingFloat16 = 0x102,
	MDLTextureChannelEncodingFloat16SR = 0x302,
	MDLTextureChannelEncodingFloat32 = 0x104
};
typedef NSInteger MDLTextureChannelEncoding;

@interface MDLTexture : NSObject <MDLNamed>

+ (instancetype)textureNamed:(NSString *)name;
+ (instancetype)textureNamed:(NSString *)name bundle:(NSBundle *)bundleOrNil;
+ (instancetype)textureCubeWithImagesNamed:(NSArray *)names;

- (instancetype)initWithData:(NSData *)pixelData topLeftOrigin:(BOOL)topLeftOrigin
		name:(NSString *)name dimensions:(vector_int2)dimensions rowStride:(NSInteger)rowStride
		channelCount:(NSUInteger)channelCount
		channelEncoding:(MDLTextureChannelEncoding)channelEncoding isCube:(BOOL)isCube;

- (BOOL)writeToURL:(NSURL *)URL;
- (BOOL)writeToURL:(NSURL *)nsurl type:(CFStringRef)type;
- (CGImageRef)imageFromTexture;
- (NSData *)texelDataWithTopLeftOrigin;
- (NSData *)texelDataWithBottomLeftOrigin;

@property (nonatomic, readonly) vector_int2 dimensions;
@property (nonatomic, readonly) NSInteger rowStride;
@property (nonatomic, readonly) NSUInteger channelCount;
@property (nonatomic, readonly) NSUInteger mipLevelCount;
@property (nonatomic, readonly) MDLTextureChannelEncoding channelEncoding;
@property (nonatomic) BOOL isCube;
@property (nonatomic) BOOL hasAlphaValues;
@property (nonatomic, copy) NSString *name;

@end

/* A texture that loads its data from a URL when it is first used. */
@interface MDLURLTexture : MDLTexture
- (instancetype)initWithURL:(NSURL *)URL name:(NSString *)name;
@property (nonatomic, copy) NSURL *URL;
@end

/* A texture with a checkerboard pattern. */
@interface MDLCheckerboardTexture : MDLTexture
- (instancetype)initWithDivisions:(float)divisions name:(NSString *)name
		dimensions:(vector_int2)dimensions channelCount:(int)channelCount
		channelEncoding:(MDLTextureChannelEncoding)channelEncoding
		color1:(CGColorRef)color1 color2:(CGColorRef)color2;
@property (nonatomic, assign) float divisions;
@end
