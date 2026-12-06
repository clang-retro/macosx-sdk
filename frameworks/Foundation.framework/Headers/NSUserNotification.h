/*
 * NSUserNotification.h: the notifications that Notification Center shows
 * to the user (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

@class NSArray, NSDate, NSDateComponents, NSDictionary, NSString, NSTimeZone;
@protocol NSUserNotificationCenterDelegate;

/* How the user activated a notification. */
enum {
	NSUserNotificationActivationTypeNone = 0,
	NSUserNotificationActivationTypeContentsClicked = 1,
	NSUserNotificationActivationTypeActionButtonClicked = 2
};
typedef NSInteger NSUserNotificationActivationType;

/* A notification to show to the user. */
@interface NSUserNotification : NSObject <NSCopying> {
@private
	id _retro_NSUserNotification_reserved;
}

- (id)init;

@property(copy) NSString *title;
@property(copy) NSString *subtitle;
@property(copy) NSString *informativeText;
@property(copy) NSString *actionButtonTitle;
@property(copy) NSDictionary *userInfo;
@property(copy) NSDate *deliveryDate;
@property(copy) NSTimeZone *deliveryTimeZone;
@property(copy) NSDateComponents *deliveryRepeatInterval;
@property(readonly) NSDate *actualDeliveryDate;
@property(readonly, getter=isPresented) BOOL presented;
@property(readonly, getter=isRemote) BOOL remote;
@property(copy) NSString *soundName;
@property BOOL hasActionButton;
@property(readonly) NSUserNotificationActivationType activationType;
@property(copy) NSString *otherButtonTitle;

@end

/* The name of the default sound for a notification. */
FOUNDATION_EXPORT NSString *const NSUserNotificationDefaultSoundName AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The object that schedules and delivers the notifications of the
   application. */
@interface NSUserNotificationCenter : NSObject {
@private
	id _retro_NSUserNotificationCenter_reserved;
}

/* Return the notification center of the application. */
+ (NSUserNotificationCenter *)defaultUserNotificationCenter;

@property(assign) id <NSUserNotificationCenterDelegate> delegate;
@property(copy) NSArray *scheduledNotifications;
@property(readonly) NSArray *deliveredNotifications;

/* Deliver NOTIFICATION at its delivery date. */
- (void)scheduleNotification:(NSUserNotification *)notification;
/* Remove NOTIFICATION from the scheduled notifications. */
- (void)removeScheduledNotification:(NSUserNotification *)notification;
/* Deliver NOTIFICATION now. */
- (void)deliverNotification:(NSUserNotification *)notification;
/* Remove NOTIFICATION from the delivered notifications. */
- (void)removeDeliveredNotification:(NSUserNotification *)notification;
/* Remove all the delivered notifications. */
- (void)removeAllDeliveredNotifications;

@end

/* The delegate of the notification center. */
@protocol NSUserNotificationCenterDelegate <NSObject>
@optional
/* The center delivered NOTIFICATION. */
- (void)userNotificationCenter:(NSUserNotificationCenter *)center didDeliverNotification:(NSUserNotification *)notification;
/* The user activated NOTIFICATION. */
- (void)userNotificationCenter:(NSUserNotificationCenter *)center didActivateNotification:(NSUserNotification *)notification;
/* Return YES to show NOTIFICATION when the application is frontmost. */
- (BOOL)userNotificationCenter:(NSUserNotificationCenter *)center shouldPresentNotification:(NSUserNotification *)notification;
@end

#endif
