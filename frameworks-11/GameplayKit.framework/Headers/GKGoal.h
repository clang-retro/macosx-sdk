/*
 * GKGoal.h: a goal that changes the movement of an agent.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

@class GKAgent, GKPath;

@interface GKGoal : NSObject <NSCopying>
+ (instancetype)goalToSeekAgent:(GKAgent *)agent;
+ (instancetype)goalToFleeAgent:(GKAgent *)agent;
+ (instancetype)goalToAvoidObstacles:(NSArray *)obstacles maxPredictionTime:(NSTimeInterval)maxPredictionTime;
+ (instancetype)goalToAvoidAgents:(NSArray *)agents maxPredictionTime:(NSTimeInterval)maxPredictionTime;
+ (instancetype)goalToSeparateFromAgents:(NSArray *)agents maxDistance:(float)maxDistance
		maxAngle:(float)maxAngle;
+ (instancetype)goalToAlignWithAgents:(NSArray *)agents maxDistance:(float)maxDistance
		maxAngle:(float)maxAngle;
+ (instancetype)goalToCohereWithAgents:(NSArray *)agents maxDistance:(float)maxDistance
		maxAngle:(float)maxAngle;
+ (instancetype)goalToReachTargetSpeed:(float)targetSpeed;
+ (instancetype)goalToWander:(float)speed;
+ (instancetype)goalToInterceptAgent:(GKAgent *)target maxPredictionTime:(NSTimeInterval)maxPredictionTime;
+ (instancetype)goalToFollowPath:(GKPath *)path maxPredictionTime:(NSTimeInterval)maxPredictionTime
		forward:(BOOL)forward;
+ (instancetype)goalToStayOnPath:(GKPath *)path maxPredictionTime:(NSTimeInterval)maxPredictionTime;
@end
