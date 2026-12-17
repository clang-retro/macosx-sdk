/*
 * SKEmitterNode.h: a node that makes and draws particles.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKNode.h>

@class SKAction, SKTexture;

/* The order in which SpriteKit draws the particles. */
enum {
	SKParticleRenderOrderOldestLast = 0,
	SKParticleRenderOrderOldestFirst = 1,
	SKParticleRenderOrderDontCare = 2
};
typedef NSUInteger SKParticleRenderOrder;

@interface SKEmitterNode : SKNode
- (void)advanceSimulationTime:(NSTimeInterval)sec;
- (void)resetSimulation;
@property (nonatomic, retain) SKTexture *particleTexture;
@property (nonatomic) SKBlendMode particleBlendMode;
@property (nonatomic, retain) SKColor *particleColor;
@property (nonatomic) CGFloat particleBirthRate;
@property (nonatomic) NSUInteger numParticlesToEmit;
@property (nonatomic) CGFloat particleLifetime;
@property (nonatomic) CGFloat particleLifetimeRange;
@property (nonatomic) CGPoint particlePosition;
@property (nonatomic) CGVector particlePositionRange;
@property (nonatomic) CGFloat particleSpeed;
@property (nonatomic) CGFloat particleSpeedRange;
@property (nonatomic) CGFloat emissionAngle;
@property (nonatomic) CGFloat emissionAngleRange;
@property (nonatomic) CGFloat xAcceleration;
@property (nonatomic) CGFloat yAcceleration;
@property (nonatomic) CGFloat particleAlpha;
@property (nonatomic) CGFloat particleAlphaRange;
@property (nonatomic) CGFloat particleAlphaSpeed;
@property (nonatomic) CGFloat particleScale;
@property (nonatomic) CGFloat particleScaleRange;
@property (nonatomic) CGFloat particleScaleSpeed;
@property (nonatomic) CGFloat particleRotation;
@property (nonatomic) CGFloat particleRotationRange;
@property (nonatomic) CGFloat particleRotationSpeed;
@property (nonatomic) CGSize particleSize;
@property (nonatomic, copy) SKAction *particleAction;
@property (nonatomic, weak) SKNode *targetNode;
@property (nonatomic) SKParticleRenderOrder particleRenderOrder;
@end
