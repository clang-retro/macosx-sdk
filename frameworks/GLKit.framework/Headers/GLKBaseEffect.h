/*
 * GLKBaseEffect.h: an effect that is like the fixed-function pipeline of OpenGL.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <Foundation/Foundation.h>
#import <GLKit/GLKNamedEffect.h>
#import <GLKit/GLKEffectPropertyTransform.h>
#import <GLKit/GLKEffectPropertyLight.h>
#import <GLKit/GLKEffectPropertyMaterial.h>
#import <GLKit/GLKEffectPropertyTexture.h>
#import <GLKit/GLKEffectPropertyFog.h>

/* The vertex attributes that the effects use. */
enum {
	GLKVertexAttribPosition,
	GLKVertexAttribNormal,
	GLKVertexAttribColor,
	GLKVertexAttribTexCoord0,
	GLKVertexAttribTexCoord1
};
typedef GLint GLKVertexAttrib;

/* An effect with lights, a material, textures and fog. */
@interface GLKBaseEffect : NSObject <GLKNamedEffect>

- (void)prepareToDraw;

@property(nonatomic, assign) GLboolean colorMaterialEnabled;
@property(nonatomic, assign) GLboolean lightModelTwoSided;
@property(nonatomic, assign) GLboolean useConstantColor;
@property(nonatomic, readonly) GLKEffectPropertyTransform *transform;
@property(nonatomic, readonly) GLKEffectPropertyLight *light0;
@property(nonatomic, readonly) GLKEffectPropertyLight *light1;
@property(nonatomic, readonly) GLKEffectPropertyLight *light2;
@property(nonatomic, assign) GLKLightingType lightingType;
@property(nonatomic, assign) GLKVector4 lightModelAmbientColor;
@property(nonatomic, readonly) GLKEffectPropertyMaterial *material;
@property(nonatomic, readonly) GLKEffectPropertyTexture *texture2d0;
@property(nonatomic, readonly) GLKEffectPropertyTexture *texture2d1;
@property(nonatomic, copy) NSArray *textureOrder;
@property(nonatomic, assign) GLKVector4 constantColor;
@property(nonatomic, readonly) GLKEffectPropertyFog *fog;
@property(nonatomic, copy) NSString *label;

@end
