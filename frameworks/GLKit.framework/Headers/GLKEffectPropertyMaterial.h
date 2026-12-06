/*
 * GLKEffectPropertyMaterial.h: the material of an effect.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <GLKit/GLKEffectProperty.h>

/* The colors of the surface of a material. */
@interface GLKEffectPropertyMaterial : GLKEffectProperty

@property(nonatomic, assign) GLKVector4 ambientColor;
@property(nonatomic, assign) GLKVector4 diffuseColor;
@property(nonatomic, assign) GLKVector4 specularColor;
@property(nonatomic, assign) GLKVector4 emissiveColor;
@property(nonatomic, assign) GLfloat shininess;

@end
