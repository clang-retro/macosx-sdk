/*
 * CAMediaTiming.h: the timing of layers and animations in Core Animation
 * (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CABase.h>
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The methods of an object with its own time space: a layer or an
 * animation. The time of the object is
 * (parent time - beginTime) * speed + timeOffset. */
@protocol CAMediaTiming
- (CFTimeInterval)beginTime;
- (void)setBeginTime:(CFTimeInterval)t;
- (CFTimeInterval)duration;
- (void)setDuration:(CFTimeInterval)d;
- (float)speed;
- (void)setSpeed:(float)s;
- (CFTimeInterval)timeOffset;
- (void)setTimeOffset:(CFTimeInterval)t;
- (float)repeatCount;
- (void)setRepeatCount:(float)n;
- (CFTimeInterval)repeatDuration;
- (void)setRepeatDuration:(CFTimeInterval)d;
- (BOOL)autoreverses;
- (void)setAutoreverses:(BOOL)flag;
- (NSString *)fillMode;
- (void)setFillMode:(NSString *)mode;
@end

/* The values of fillMode. */
CA_EXTERN NSString *const kCAFillModeForwards AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAFillModeBackwards AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAFillModeBoth AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAFillModeRemoved AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAFillModeFrozen AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif
