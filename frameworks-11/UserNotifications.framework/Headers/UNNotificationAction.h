/*
 * UNNotificationAction.h: the buttons that a notification shows.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#import <Foundation/Foundation.h>
#import <UserNotifications/UNError.h>

/* The options of an action. */
enum {
	UNNotificationActionOptionNone = 0,
	UNNotificationActionOptionAuthenticationRequired = (1 << 0),
	UNNotificationActionOptionDestructive = (1 << 1),
	UNNotificationActionOptionForeground = (1 << 2)
};
typedef NSUInteger UNNotificationActionOptions;

/* An action that the user can do with a notification. */
@interface UNNotificationAction : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly, copy) NSString *identifier;
@property (nonatomic, readonly, copy) NSString *title;
@property (nonatomic, readonly) UNNotificationActionOptions options;
+ (instancetype)actionWithIdentifier:(NSString *)identifier title:(NSString *)title
		options:(UNNotificationActionOptions)options;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end

/* An action that lets the user type a reply. */
@interface UNTextInputNotificationAction : UNNotificationAction
+ (instancetype)actionWithIdentifier:(NSString *)identifier title:(NSString *)title
		options:(UNNotificationActionOptions)options
		textInputButtonTitle:(NSString *)textInputButtonTitle
		textInputPlaceholder:(NSString *)textInputPlaceholder;
@property (nonatomic, readonly, copy) NSString *textInputButtonTitle;
@property (nonatomic, readonly, copy) NSString *textInputPlaceholder;
@end
