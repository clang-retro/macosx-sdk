/*
 * GLKReflectionMapEffect.h: an effect that adds the reflection of a cube map.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <GLKit/GLKBaseEffect.h>

/* A base effect with a reflection of a cube map. */
@interface GLKReflectionMapEffect : GLKBaseEffect <GLKNamedEffect>

- (void)prepareToDraw;

@property(nonatomic, readonly) GLKEffectPropertyTexture *textureCubeMap;
@property(nonatomic, assign) GLKMatrix3 matrix;

@end
