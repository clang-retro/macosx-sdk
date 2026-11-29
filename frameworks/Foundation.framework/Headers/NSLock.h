/*
 * NSLock.h: locks and conditions for threads.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSDate, NSString;

/* The methods of a lock. */
@protocol NSLocking
- (void)lock;
- (void)unlock;
@end

/* A lock that one thread at a time can hold. */
@interface NSLock : NSObject <NSLocking> {
@private
	void *_retro_priv;
}
- (BOOL)tryLock;
- (BOOL)lockBeforeDate:(NSDate *)limit;
- (void)setName:(NSString *)n AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* A lock with an integer condition. */
@interface NSConditionLock : NSObject <NSLocking> {
@private
	void *_retro_priv;
}
- (id)initWithCondition:(NSInteger)condition;
- (NSInteger)condition;
- (void)lockWhenCondition:(NSInteger)condition;
- (BOOL)tryLock;
- (BOOL)tryLockWhenCondition:(NSInteger)condition;
- (void)unlockWithCondition:(NSInteger)condition;
- (BOOL)lockBeforeDate:(NSDate *)limit;
- (BOOL)lockWhenCondition:(NSInteger)condition beforeDate:(NSDate *)limit;
- (void)setName:(NSString *)n AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* A lock that the thread that holds it can lock again. */
@interface NSRecursiveLock : NSObject <NSLocking> {
@private
	void *_retro_priv;
}
- (BOOL)tryLock;
- (BOOL)lockBeforeDate:(NSDate *)limit;
- (void)setName:(NSString *)n AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* A condition variable with its lock (10.5 and later). */
@interface NSCondition : NSObject <NSLocking> {
@private
	void *_retro_priv;
}
- (void)wait;
- (BOOL)waitUntilDate:(NSDate *)limit;
- (void)signal;
- (void)broadcast;
- (void)setName:(NSString *)n;
- (NSString *)name;
@end
