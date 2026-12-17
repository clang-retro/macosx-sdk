/*
 * GKAgent.h: a component that moves an entity with a behavior.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GKComponent.h>

@class GKAgent, GKBehavior;

/* The object that syncs an agent with the visual object of a game. */
@protocol GKAgentDelegate <NSObject>
@optional
- (void)agentWillUpdate:(GKAgent *)agent;
- (void)agentDidUpdate:(GKAgent *)agent;
@end

@interface GKAgent : GKComponent <NSSecureCoding>
@property (nonatomic, weak) id <GKAgentDelegate> delegate;
@property (nonatomic, retain) GKBehavior *behavior;
@property (nonatomic) float mass;
@property (nonatomic) float radius;
@property (nonatomic, readonly) float speed;
@property (nonatomic) float maxAcceleration;
@property (nonatomic) float maxSpeed;
@end

/* An agent in two dimensions. */
@interface GKAgent2D : GKAgent <NSSecureCoding>
@property (nonatomic) vector_float2 position;
@property (nonatomic, readonly) vector_float2 velocity;
@property (nonatomic) float rotation;
- (void)updateWithDeltaTime:(NSTimeInterval)seconds;
@end

/* An agent in three dimensions (10.13). */
@interface GKAgent3D : GKAgent
@property (nonatomic) vector_float3 position;
@property (nonatomic, readonly) vector_float3 velocity;
@property (nonatomic) BOOL rightHanded;
@property (nonatomic) matrix_float3x3 rotation;
- (void)updateWithDeltaTime:(NSTimeInterval)seconds;
@end
