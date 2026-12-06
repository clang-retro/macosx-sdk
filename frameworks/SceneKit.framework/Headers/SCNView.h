/*
 * SCNView.h: a view that shows a scene.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <AppKit/AppKit.h>
#import <SceneKit/SCNSceneRenderer.h>

/* A view that draws a scene with OpenGL. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNView : NSView <SCNSceneRenderer>

- (id)initWithFrame:(NSRect)frame options:(NSDictionary *)options;

@property(nonatomic, retain) SCNScene *scene;
@property(nonatomic, copy) NSColor *backgroundColor;
@property(nonatomic) BOOL allowsCameraControl;
@property(nonatomic, retain) NSOpenGLContext *openGLContext;
@property(nonatomic, retain) NSOpenGLPixelFormat *pixelFormat;

- (IBAction)play:(id)sender;
- (IBAction)pause:(id)sender;
- (IBAction)stop:(id)sender;

@end
