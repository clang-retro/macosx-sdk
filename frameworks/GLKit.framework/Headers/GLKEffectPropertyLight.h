/*
 * GLKEffectPropertyLight.h: a light of an effect.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <GLKit/GLKEffectProperty.h>
#import <GLKit/GLKEffectPropertyTransform.h>

/* How the effect computes the light. */
enum {
	GLKLightingTypePerVertex,
	GLKLightingTypePerPixel
};
typedef GLint GLKLightingType;

/* A light. */
@interface GLKEffectPropertyLight : GLKEffectProperty

@property(nonatomic, assign) GLboolean enabled;
@property(nonatomic, assign) GLKVector4 position;
@property(nonatomic, assign) GLKVector4 ambientColor;
@property(nonatomic, assign) GLKVector4 diffuseColor;
@property(nonatomic, assign) GLKVector4 specularColor;
@property(nonatomic, assign) GLKVector3 spotDirection;
@property(nonatomic, assign) GLfloat spotExponent;
@property(nonatomic, assign) GLfloat spotCutoff;
@property(nonatomic, assign) GLfloat constantAttenuation;
@property(nonatomic, assign) GLfloat linearAttenuation;
@property(nonatomic, assign) GLfloat quadraticAttenuation;
@property(nonatomic, retain) GLKEffectPropertyTransform *transform;

@end
