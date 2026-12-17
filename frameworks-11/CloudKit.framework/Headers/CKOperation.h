/*
 * CKOperation.h: the operations of CloudKit: the base classes, the
 * fetch, modify and query operations of records.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKRecord.h>

@class CKContainer, CKDatabase, CKQuery, CKQueryCursor;

/* The ID of an operation. */
typedef NSString *CKOperationID;

/* The settings of an operation (10.13). */
@interface CKOperationConfiguration : NSObject
@property (nonatomic, strong) CKContainer *container;
@property (nonatomic, assign) NSQualityOfService qualityOfService;
@property (nonatomic, assign) BOOL allowsCellularAccess;
@property (nonatomic, assign, getter=isLongLived) BOOL longLived;
@property (nonatomic, assign) NSTimeInterval timeoutIntervalForRequest;
@property (nonatomic, assign) NSTimeInterval timeoutIntervalForResource;
@end

@interface CKOperation : NSOperation
- (instancetype)init;
@property (nonatomic, copy) CKOperationConfiguration *configuration;
@property (nonatomic, readonly, copy) CKOperationID operationID;
@property (nonatomic, copy) void (^longLivedOperationWasPersistedBlock)(void);
@end

@interface CKDatabaseOperation : CKOperation
@property (nonatomic, strong) CKDatabase *database;
@end

/* How a modify operation saves records. */
enum {
	CKRecordSaveIfServerRecordUnchanged = 0,
	CKRecordSaveChangedKeys = 1,
	CKRecordSaveAllKeys = 2
};
typedef NSInteger CKRecordSavePolicy;

@interface CKModifyRecordsOperation : CKDatabaseOperation
- (instancetype)init;
- (instancetype)initWithRecordsToSave:(NSArray *)records recordIDsToDelete:(NSArray *)recordIDs;
@property (nonatomic, copy) NSArray *recordsToSave;
@property (nonatomic, copy) NSArray *recordIDsToDelete;
@property (nonatomic, assign) CKRecordSavePolicy savePolicy;
@property (nonatomic, copy) NSData *clientChangeTokenData;
@property (nonatomic, assign) BOOL atomic;
@property (nonatomic, copy) void (^perRecordProgressBlock)(CKRecord *record, double progress);
@property (nonatomic, copy) void (^perRecordCompletionBlock)(CKRecord *record, NSError *error);
@property (nonatomic, copy) void (^modifyRecordsCompletionBlock)(NSArray *savedRecords,
	NSArray *deletedRecordIDs, NSError *operationError);
@end

@interface CKFetchRecordsOperation : CKDatabaseOperation
- (instancetype)init;
- (instancetype)initWithRecordIDs:(NSArray *)recordIDs;
+ (instancetype)fetchCurrentUserRecordOperation;
@property (nonatomic, copy) NSArray *recordIDs;
@property (nonatomic, copy) NSArray *desiredKeys;
@property (nonatomic, copy) void (^perRecordProgressBlock)(CKRecordID *recordID, double progress);
@property (nonatomic, copy) void (^perRecordCompletionBlock)(CKRecord *record, CKRecordID *recordID,
	NSError *error);
@property (nonatomic, copy) void (^fetchRecordsCompletionBlock)(NSDictionary *recordsByRecordID,
	NSError *operationError);
@end

/* The largest count of results that the server gives. */
CK_EXTERN const NSUInteger CKQueryOperationMaximumResults;

@interface CKQueryOperation : CKDatabaseOperation
- (instancetype)init;
- (instancetype)initWithQuery:(CKQuery *)query;
- (instancetype)initWithCursor:(CKQueryCursor *)cursor;
@property (nonatomic, copy) CKQuery *query;
@property (nonatomic, copy) CKQueryCursor *cursor;
@property (nonatomic, copy) CKRecordZoneID *zoneID;
@property (nonatomic, assign) NSUInteger resultsLimit;
@property (nonatomic, copy) NSArray *desiredKeys;
@property (nonatomic, copy) void (^recordFetchedBlock)(CKRecord *record);
@property (nonatomic, copy) void (^queryCompletionBlock)(CKQueryCursor *cursor, NSError *operationError);
@end
