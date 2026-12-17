/*
 * GKEntity.h: an object of a game that gets its behavior from its
 * components.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

@class GKComponent;

@interface GKEntity : NSObject <NSCopying, NSSecureCoding>
+ (instancetype)entity;
- (instancetype)init;
- (void)updateWithDeltaTime:(NSTimeInterval)seconds;
@property (nonatomic, readonly, retain) NSArray *components;
- (void)addComponent:(GKComponent *)component;
- (void)removeComponentForClass:(Class)componentClass;
- (GKComponent *)componentForClass:(Class)componentClass;
@end
