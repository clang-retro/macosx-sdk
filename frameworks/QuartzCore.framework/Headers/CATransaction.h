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
