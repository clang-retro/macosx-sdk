/*
 * NSNotificationQueue.h: queues that post notifications later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSNotification, NSNotificationCenter, NSArray;

/* When a queued notification is posted. */
typedef enum {
	NSPostWhenIdle = 1,
	NSPostASAP = 2,
	NSPostNow = 3
} NSPostingStyle;

/* Which queued notifications are joined into one. */
typedef enum {
	NSNotificationNoCoalescing = 0,
	NSNotificationCoalescingOnName = 1,
	NSNotificationCoalescingOnSender = 2
} NSNotificationCoalescing;

/* A queue of notifications for a notification center. */
@interface NSNotificationQueue : NSObject {
@private
	id _retro_notificationCenter;
	id _retro_asapQueue;
	id _retro_asapObs;
	id _retro_idleQueue;
	id _retro_idleObs;
}
+ (id)defaultQueue;
- (id)initWithNotificationCenter:(NSNotificationCenter *)notificationCenter;
- (void)enqueueNotification:(NSNotification *)notification postingStyle:(NSPostingStyle)postingStyle;
- (void)enqueueNotification:(NSNotification *)notification postingStyle:(NSPostingStyle)postingStyle coalesceMask:(NSUInteger)coalesceMask forModes:(NSArray *)modes;
- (void)dequeueNotificationsMatching:(NSNotification *)notification coalesceMask:(NSUInteger)coalesceMask;
@end
