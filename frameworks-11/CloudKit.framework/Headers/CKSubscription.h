/*
 * CKSubscription.h: the subscriptions that send push notifications when
 * records or zones change.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKRecord.h>

@class CKNotificationInfo;

/* The kind of a subscription. */
enum {
	CKSubscriptionTypeQuery = 1,
	CKSubscriptionTypeRecordZone = 2,
	CKSubscriptionTypeDatabase = 3
};
typedef NSInteger CKSubscriptionType;

/* The identifier of a subscription. */
typedef NSString *CKSubscriptionID;

@interface CKSubscription : NSObject <NSSecureCoding, NSCopying>
@property (nonatomic, readonly, copy) CKSubscriptionID subscriptionID;
@property (nonatomic, readonly, assign) CKSubscriptionType subscriptionType;
@property (nonatomic, copy) CKNotificationInfo *notificationInfo;
@end

/* The changes that fire a query subscription. */
enum {
	CKQuerySubscriptionOptionsFiresOnRecordCreation = 1 << 0,
	CKQuerySubscriptionOptionsFiresOnRecordUpdate = 1 << 1,
	CKQuerySubscriptionOptionsFiresOnRecordDeletion = 1 << 2,
	CKQuerySubscriptionOptionsFiresOnce = 1 << 3
};
typedef NSUInteger CKQuerySubscriptionOptions;

@interface CKQuerySubscription : CKSubscription
- (instancetype)initWithRecordType:(CKRecordType)recordType predicate:(NSPredicate *)predicate
		options:(CKQuerySubscriptionOptions)querySubscriptionOptions;
- (instancetype)initWithRecordType:(CKRecordType)recordType predicate:(NSPredicate *)predicate
		subscriptionID:(CKSubscriptionID)subscriptionID
		options:(CKQuerySubscriptionOptions)querySubscriptionOptions;
@property (nonatomic, readonly, copy) CKRecordType recordType;
@property (nonatomic, readonly, copy) NSPredicate *predicate;
@property (nonatomic, copy) CKRecordZoneID *zoneID;
@property (nonatomic, readonly, assign) CKQuerySubscriptionOptions querySubscriptionOptions;
@end

@interface CKRecordZoneSubscription : CKSubscription
- (instancetype)initWithZoneID:(CKRecordZoneID *)zoneID;
- (instancetype)initWithZoneID:(CKRecordZoneID *)zoneID subscriptionID:(CKSubscriptionID)subscriptionID;
@property (nonatomic, readonly, copy) CKRecordZoneID *zoneID;
@property (nonatomic, copy) CKRecordType recordType;
@end

@interface CKDatabaseSubscription : CKSubscription
- (instancetype)init;
- (instancetype)initWithSubscriptionID:(CKSubscriptionID)subscriptionID;
@property (nonatomic, copy) CKRecordType recordType;
@end
