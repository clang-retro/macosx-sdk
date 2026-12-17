/*
 * GKPath.h: a path that agents follow.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

@interface GKPath : NSObject
@property (nonatomic, assign) float radius;
@property (nonatomic, readonly) NSUInteger numPoints;
@property (nonatomic, assign, getter=isCyclical) BOOL cyclical;
+ (instancetype)pathWithPoints:(vector_float2 *)points count:(size_t)count radius:(float)radius
		cyclical:(BOOL)cyclical;
- (instancetype)initWithPoints:(vector_float2 *)points count:(size_t)count radius:(float)radius
		cyclical:(BOOL)cyclical;
+ (instancetype)pathWithGraphNodes:(NSArray *)graphNodes radius:(float)radius;
- (instancetype)initWithGraphNodes:(NSArray *)graphNodes radius:(float)radius;
- (vector_float2)float2AtIndex:(NSUInteger)index;
@end
