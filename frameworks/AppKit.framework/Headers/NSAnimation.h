/*
 * NSAnimation.h: a timed animation and the animation of views and
 * windows (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSGraphicsContext, NSString;

/* The rate curve of an animation. */
typedef enum {
	NSAnimationEaseInOut,
	NSAnimationEaseIn,
	NSAnimationEaseOut,
	NSAnimationLinear
} NSAnimationCurve;

/* How an animation runs: on the main thread, blocking or not, or on
   its own thread. */
typedef enum {
	NSAnimationBlocking,
	NSAnimationNonblocking,
	NSAnimationNonblockingThreaded
} NSAnimationBlockingMode;

/* A progress value from 0.0 to 1.0. */
typedef float NSAnimationProgress;

/* Posted when an animation reaches a progress mark. */
APPKIT_EXTERN NSString *NSAnimationProgressMarkNotification;
APPKIT_EXTERN NSString *NSAnimationProgressMark;

/* An animation of a given duration. */
@interface NSAnimation : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSAnimation_reserved[18];
}
- (id)initWithDuration:(NSTimeInterval)duration animationCurve:(NSAnimationCurve)animationCurve;
- (void)startAnimation;
- (void)stopAnimation;
- (BOOL)isAnimating;
- (NSAnimationProgress)currentProgress;
- (void)setCurrentProgress:(NSAnimationProgress)progress;
- (void)setDuration:(NSTimeInterval)duration;
- (NSTimeInterval)duration;
- (NSAnimationBlockingMode)animationBlockingMode;
- (void)setAnimationBlockingMode:(NSAnimationBlockingMode)animationBlockingMode;
- (void)setFrameRate:(float)framesPerSecond;
- (float)frameRate;
- (void)setAnimationCurve:(NSAnimationCurve)curve;
- (NSAnimationCurve)animationCurve;
- (float)currentValue;
- (void)setDelegate:(id)delegate;
- (id)delegate;
- (NSArray *)progressMarks;
- (void)setProgressMarks:(NSArray *)progressMarks;
- (void)addProgressMark:(NSAnimationProgress)progressMark;
- (void)removeProgressMark:(NSAnimationProgress)progressMark;
- (void)startWhenAnimation:(NSAnimation *)animation reachesProgress:(NSAnimationProgress)startProgress;
- (void)stopWhenAnimation:(NSAnimation *)animation reachesProgress:(NSAnimationProgress)stopProgress;
- (void)clearStartAnimation;
- (void)clearStopAnimation;
- (NSArray *)runLoopModesForAnimating;
@end

/* The methods that a delegate of an animation can have. */
@interface NSObject (NSAnimationDelegate)
- (BOOL)animationShouldStart:(NSAnimation *)animation;
- (void)animationDidStop:(NSAnimation *)animation;
- (void)animationDidEnd:(NSAnimation *)animation;
- (float)animation:(NSAnimation *)animation valueForProgress:(NSAnimationProgress)progress;
- (void)animation:(NSAnimation *)animation didReachProgressMark:(NSAnimationProgress)progress;
@end

/* The keys of the dictionaries of a view animation. */
APPKIT_EXTERN NSString *NSViewAnimationTargetKey;
APPKIT_EXTERN NSString *NSViewAnimationStartFrameKey;
APPKIT_EXTERN NSString *NSViewAnimationEndFrameKey;
APPKIT_EXTERN NSString *NSViewAnimationEffectKey;
APPKIT_EXTERN NSString *NSViewAnimationFadeInEffect;
APPKIT_EXTERN NSString *NSViewAnimationFadeOutEffect;

/* An animation of the frames and the visibility of views and
   windows. */
@interface NSViewAnimation : NSAnimation {
@private
	void *_retro_NSViewAnimation_reserved[11];
}
- (id)initWithViewAnimations:(NSArray *)viewAnimations;
- (NSArray *)viewAnimations;
- (void)setViewAnimations:(NSArray *)viewAnimations;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSDictionary;

/* An object with properties that an animator proxy animates (10.5 and
   later). */
@protocol NSAnimatablePropertyContainer
- (id)animator;
- (NSDictionary *)animations;
- (void)setAnimations:(NSDictionary *)dict;
- (id)animationForKey:(NSString *)key;
+ (id)defaultAnimationForKey:(NSString *)key;
@end

/* The keys of the animations that run when a view or window is shown
   or hidden (10.5 and later). */
APPKIT_EXTERN NSString *NSAnimationTriggerOrderIn AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSAnimationTriggerOrderOut AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
