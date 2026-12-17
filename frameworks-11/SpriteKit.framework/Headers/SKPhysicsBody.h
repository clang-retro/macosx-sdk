/*
 * SKPhysicsBody.h: the physical body of a node: its shape, mass and
 * forces.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SpriteKitBase.h>

@class SKNode, SKTexture;

@interface SKPhysicsBody : NSObject <NSCopying, NSSecureCoding>

+ (SKPhysicsBody *)bodyWithCircleOfRadius:(CGFloat)r;
+ (SKPhysicsBody *)bodyWithCircleOfRadius:(CGFloat)r center:(CGPoint)center;
+ (SKPhysicsBody *)bodyWithRectangleOfSize:(CGSize)s;
+ (SKPhysicsBody *)bodyWithRectangleOfSize:(CGSize)s center:(CGPoint)center;
+ (SKPhysicsBody *)bodyWithPolygonFromPath:(CGPathRef)path;
+ (SKPhysicsBody *)bodyWithEdgeFromPoint:(CGPoint)p1 toPoint:(CGPoint)p2;
+ (SKPhysicsBody *)bodyWithEdgeChainFromPath:(CGPathRef)path;
+ (SKPhysicsBody *)bodyWithEdgeLoopFromPath:(CGPathRef)path;
+ (SKPhysicsBody *)bodyWithEdgeLoopFromRect:(CGRect)rect;
+ (SKPhysicsBody *)bodyWithTexture:(SKTexture *)texture size:(CGSize)size;
+ (SKPhysicsBody *)bodyWithBodies:(NSArray *)bodies;

@property (nonatomic, getter=isDynamic) BOOL dynamic;
@property (nonatomic) BOOL usesPreciseCollisionDetection;
@property (nonatomic) BOOL allowsRotation;
@property (nonatomic) BOOL pinned;
@property (nonatomic, getter=isResting) BOOL resting;
@property (nonatomic) CGFloat friction;
@property (nonatomic) CGFloat charge;
@property (nonatomic) CGFloat restitution;
@property (nonatomic) CGFloat linearDamping;
@property (nonatomic) CGFloat angularDamping;
@property (nonatomic) CGFloat density;
@property (nonatomic) CGFloat mass;
@property (nonatomic, readonly) CGFloat area;
@property (nonatomic) BOOL affectedByGravity;
@property (nonatomic) uint32_t categoryBitMask;
@property (nonatomic) uint32_t collisionBitMask;
@property (nonatomic) uint32_t contactTestBitMask;
@property (nonatomic, readonly, weak) SKNode *node;
@property (nonatomic) CGVector velocity;
@property (nonatomic) CGFloat angularVelocity;
@property (nonatomic, readonly) NSArray *joints;

- (void)applyForce:(CGVector)force;
- (void)applyForce:(CGVector)force atPoint:(CGPoint)point;
- (void)applyTorque:(CGFloat)torque;
- (void)applyImpulse:(CGVector)impulse;
- (void)applyImpulse:(CGVector)impulse atPoint:(CGPoint)point;
- (void)applyAngularImpulse:(CGFloat)impulse;
- (NSArray *)allContactedBodies;

@end
