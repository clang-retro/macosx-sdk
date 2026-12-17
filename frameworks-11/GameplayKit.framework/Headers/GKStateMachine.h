/*
 * GKStateMachine.h: a finite state machine and its states.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

@class GKStateMachine;

/* A state. A subclass tells which next states are valid. */
@interface GKState : NSObject
@property (nonatomic, readonly, weak) GKStateMachine *stateMachine;
+ (instancetype)state;
- (instancetype)init;
- (BOOL)isValidNextState:(Class)stateClass;
- (void)didEnterWithPreviousState:(GKState *)previousState;
- (void)updateWithDeltaTime:(NSTimeInterval)seconds;
- (void)willExitWithNextState:(GKState *)nextState;
@end

@interface GKStateMachine : NSObject
@property (nonatomic, readonly) GKState *currentState;
+ (instancetype)stateMachineWithStates:(NSArray *)states;
- (instancetype)initWithStates:(NSArray *)states;
- (void)updateWithDeltaTime:(NSTimeInterval)sec;
- (GKState *)stateForClass:(Class)stateClass;
- (BOOL)canEnterState:(Class)stateClass;
- (BOOL)enterState:(Class)stateClass;
@end
