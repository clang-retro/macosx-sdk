/*
 * NSServerNotificationCenter.h: a notification center that sends
 * notifications through a Mac OS X Server notification server
 * (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Server Notification documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The server notification center. Do not make a subclass of it on i386. */
@interface NSServerNotificationCenter : NSNotificationCenter {
	void *_retro_NSServerNotificationCenter_reserved[4];
}
+ (id)defaultCenter;
- (void)postNotificationName:(NSString *)notificationName object:(NSString *)notificationSender
    userInfo:(NSDictionary *)userInfo;
@end
#endif
