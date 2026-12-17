/*
 * SKEffectNode.h: a node that draws its children into a buffer and
 * applies a Core Image filter to it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKNode.h>

@class CIFilter;

@interface SKEffectNode : SKNode
@property (nonatomic, retain) CIFilter *filter;
@property (nonatomic) BOOL shouldCenterFilter;
@property (nonatomic) BOOL shouldEnableEffects;
@property (nonatomic) BOOL shouldRasterize;
@property (nonatomic) SKBlendMode blendMode;
@end
