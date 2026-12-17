/*
 * GKBehavior.h: a set of goals with weights that together give the
 * movement of an agent.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

@class GKGoal;

@interface GKBehavior : NSObject <NSFastEnumeration, NSCopying>
@property (nonatomic, readonly) NSInteger goalCount;
+ (instancetype)behaviorWithGoal:(GKGoal *)goal weight:(float)weight;
+ (instancetype)behaviorWithGoals:(NSArray *)goals;
+ (instancetype)behaviorWithGoals:(NSArray *)goals andWeights:(NSArray *)weights;
+ (instancetype)behaviorWithWeightedGoals:(NSDictionary *)weightedGoals;
- (void)setWeight:(float)weight forGoal:(GKGoal *)goal;
- (float)weightForGoal:(GKGoal *)goal;
- (void)removeGoal:(GKGoal *)goal;
- (void)removeAllGoals;
- (GKGoal *)objectAtIndexedSubscript:(NSUInteger)idx;
- (NSNumber *)objectForKeyedSubscript:(GKGoal *)goal;
- (void)setObject:(NSNumber *)weight forKeyedSubscript:(GKGoal *)goal;
@end
