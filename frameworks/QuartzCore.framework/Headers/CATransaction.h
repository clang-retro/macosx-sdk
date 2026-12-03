/*
 * CATransaction.h: the transactions that group changes of layers
 * (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CABase.h>
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The transactions of the current thread. */
@interface CATransaction : NSObject
+ (void)begin;
+ (void)commit;
+ (void)flush;
+ (id)valueForKey:(NSString *)key;
+ (void)setValue:(id)anObject forKey:(NSString *)key;
@end

/* The keys of the properties of a transaction: the duration of its
 * animations (an NSNumber of seconds) and a flag that stops the
 * implicit actions (an NSNumber with a BOOL). */
CA_EXTERN NSString *const kCATransactionAnimationDuration AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATransactionDisableActions AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class CAMediaTimingFunction;

/* The properties of the current transaction (10.6). */
@interface CATransaction (CATransactionProperties)
/* Get and set the duration of the animations, in seconds. */
+ (CFTimeInterval)animationDuration;
+ (void)setAnimationDuration:(CFTimeInterval)dur;
/* Get and set the timing function of the animations. */
+ (CAMediaTimingFunction *)animationTimingFunction;
+ (void)setAnimationTimingFunction:(CAMediaTimingFunction *)function;
/* Get and set whether the implicit actions are off. */
+ (BOOL)disableActions;
+ (void)setDisableActions:(BOOL)flag;
#if defined(__BLOCKS__)
/* Get and set the block that runs when the animations end. */
+ (void (^)(void))completionBlock;
+ (void)setCompletionBlock:(void (^)(void))block;
#endif
/* Lock and unlock the transaction lock of the thread. */
+ (void)lock;
+ (void)unlock;
@end

/* The keys of the timing function and of the completion block (10.6). */
CA_EXTERN NSString *const kCATransactionAnimationTimingFunction AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCATransactionCompletionBlock AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
