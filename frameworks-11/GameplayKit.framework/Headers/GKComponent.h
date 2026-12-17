/*
 * GKComponent.h: a part of the behavior of an entity, and a system
 * that updates all the components of one class.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

@class GKEntity;

@interface GKComponent : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly, weak) GKEntity *entity;
- (void)updateWithDeltaTime:(NSTimeInterval)seconds;
- (void)didAddToEntity;
- (void)willRemoveFromEntity;
@end

@interface GKComponentSystem : NSObject <NSFastEnumeration>
@property (nonatomic, readonly) Class componentClass;
@property (nonatomic, readonly, retain) NSArray *components;
- (id)objectAtIndexedSubscript:(NSUInteger)idx;
- (instancetype)initWithComponentClass:(Class)cls;
- (void)addComponent:(GKComponent *)component;
- (void)addComponentWithEntity:(GKEntity *)entity;
- (void)removeComponentWithEntity:(GKEntity *)entity;
- (void)removeComponent:(GKComponent *)component;
- (void)updateWithDeltaTime:(NSTimeInterval)seconds;
- (Class)classForGenericArgumentAtIndex:(NSUInteger)index;
@end
