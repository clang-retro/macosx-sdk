/*
 * SKView.h: a view that shows a SpriteKit scene.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SpriteKitBase.h>

@class SKNode, SKScene, SKTexture, SKTransition;

@interface SKView : NSView
@property (nonatomic, getter=isPaused) BOOL paused;
@property (nonatomic) BOOL showsFPS;
@property (nonatomic) BOOL showsDrawCount;
@property (nonatomic) BOOL showsNodeCount;
@property (nonatomic) BOOL showsQuadCount;
@property (nonatomic) BOOL showsPhysics;
@property (nonatomic) BOOL showsFields;
@property (nonatomic, getter=isAsynchronous) BOOL asynchronous;
@property (nonatomic) BOOL allowsTransparency;
@property (nonatomic) BOOL ignoresSiblingOrder;
@property (nonatomic) BOOL shouldCullNonVisibleNodes;
@property (nonatomic) NSInteger preferredFramesPerSecond;
@property (nonatomic, readonly) SKScene *scene;
- (void)presentScene:(SKScene *)scene;
- (void)presentScene:(SKScene *)scene transition:(SKTransition *)transition;
- (SKTexture *)textureFromNode:(SKNode *)node;
- (SKTexture *)textureFromNode:(SKNode *)node crop:(CGRect)crop;
- (CGPoint)convertPoint:(CGPoint)point toScene:(SKScene *)scene;
- (CGPoint)convertPoint:(CGPoint)point fromScene:(SKScene *)scene;
@end
