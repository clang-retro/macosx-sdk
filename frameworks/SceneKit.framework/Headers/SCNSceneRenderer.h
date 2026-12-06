/*
 * SCNSceneRenderer.h: the protocol of the objects that draw scenes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>

@class SCNScene, SCNNode;
@protocol SCNSceneRendererDelegate;

/* An object that draws a scene. */
@protocol SCNSceneRenderer <NSObject>
@required
@property(nonatomic, retain) SCNScene *scene;
@property(nonatomic) CFTimeInterval currentTime;
@property(nonatomic, assign) id <SCNSceneRendererDelegate> delegate;
@property(nonatomic, retain) SCNNode *pointOfView;
@property(nonatomic) BOOL autoenablesDefaultLighting;
@property(nonatomic) BOOL jitteringEnabled;
@property(nonatomic, getter=isPlaying) BOOL playing;
@property(nonatomic) BOOL loops;
@property(nonatomic, readonly) void *context;
- (NSArray *)hitTest:(CGPoint)thePoint options:(NSDictionary *)options;
@end

/* The delegate of a scene renderer. */
@protocol SCNSceneRendererDelegate <NSObject>
@optional
- (void)renderer:(id <SCNSceneRenderer>)aRenderer willRenderScene:(SCNScene *)scene atTime:(NSTimeInterval)time;
- (void)renderer:(id <SCNSceneRenderer>)aRenderer didRenderScene:(SCNScene *)scene atTime:(NSTimeInterval)time;
@end
