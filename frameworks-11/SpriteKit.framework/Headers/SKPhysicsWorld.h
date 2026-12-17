/*
 * SKPhysicsWorld.h: the physics simulation of a scene, and the contacts
 * between bodies.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SpriteKitBase.h>

@class SKPhysicsBody;

/* A contact between two physics bodies. */
@interface SKPhysicsContact : NSObject
@property (nonatomic, readonly) SKPhysicsBody *bodyA;
@property (nonatomic, readonly) SKPhysicsBody *bodyB;
@property (nonatomic, readonly) CGPoint contactPoint;
@property (nonatomic, readonly) CGVector contactNormal;
@property (nonatomic, readonly) CGFloat collisionImpulse;
@end

/* The object that gets the start and the end of contacts. */
@protocol SKPhysicsContactDelegate <NSObject>
@optional
- (void)didBeginContact:(SKPhysicsContact *)contact;
- (void)didEndContact:(SKPhysicsContact *)contact;
@end

@interface SKPhysicsWorld : NSObject <NSSecureCoding>
@property (nonatomic) CGVector gravity;
@property (nonatomic) CGFloat speed;
@property (nonatomic, assign) id <SKPhysicsContactDelegate> contactDelegate;
- (SKPhysicsBody *)bodyAtPoint:(CGPoint)point;
- (SKPhysicsBody *)bodyInRect:(CGRect)rect;
- (void)enumerateBodiesAtPoint:(CGPoint)point
		usingBlock:(void (^)(SKPhysicsBody *body, BOOL *stop))block;
- (void)enumerateBodiesInRect:(CGRect)rect
		usingBlock:(void (^)(SKPhysicsBody *body, BOOL *stop))block;
- (void)enumerateBodiesAlongRayStart:(CGPoint)start end:(CGPoint)end
		usingBlock:(void (^)(SKPhysicsBody *body, CGPoint point, CGVector normal, BOOL *stop))block;
@end
