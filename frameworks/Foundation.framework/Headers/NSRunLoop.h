/*
 * NSRunLoop.h: the loop that waits for the input sources and the timers
 * of a thread.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>
#include <CoreFoundation/CFRunLoop.h>

@class NSString, NSArray, NSPort, NSTimer;

/* The mode that a run loop is in for most work. */
FOUNDATION_EXPORT NSString * const NSDefaultRunLoopMode;
/* The mode that includes the modes of the common set (10.5). */
FOUNDATION_EXPORT NSString * const NSRunLoopCommonModes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The run loop of one thread. */
@interface NSRunLoop : NSObject {
@private
	id _rl;
	id _dperf;
	id _perft;
	void *_reserved[8];
}
+ (NSRunLoop *)currentRunLoop;
- (NSString *)currentMode;
- (NSDate *)limitDateForMode:(NSString *)mode;
- (void)acceptInputForMode:(NSString *)mode beforeDate:(NSDate *)limitDate;
- (void)addPort:(NSPort *)aPort forMode:(NSString *)mode;
- (void)removePort:(NSPort *)aPort forMode:(NSString *)mode;
+ (NSRunLoop *)mainRunLoop AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)addTimer:(NSTimer *)timer forMode:(NSString *)mode;
- (CFRunLoopRef)getCFRunLoop;
@end

@interface NSRunLoop (NSRunLoopConveniences)
- (void)run;
- (void)runUntilDate:(NSDate *)limitDate;
- (BOOL)runMode:(NSString *)mode beforeDate:(NSDate *)limitDate;
- (void)configureAsServer;
@end

/* Send a message after a delay, from the run loop. */
@interface NSObject (NSDelayedPerforming)
- (void)performSelector:(SEL)aSelector withObject:(id)anArgument afterDelay:(NSTimeInterval)delay inModes:(NSArray *)modes;
- (void)performSelector:(SEL)aSelector withObject:(id)anArgument afterDelay:(NSTimeInterval)delay;
+ (void)cancelPreviousPerformRequestsWithTarget:(id)aTarget selector:(SEL)aSelector object:(id)anArgument;
+ (void)cancelPreviousPerformRequestsWithTarget:(id)aTarget AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
@end

/* Send a message from the run loop, in order. */
@interface NSRunLoop (NSOrderedPerform)
- (void)performSelector:(SEL)aSelector target:(id)target argument:(id)arg order:(NSUInteger)order modes:(NSArray *)modes;
- (void)cancelPerformSelector:(SEL)aSelector target:(id)target argument:(id)arg;
- (void)cancelPerformSelectorsWithTarget:(id)target AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
@end
