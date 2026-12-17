/*
 * UNNotificationResponse.h: the action that the user did with a
 * notification.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#import <Foundation/Foundation.h>
#import <UserNotifications/UNError.h>

@class UNNotification;

/* The action identifiers of the default open and of a dismiss. */
UN_EXTERN NSString * const UNNotificationDefaultActionIdentifier;
UN_EXTERN NSString * const UNNotificationDismissActionIdentifier;

@interface UNNotificationResponse : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly, copy) UNNotification *notification;
@property (nonatomic, readonly, copy) NSString *actionIdentifier;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end

/* The response to a text input action. */
@interface UNTextInputNotificationResponse : UNNotificationResponse
@property (nonatomic, readonly, copy) NSString *userText;
@end
