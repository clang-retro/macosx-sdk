/*
 * NSThread.h: threads of execution.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>

@class NSArray, NSMutableDictionary, NSString;

/* A thread of execution, which runs a method of an object. */
@interface NSThread : NSObject {
@private
	void *_retro_reserved[12];
}
+ (NSThread *)currentThread;
+ (void)detachNewThreadSelector:(SEL)selector toTarget:(id)target withObject:(id)argument;
+ (BOOL)isMultiThreaded;
- (NSMutableDictionary *)threadDictionary;
+ (void)sleepUntilDate:(NSDate *)date;
+ (void)sleepForTimeInterval:(NSTimeInterval)ti AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (void)exit;
+ (double)threadPriority AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
+ (BOOL)setThreadPriority:(double)p AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (double)threadPriority AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setThreadPriority:(double)p AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSArray *)callStackReturnAddresses AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setName:(NSString *)n AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSUInteger)stackSize AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setStackSize:(NSUInteger)s AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isMainThread AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (BOOL)isMainThread AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSThread *)mainThread AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)init AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initWithTarget:(id)target selector:(SEL)selector object:(id)argument AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isExecuting AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isFinished AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isCancelled AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)cancel AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)start AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)main AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (NSArray *)callStackSymbols;
#endif
@end

FOUNDATION_EXPORT NSString * const NSWillBecomeMultiThreadedNotification;
FOUNDATION_EXPORT NSString * const NSDidBecomeSingleThreadedNotification;
FOUNDATION_EXPORT NSString * const NSThreadWillExitNotification;

/* Send a message on the main thread or on another thread. */
@interface NSObject (NSThreadPerformAdditions)
- (void)performSelectorOnMainThread:(SEL)aSelector withObject:(id)arg waitUntilDone:(BOOL)wait modes:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)performSelectorOnMainThread:(SEL)aSelector withObject:(id)arg waitUntilDone:(BOOL)wait AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)performSelector:(SEL)aSelector onThread:(NSThread *)thr withObject:(id)arg waitUntilDone:(BOOL)wait modes:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)performSelector:(SEL)aSelector onThread:(NSThread *)thr withObject:(id)arg waitUntilDone:(BOOL)wait AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)performSelectorInBackground:(SEL)aSelector withObject:(id)arg AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
