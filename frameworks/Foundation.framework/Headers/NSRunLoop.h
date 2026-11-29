/*
 * NSRunLoop.h: the loop that waits for the input sources and the timers
 * of a thread.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>

@class NSString, NSArray, NSPort;

/* The mode that a run loop is in for most work. */
FOUNDATION_EXPORT NSString * const NSDefaultRunLoopMode;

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
@end

@interface NSRunLoop (NSRunLoopConveniences)
- (void)run;
- (void)runUntilDate:(NSDate *)limitDate;
- (BOOL)runMode:(NSString *)mode beforeDate:(NSDate *)limitDate;
@end
