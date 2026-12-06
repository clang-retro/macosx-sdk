/*
 * SCNRenderer.h: an object that draws a scene into an OpenGL context.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SCNSceneRenderer.h>

/* Draws a scene into the OpenGL context of the application. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNRenderer : NSObject <SCNSceneRenderer>

+ (SCNRenderer *)rendererWithContext:(CGLContextObj)context options:(NSDictionary *)options;

@property(nonatomic, retain) SCNScene *scene;

- (void)render;

@end
