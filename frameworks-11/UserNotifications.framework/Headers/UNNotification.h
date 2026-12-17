/*
 * UNNotification.h: a notification request and a delivered notification.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#import <Foundation/Foundation.h>
#import <UserNotifications/UNError.h>

@class UNNotificationContent, UNNotificationTrigger;

/* A request to deliver a notification with a trigger. */
@interface UNNotificationRequest : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly, copy) NSString *identifier;
@property (nonatomic, readonly, copy) UNNotificationContent *content;
@property (nonatomic, readonly, copy) UNNotificationTrigger *trigger;
+ (instancetype)requestWithIdentifier:(NSString *)identifier
		content:(UNNotificationContent *)content trigger:(UNNotificationTrigger *)trigger;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end

/* A notification that the system delivered. */
@interface UNNotification : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly, copy) NSDate *date;
@property (nonatomic, readonly, copy) UNNotificationRequest *request;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end
