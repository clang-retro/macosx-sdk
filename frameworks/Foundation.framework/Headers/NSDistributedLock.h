/*
 * NSDistributedLock.h: a lock that the processes of many hosts share
 * through the file system.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSDate, NSString;

/* A lock that is a file in the file system. */
@interface NSDistributedLock : NSObject {
@private
	void *_retro_priv;
}
+ (NSDistributedLock *)lockWithPath:(NSString *)path;
- (id)initWithPath:(NSString *)path;
- (BOOL)tryLock;
- (void)unlock;
- (void)breakLock;
- (NSDate *)lockDate;
@end
