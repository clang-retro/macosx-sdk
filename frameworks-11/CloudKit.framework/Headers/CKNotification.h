/*
 * CKNotification.h: the push notifications that subscriptions send,
 * and their settings.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKRecord.h>

/* The settings of the push notification of a subscription. */
@interface CKNotificationInfo : NSObject <NSSecureCoding, NSCopying>
@property (nonatomic, copy) NSString *alertBody;
@property (nonatomic, copy) NSString *alertLocalizationKey;
@property (nonatomic, copy) NSArray *alertLocalizationArgs;
@property (nonatomic, copy) NSString *title;
@property (nonatomic, copy) NSString *subtitle;
@property (nonatomic, copy) NSString *soundName;
@property (nonatomic, copy) NSArray *desiredKeys;
@property (nonatomic, assign) BOOL shouldBadge;
@property (nonatomic, assign) BOOL shouldSendContentAvailable;
@property (nonatomic, copy) NSString *category;
@end

/* The kind of a notification. */
enum {
	CKNotificationTypeQuery = 1,
	CKNotificationTypeRecordZone = 2,
	CKNotificationTypeReadNotification = 3,
	CKNotificationTypeDatabase = 4
};
typedef NSInteger CKNotificationType;

/* The identifier of a notification. */
@interface CKNotificationID : NSObject <NSCopying, NSSecureCoding>
@end

@interface CKNotification : NSObject
+ (instancetype)notificationFromRemoteNotificationDictionary:(NSDictionary *)notificationDictionary;
@property (nonatomic, readonly, assign) CKNotificationType notificationType;
@property (nonatomic, readonly, copy) CKNotificationID *notificationID;
@property (nonatomic, readonly, copy) NSString *containerIdentifier;
@property (nonatomic, readonly, assign) BOOL isPruned;
@property (nonatomic, readonly, copy) NSString *subscriptionID;
@end

/* The reason of a query notification. */
enum {
	CKQueryNotificationReasonRecordCreated = 1,
	CKQueryNotificationReasonRecordUpdated = 2,
	CKQueryNotificationReasonRecordDeleted = 3
};
typedef NSInteger CKQueryNotificationReason;

@interface CKQueryNotification : CKNotification
@property (nonatomic, readonly, assign) CKQueryNotificationReason queryNotificationReason;
@property (nonatomic, readonly, copy) NSDictionary *recordFields;
@property (nonatomic, readonly, copy) CKRecordID *recordID;
@end

@interface CKRecordZoneNotification : CKNotification
@property (nonatomic, readonly, copy) CKRecordZoneID *recordZoneID;
@end

@interface CKDatabaseNotification : CKNotification
@end
