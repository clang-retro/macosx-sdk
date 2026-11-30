/*
 * DRNotificationCenter.h: the notification center of Disc Recording
 * (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRCoreNotifications.h>

/* A notification center that delivers on the run loop of the current thread. */
@interface DRNotificationCenter : NSObject {
	void *_retro_DRNotificationCenter_reserved[1];
}
+ (DRNotificationCenter *)currentRunLoopCenter;
- (void)addObserver:(id)observer selector:(SEL)aSelector name:(NSString *)notificationName object:(id)anObject;
- (void)removeObserver:(id)observer name:(NSString *)aName object:(id)anObject;
- (void)removeObserver:(id)observer;
@end
