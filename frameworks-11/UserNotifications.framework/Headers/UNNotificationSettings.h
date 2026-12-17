/*
 * UNNotificationSettings.h: the notification settings of the app.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#import <Foundation/Foundation.h>
#import <UserNotifications/UNError.h>

/* The state of the user's permission. */
enum {
	UNAuthorizationStatusNotDetermined = 0,
	UNAuthorizationStatusDenied = 1,
	UNAuthorizationStatusAuthorized = 2,
	UNAuthorizationStatusProvisional = 3
};
typedef NSInteger UNAuthorizationStatus;

/* The state of one setting. */
enum {
	UNNotificationSettingNotSupported = 0,
	UNNotificationSettingDisabled = 1,
	UNNotificationSettingEnabled = 2
};
typedef NSInteger UNNotificationSetting;

/* The style of the alerts. */
enum {
	UNAlertStyleNone = 0,
	UNAlertStyleBanner = 1,
	UNAlertStyleAlert = 2
};
typedef NSInteger UNAlertStyle;

/* When the previews of notifications show. */
enum {
	UNShowPreviewsSettingAlways = 0,
	UNShowPreviewsSettingWhenAuthenticated = 1,
	UNShowPreviewsSettingNever = 2
};
typedef NSInteger UNShowPreviewsSetting;

@interface UNNotificationSettings : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly) UNAuthorizationStatus authorizationStatus;
@property (nonatomic, readonly) UNNotificationSetting soundSetting;
@property (nonatomic, readonly) UNNotificationSetting badgeSetting;
@property (nonatomic, readonly) UNNotificationSetting alertSetting;
@property (nonatomic, readonly) UNNotificationSetting notificationCenterSetting;
@property (nonatomic, readonly) UNNotificationSetting lockScreenSetting;
@property (nonatomic, readonly) UNAlertStyle alertStyle;
@property (nonatomic, readonly) UNShowPreviewsSetting showPreviewsSetting;
@property (nonatomic, readonly) BOOL providesAppNotificationSettings;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end
