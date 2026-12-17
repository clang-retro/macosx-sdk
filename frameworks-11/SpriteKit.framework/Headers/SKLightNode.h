/*
 * SKLightNode.h: a node that lights sprites and casts shadows (10.10).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKNode.h>

@interface SKLightNode : SKNode
@property (nonatomic, getter=isEnabled) BOOL enabled;
@property (nonatomic, retain) SKColor *lightColor;
@property (nonatomic, retain) SKColor *ambientColor;
@property (nonatomic, retain) SKColor *shadowColor;
@property (nonatomic) CGFloat falloff;
@property (nonatomic) uint32_t categoryBitMask;
@end
