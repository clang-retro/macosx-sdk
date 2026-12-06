/*
 * GLKSkyboxEffect.h: an effect that draws a cube map around the scene.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <Foundation/Foundation.h>
#import <GLKit/GLKNamedEffect.h>
#import <GLKit/GLKEffectPropertyTransform.h>
#import <GLKit/GLKEffectPropertyTexture.h>

/* Draws a cube map as the background of the scene. */
@interface GLKSkyboxEffect : NSObject <GLKNamedEffect>

- (void)prepareToDraw;
- (void)draw;

@property(nonatomic, assign) GLKVector3 center;
@property(nonatomic, assign) GLfloat xSize;
@property(nonatomic, assign) GLfloat ySize;
@property(nonatomic, assign) GLfloat zSize;
@property(nonatomic, readonly) GLKEffectPropertyTexture *textureCubeMap;
@property(nonatomic, readonly) GLKEffectPropertyTransform *transform;
@property(nonatomic, copy) NSString *label;

@end
