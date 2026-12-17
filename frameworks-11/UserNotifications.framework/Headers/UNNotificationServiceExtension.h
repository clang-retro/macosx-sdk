/*
 * UNNotificationServiceExtension.h: an app extension that changes the
 * content of a remote notification before the system shows it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#import <Foundation/Foundation.h>
#import <UserNotifications/UNError.h>

@class UNNotificationContent, UNNotificationRequest;

@interface UNNotificationServiceExtension : NSObject
- (void)didReceiveNotificationRequest:(UNNotificationRequest *)request
		withContentHandler:(void (^)(UNNotificationContent *contentToDeliver))contentHandler;
- (void)serviceExtensionTimeWillExpire;
@end
