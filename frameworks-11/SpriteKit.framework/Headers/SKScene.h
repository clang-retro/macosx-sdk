/*
 * SKScene.h: the root node of the content that an SKView shows. The
 * scene runs the frame loop: update, actions, physics and constraints.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKEffectNode.h>

@class SKCameraNode, SKPhysicsWorld, SKScene, SKView;

/* How a scene fits in its view. */
enum {
	SKSceneScaleModeFill = 0,
	SKSceneScaleModeAspectFill = 1,
	SKSceneScaleModeAspectFit = 2,
	SKSceneScaleModeResizeFill = 3
};
typedef NSInteger SKSceneScaleMode;

/* The object that gets the steps of the frame loop of a scene (10.10). */
@protocol SKSceneDelegate <NSObject>
@optional
- (void)update:(NSTimeInterval)currentTime forScene:(SKScene *)scene;
- (void)didEvaluateActionsForScene:(SKScene *)scene;
- (void)didSimulatePhysicsForScene:(SKScene *)scene;
- (void)didApplyConstraintsForScene:(SKScene *)scene;
- (void)didFinishUpdateForScene:(SKScene *)scene;
@end

@interface SKScene : SKEffectNode

+ (instancetype)sceneWithSize:(CGSize)size;
- (instancetype)initWithSize:(CGSize)size;

@property (nonatomic) CGSize size;
@property (nonatomic) SKSceneScaleMode scaleMode;
@property (nonatomic, weak) SKCameraNode *camera;
@property (nonatomic, retain) SKColor *backgroundColor;
@property (nonatomic, weak) id <SKSceneDelegate> delegate;
@property (nonatomic) CGPoint anchorPoint;
@property (nonatomic, readonly) SKPhysicsWorld *physicsWorld;
@property (nonatomic, readonly, weak) SKView *view;

- (CGPoint)convertPointFromView:(CGPoint)point;
- (CGPoint)convertPointToView:(CGPoint)point;

/* The steps of the frame loop. A subclass overrides them. */
- (void)update:(NSTimeInterval)currentTime;
- (void)didEvaluateActions;
- (void)didSimulatePhysics;
- (void)didApplyConstraints;
- (void)didFinishUpdate;
- (void)didMoveToView:(SKView *)view;
- (void)willMoveFromView:(SKView *)view;
- (void)didChangeSize:(CGSize)oldSize;

@end
