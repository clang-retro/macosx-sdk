/*
 * GLKEffectPropertyTransform.h: the transform matrices of an effect.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <GLKit/GLKEffectProperty.h>

/* The modelview and projection matrices of an effect. */
@interface GLKEffectPropertyTransform : GLKEffectProperty

@property(nonatomic, assign) GLKMatrix4 modelviewMatrix;
@property(nonatomic, assign) GLKMatrix4 projectionMatrix;
@property(nonatomic, readonly) GLKMatrix3 normalMatrix;

@end
