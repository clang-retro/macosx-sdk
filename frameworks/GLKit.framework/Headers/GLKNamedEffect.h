/*
 * GLKNamedEffect.h: the protocol of a GLKit effect.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <Foundation/Foundation.h>

/* An effect that prepares the OpenGL state to draw. */
@protocol GLKNamedEffect
@required
/* Bind the shaders and set the uniforms of the effect. */
- (void)prepareToDraw;
@end
