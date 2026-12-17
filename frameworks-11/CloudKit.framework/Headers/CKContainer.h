/*
 * CKContainer.h: the iCloud container of an app: its databases and the
 * state of the iCloud account.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKRecord.h>

@class CKDatabase, CKOperation, CKUserIdentity;

/* The state of the iCloud account of the user. */
enum {
	CKAccountStatusCouldNotDetermine = 0,
	CKAccountStatusAvailable = 1,
	CKAccountStatusRestricted = 2,
	CKAccountStatusNoAccount = 3
};
typedef NSInteger CKAccountStatus;

/* The scope of a database. */
enum {
	CKDatabaseScopePublic = 1,
	CKDatabaseScopePrivate = 2,
	CKDatabaseScopeShared = 3
};
typedef NSInteger CKDatabaseScope;

/* The notification that the iCloud account changed. */
CK_EXTERN NSString * const CKAccountChangedNotification;

@interface CKContainer : NSObject
+ (CKContainer *)defaultContainer;
+ (CKContainer *)containerWithIdentifier:(NSString *)containerIdentifier;
@property (nonatomic, readonly) NSString *containerIdentifier;
- (void)addOperation:(CKOperation *)operation;
@property (nonatomic, readonly) CKDatabase *privateCloudDatabase;
@property (nonatomic, readonly) CKDatabase *publicCloudDatabase;
@property (nonatomic, readonly) CKDatabase *sharedCloudDatabase;
- (CKDatabase *)databaseWithDatabaseScope:(CKDatabaseScope)databaseScope;
- (void)accountStatusWithCompletionHandler:(void (^)(CKAccountStatus accountStatus, NSError *error))completionHandler;
- (void)fetchUserRecordIDWithCompletionHandler:(void (^)(CKRecordID *recordID, NSError *error))completionHandler;
- (void)discoverUserIdentityWithEmailAddress:(NSString *)email
		completionHandler:(void (^)(CKUserIdentity *userInfo, NSError *error))completionHandler;
@end
