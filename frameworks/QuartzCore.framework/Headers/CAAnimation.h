/*
 * CAAnimation.h: the animations of Core Animation layers (10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

@class CAMediaTimingFunction;

/* The abstract class of all animations. */
@interface CAAnimation : NSObject <NSCoding, NSCopying, CAMediaTiming, CAAction> {
@private
	void *_attr;
	uint32_t _flags;
}
+ (id)animation;
+ (id)defaultValueForKey:(NSString *)key;
- (BOOL)shouldArchiveValueForKey:(NSString *)key;
- (CAMediaTimingFunction *)timingFunction;
- (void)setTimingFunction:(CAMediaTimingFunction *)f;
- (id)delegate;
- (void)setDelegate:(id)d;
- (BOOL)isRemovedOnCompletion;
- (void)setRemovedOnCompletion:(BOOL)flag;
@end

/* The methods of the delegate of an animation. */
@interface NSObject (CAAnimationDelegate)
- (void)animationDidStart:(CAAnimation *)anim;
- (void)animationDidStop:(CAAnimation *)anim finished:(BOOL)flag;
@end

/* An animation of one property of a layer, named by its key path. */
@interface CAPropertyAnimation : CAAnimation
+ (id)animationWithKeyPath:(NSString *)path;
- (NSString *)keyPath;
- (void)setKeyPath:(NSString *)path;
- (BOOL)isAdditive;
- (void)setAdditive:(BOOL)flag;
- (BOOL)isCumulative;
- (void)setCumulative:(BOOL)flag;
@end

/* An animation from one value to another. */
@interface CABasicAnimation : CAPropertyAnimation
- (id)fromValue;
- (void)setFromValue:(id)v;
- (id)toValue;
- (void)setToValue:(id)v;
- (id)byValue;
- (void)setByValue:(id)v;
@end

/* An animation through a list of values or along a path. */
@interface CAKeyframeAnimation : CAPropertyAnimation
- (NSArray *)values;
- (void)setValues:(NSArray *)v;
- (CGPathRef)path;
- (void)setPath:(CGPathRef)p;
- (NSArray *)keyTimes;
- (void)setKeyTimes:(NSArray *)t;
- (NSArray *)timingFunctions;
- (void)setTimingFunctions:(NSArray *)f;
- (NSString *)calculationMode;
- (void)setCalculationMode:(NSString *)m;
- (NSString *)rotationMode;
- (void)setRotationMode:(NSString *)m;
@end

/* The values of calculationMode and rotationMode. */
CA_EXTERN NSString *const kCAAnimationLinear AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAAnimationDiscrete AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAAnimationPaced AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAAnimationRotateAuto AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAAnimationRotateAutoReverse AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A transition between two states of a layer. */
@interface CATransition : CAAnimation
- (NSString *)type;
- (void)setType:(NSString *)t;
- (NSString *)subtype;
- (void)setSubtype:(NSString *)t;
- (float)startProgress;
- (void)setStartProgress:(float)p;
- (float)endProgress;
- (void)setEndProgress:(float)p;
- (id)filter;
- (void)setFilter:(id)f;
@end

/* The values of type and subtype of a transition. */
CA_EXTERN NSString *const kCATransitionFade AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATransitionMoveIn AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATransitionPush AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATransitionReveal AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATransitionFromRight AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATransitionFromLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATransitionFromTop AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATransitionFromBottom AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A group of animations that run together. */
@interface CAAnimationGroup : CAAnimation
- (NSArray *)animations;
- (void)setAnimations:(NSArray *)a;
@end

#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The calculation modes of 10.7 for keyframe animations: Catmull-Rom
   splines, and splines at a constant speed. */
CA_EXTERN NSString *const kCAAnimationCubic AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
CA_EXTERN NSString *const kCAAnimationCubicPaced AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
