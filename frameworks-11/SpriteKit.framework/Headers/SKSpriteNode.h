/*
 * SKSpriteNode.h: a node that draws a texture or a colored rectangle.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKNode.h>

@class SKTexture;

@interface SKSpriteNode : SKNode
+ (instancetype)spriteNodeWithTexture:(SKTexture *)texture size:(CGSize)size;
+ (instancetype)spriteNodeWithTexture:(SKTexture *)texture;
+ (instancetype)spriteNodeWithTexture:(SKTexture *)texture normalMap:(SKTexture *)normalMap;
+ (instancetype)spriteNodeWithImageNamed:(NSString *)name;
+ (instancetype)spriteNodeWithImageNamed:(NSString *)name normalMapped:(BOOL)generateNormalMap;
+ (instancetype)spriteNodeWithColor:(SKColor *)color size:(CGSize)size;
- (instancetype)initWithTexture:(SKTexture *)texture color:(SKColor *)color size:(CGSize)size;
- (instancetype)initWithTexture:(SKTexture *)texture;
- (instancetype)initWithImageNamed:(NSString *)name;
- (instancetype)initWithColor:(SKColor *)color size:(CGSize)size;
- (void)scaleToSize:(CGSize)size;
@property (nonatomic, retain) SKTexture *texture;
@property (nonatomic, retain) SKTexture *normalTexture;
@property (nonatomic) uint32_t lightingBitMask;
@property (nonatomic) uint32_t shadowCastBitMask;
@property (nonatomic) uint32_t shadowedBitMask;
@property (nonatomic) CGRect centerRect;
@property (nonatomic) CGFloat colorBlendFactor;
@property (nonatomic, retain) SKColor *color;
@property (nonatomic) SKBlendMode blendMode;
@property (nonatomic) CGPoint anchorPoint;
@property (nonatomic) CGSize size;
@end
