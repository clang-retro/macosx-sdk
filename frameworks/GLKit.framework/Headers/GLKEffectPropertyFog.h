/*
 * GLKEffectPropertyFog.h: the fog of an effect.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <GLKit/GLKEffectProperty.h>

/* How the fog changes with the distance. */
enum {
	GLKFogModeExp = 0,
	GLKFogModeExp2,
	GLKFogModeLinear
};
typedef GLint GLKFogMode;

/* The fog. */
@interface GLKEffectPropertyFog : GLKEffectProperty

@property(nonatomic, assign) GLboolean enabled;
@property(nonatomic, assign) GLint mode;
@property(nonatomic, assign) GLKVector4 color;
@property(nonatomic, assign) GLfloat density;
@property(nonatomic, assign) GLfloat start;
@property(nonatomic, assign) GLfloat end;

@end
