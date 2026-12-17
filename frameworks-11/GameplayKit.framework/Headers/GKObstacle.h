/*
 * GKObstacle.h: the obstacles that agents and obstacle graphs avoid.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

@interface GKObstacle : NSObject
@end

/* A circle in two dimensions. */
@interface GKCircleObstacle : GKObstacle
@property (nonatomic) float radius;
@property (nonatomic) vector_float2 position;
+ (instancetype)obstacleWithRadius:(float)radius;
- (instancetype)initWithRadius:(float)radius;
@end

/* A polygon in two dimensions. */
@interface GKPolygonObstacle : GKObstacle <NSSecureCoding>
@property (nonatomic, readonly) NSUInteger vertexCount;
+ (instancetype)obstacleWithPoints:(vector_float2 *)points count:(size_t)numPoints;
- (instancetype)initWithPoints:(vector_float2 *)points count:(size_t)numPoints;
- (vector_float2)vertexAtIndex:(NSUInteger)index;
@end
