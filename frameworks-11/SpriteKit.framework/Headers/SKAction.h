/*
 * SKAction.h: an action that changes a node over time: it moves,
 * turns, scales, fades or animates the node, or runs a block.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SpriteKitBase.h>

@class SKNode, SKTexture;

/* The speed curve of an action. */
enum {
	SKActionTimingLinear = 0,
	SKActionTimingEaseIn = 1,
	SKActionTimingEaseOut = 2,
	SKActionTimingEaseInEaseOut = 3
};
typedef NSInteger SKActionTimingMode;

/* A function that changes the time of an action (0 to 1). */
typedef float (^SKActionTimingFunction)(float time);

@interface SKAction : NSObject <NSCopying, NSSecureCoding>

@property (nonatomic) NSTimeInterval duration;
@property (nonatomic) SKActionTimingMode timingMode;
@property (nonatomic) SKActionTimingFunction timingFunction;
@property (nonatomic) CGFloat speed;

- (SKAction *)reversedAction;

+ (SKAction *)moveByX:(CGFloat)deltaX y:(CGFloat)deltaY duration:(NSTimeInterval)duration;
+ (SKAction *)moveBy:(CGVector)delta duration:(NSTimeInterval)duration;
+ (SKAction *)moveTo:(CGPoint)location duration:(NSTimeInterval)duration;
+ (SKAction *)moveToX:(CGFloat)x duration:(NSTimeInterval)duration;
+ (SKAction *)moveToY:(CGFloat)y duration:(NSTimeInterval)duration;
+ (SKAction *)rotateByAngle:(CGFloat)radians duration:(NSTimeInterval)duration;
+ (SKAction *)rotateToAngle:(CGFloat)radians duration:(NSTimeInterval)duration;
+ (SKAction *)scaleBy:(CGFloat)scale duration:(NSTimeInterval)duration;
+ (SKAction *)scaleTo:(CGFloat)scale duration:(NSTimeInterval)duration;
+ (SKAction *)scaleXTo:(CGFloat)xScale y:(CGFloat)yScale duration:(NSTimeInterval)duration;
+ (SKAction *)resizeToWidth:(CGFloat)width height:(CGFloat)height duration:(NSTimeInterval)duration;
+ (SKAction *)sequence:(NSArray *)actions;
+ (SKAction *)group:(NSArray *)actions;
+ (SKAction *)repeatAction:(SKAction *)action count:(NSUInteger)count;
+ (SKAction *)repeatActionForever:(SKAction *)action;
+ (SKAction *)fadeInWithDuration:(NSTimeInterval)duration;
+ (SKAction *)fadeOutWithDuration:(NSTimeInterval)duration;
+ (SKAction *)fadeAlphaBy:(CGFloat)factor duration:(NSTimeInterval)duration;
+ (SKAction *)fadeAlphaTo:(CGFloat)alpha duration:(NSTimeInterval)duration;
+ (SKAction *)hide;
+ (SKAction *)unhide;
+ (SKAction *)setTexture:(SKTexture *)texture;
+ (SKAction *)animateWithTextures:(NSArray *)textures timePerFrame:(NSTimeInterval)sec;
+ (SKAction *)animateWithTextures:(NSArray *)textures timePerFrame:(NSTimeInterval)sec
		resize:(BOOL)resize restore:(BOOL)restore;
+ (SKAction *)playSoundFileNamed:(NSString *)soundFile waitForCompletion:(BOOL)wait;
+ (SKAction *)colorizeWithColor:(SKColor *)color colorBlendFactor:(CGFloat)colorBlendFactor
		duration:(NSTimeInterval)duration;
+ (SKAction *)followPath:(CGPathRef)path duration:(NSTimeInterval)duration;
+ (SKAction *)followPath:(CGPathRef)path asOffset:(BOOL)offset orientToPath:(BOOL)orient
		duration:(NSTimeInterval)duration;
+ (SKAction *)speedBy:(CGFloat)speed duration:(NSTimeInterval)duration;
+ (SKAction *)speedTo:(CGFloat)speed duration:(NSTimeInterval)duration;
+ (SKAction *)waitForDuration:(NSTimeInterval)duration;
+ (SKAction *)waitForDuration:(NSTimeInterval)duration withRange:(NSTimeInterval)durationRange;
+ (SKAction *)removeFromParent;
+ (SKAction *)performSelector:(SEL)selector onTarget:(id)target;
+ (SKAction *)runBlock:(dispatch_block_t)block;
+ (SKAction *)runBlock:(dispatch_block_t)block queue:(dispatch_queue_t)queue;
+ (SKAction *)runAction:(SKAction *)action onChildWithName:(NSString *)name;
+ (SKAction *)customActionWithDuration:(NSTimeInterval)duration
		actionBlock:(void (^)(SKNode *node, CGFloat elapsedTime))block;
+ (SKAction *)actionNamed:(NSString *)name;

@end
