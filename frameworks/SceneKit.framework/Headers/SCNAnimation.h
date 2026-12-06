/*
 * SCNAnimation.h: the protocol of the objects that have animations.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>

/* An object that can have Core Animation animations. */
@protocol SCNAnimatable <NSObject>
- (void)addAnimation:(CAAnimation *)animation forKey:(NSString *)key;
- (void)removeAllAnimations;
- (void)removeAnimationForKey:(NSString *)key;
- (NSArray *)animationKeys;
- (CAAnimation *)animationForKey:(NSString *)key;
@end
