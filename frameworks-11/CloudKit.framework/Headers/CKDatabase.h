/*
 * CKDatabase.h: a database of a container, with its simple operations.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKContainer.h>

@class CKDatabaseOperation, CKQuery, CKRecordZone, CKSubscription;

@interface CKDatabase : NSObject
- (void)addOperation:(CKDatabaseOperation *)operation;
@property (nonatomic, readonly, assign) CKDatabaseScope databaseScope;
- (void)fetchRecordWithID:(CKRecordID *)recordID
		completionHandler:(void (^)(CKRecord *record, NSError *error))completionHandler;
- (void)saveRecord:(CKRecord *)record
		completionHandler:(void (^)(CKRecord *record, NSError *error))completionHandler;
- (void)deleteRecordWithID:(CKRecordID *)recordID
		completionHandler:(void (^)(CKRecordID *recordID, NSError *error))completionHandler;
- (void)performQuery:(CKQuery *)query inZoneWithID:(CKRecordZoneID *)zoneID
		completionHandler:(void (^)(NSArray *results, NSError *error))completionHandler;
- (void)fetchAllRecordZonesWithCompletionHandler:(void (^)(NSArray *zones, NSError *error))completionHandler;
- (void)fetchRecordZoneWithID:(CKRecordZoneID *)zoneID
		completionHandler:(void (^)(CKRecordZone *zone, NSError *error))completionHandler;
- (void)saveRecordZone:(CKRecordZone *)zone
		completionHandler:(void (^)(CKRecordZone *zone, NSError *error))completionHandler;
- (void)deleteRecordZoneWithID:(CKRecordZoneID *)zoneID
		completionHandler:(void (^)(CKRecordZoneID *zoneID, NSError *error))completionHandler;
- (void)fetchSubscriptionWithID:(NSString *)subscriptionID
		completionHandler:(void (^)(CKSubscription *subscription, NSError *error))completionHandler;
- (void)fetchAllSubscriptionsWithCompletionHandler:(void (^)(NSArray *subscriptions, NSError *error))completionHandler;
- (void)saveSubscription:(CKSubscription *)subscription
		completionHandler:(void (^)(CKSubscription *subscription, NSError *error))completionHandler;
- (void)deleteSubscriptionWithID:(NSString *)subscriptionID
		completionHandler:(void (^)(NSString *subscriptionID, NSError *error))completionHandler;
@end
