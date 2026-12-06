/*
 * SCNLayer.h: a Core Animation layer that shows a scene.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SCNSceneRenderer.h>

/* A layer that draws a scene with OpenGL. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNLayer : CAOpenGLLayer <SCNSceneRenderer>
@property(nonatomic, retain) SCNScene *scene;
@end
