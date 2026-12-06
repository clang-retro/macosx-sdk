/*
 * GLKEffectPropertyTexture.h: a texture of an effect.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <GLKit/GLKEffectProperty.h>

/* The texture targets. */
enum {
	GLKTextureTarget2D = GL_TEXTURE_2D,
	GLKTextureTargetCubeMap = GL_TEXTURE_CUBE_MAP,
	GLKTextureTargetCt = 2
};
typedef GLenum GLKTextureTarget;

/* How the texture combines with the color. */
enum {
	GLKTextureEnvModeReplace,
	GLKTextureEnvModeModulate,
	GLKTextureEnvModeDecal
};
typedef GLint GLKTextureEnvMode;

/* A texture. */
@interface GLKEffectPropertyTexture : GLKEffectProperty

@property(nonatomic, assign) GLboolean enabled;
@property(nonatomic, assign) GLuint name;
@property(nonatomic, assign) GLKTextureTarget target;
@property(nonatomic, assign) GLKTextureEnvMode envMode;

@end
