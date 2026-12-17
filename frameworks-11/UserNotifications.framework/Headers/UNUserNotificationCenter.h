/*
 * UNUserNotificationCenter.h: the object that schedules and manages the
 * notifications of the app.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#import <Foundation/Foundation.h>
#import <UserNotifications/UNError.h>

@class UNNotification, UNNotificationRequest, UNNotificationResponse,
       UNNotificationSettings;
@protocol UNUserNotificationCenterDelegate;

/* The kinds of interaction that the app asks permission for. */
enum {
	UNAuthorizationOptionBadge = (1 << 0),
	UNAuthorizationOptionSound = (1 << 1),
	UNAuthorizationOptionAlert = (1 << 2),
	UNAuthorizationOptionCarPlay = (1 << 3),
	UNAuthorizationOptionCriticalAlert = (1 << 4),
	UNAuthorizationOptionProvidesAppNotificationSettings = (1 << 5),
	UNAuthorizationOptionProvisional = (1 << 6),
	UNAuthorizationOptionNone = 0
};
typedef NSUInteger UNAuthorizationOptions;

/* How a notification shows when the app is in the foreground. */
enum {
	UNNotificationPresentationOptionBadge = (1 << 0),
	UNNotificationPresentationOptionSound = (1 << 1),
	UNNotificationPresentationOptionAlert = (1 << 2),
	UNNotificationPresentationOptionNone = 0
};
typedef NSUInteger UNNotificationPresentationOptions;

@interface UNUserNotificationCenter : NSObject

@property (nonatomic, weak) id <UNUserNotificationCenterDelegate> delegate;
@property (nonatomic, readonly) BOOL supportsContentExtensions;

+ (UNUserNotificationCenter *)currentNotificationCenter;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;

- (void)requestAuthorizationWithOptions:(UNAuthorizationOptions)options
		completionHandler:(void (^)(BOOL granted, NSError *error))completionHandler;
- (void)setNotificationCategories:(NSSet *)categories;
- (void)getNotificationCategoriesWithCompletionHandler:(void (^)(NSSet *categories))completionHandler;
- (void)getNotificationSettingsWithCompletionHandler:
		(void (^)(UNNotificationSettings *settings))completionHandler;

- (void)addNotificationRequest:(UNNotificationRequest *)request
		withCompletionHandler:(void (^)(NSError *error))completionHandler;
- (void)getPendingNotificationRequestsWithCompletionHandler:
		(void (^)(NSArray *requests))completionHandler;
- (void)removePendingNotificationRequestsWithIdentifiers:(NSArray *)identifiers;
- (void)removeAllPendingNotificationRequests;

- (void)getDeliveredNotificationsWithCompletionHandler:
		(void (^)(NSArray *notifications))completionHandler;
- (void)removeDeliveredNotificationsWithIdentifiers:(NSArray *)identifiers;
- (void)removeAllDeliveredNotifications;

@end

/* The object that handles notifications and responses for the app. */
@protocol UNUserNotificationCenterDelegate <NSObject>
@optional
- (void)userNotificationCenter:(UNUserNotificationCenter *)center
		willPresentNotification:(UNNotification *)notification
		withCompletionHandler:(void (^)(UNNotificationPresentationOptions options))completionHandler;
- (void)userNotificationCenter:(UNUserNotificationCenter *)center
		didReceiveNotificationResponse:(UNNotificationResponse *)response
		withCompletionHandler:(void (^)(void))completionHandler;
- (void)userNotificationCenter:(UNUserNotificationCenter *)center
		openSettingsForNotification:(UNNotification *)notification;
@end
