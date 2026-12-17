/*
 * CKRecord.h: a record of a database: a type, an identifier and a
 * dictionary of values.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKRecordZone.h>

@class CKReference, CKShare;

/* The type of a record (an NSString). */
typedef NSString *CKRecordType;

/* The key of a value of a record (an NSString). */
typedef NSString *CKRecordFieldKey;

/* The record type of user records and of shares. */
CK_EXTERN CKRecordType const CKRecordTypeUserRecord;
CK_EXTERN CKRecordType const CKRecordTypeShare;

/* The keys of the system fields of a record, for queries and sorts. */
CK_EXTERN CKRecordFieldKey const CKRecordRecordIDKey;
CK_EXTERN CKRecordFieldKey const CKRecordCreatorUserRecordIDKey;
CK_EXTERN CKRecordFieldKey const CKRecordCreationDateKey;
CK_EXTERN CKRecordFieldKey const CKRecordLastModifiedUserRecordIDKey;
CK_EXTERN CKRecordFieldKey const CKRecordModificationDateKey;
CK_EXTERN CKRecordFieldKey const CKRecordParentKey;
CK_EXTERN CKRecordFieldKey const CKRecordShareKey;

/* The identifier of a record. */
@interface CKRecordID : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithRecordName:(NSString *)recordName;
- (instancetype)initWithRecordName:(NSString *)recordName zoneID:(CKRecordZoneID *)zoneID;
@property (nonatomic, readonly, strong) NSString *recordName;
@property (nonatomic, readonly, strong) CKRecordZoneID *zoneID;
@end

/* A value of a record: NSString, NSNumber, NSData, NSDate, NSArray,
 * CLLocation, CKAsset or CKReference. */
@protocol CKRecordValue <NSObject>
@end

@interface NSString (CKRecordValue) <CKRecordValue>
@end
@interface NSNumber (CKRecordValue) <CKRecordValue>
@end
@interface NSArray (CKRecordValue) <CKRecordValue>
@end
@interface NSDate (CKRecordValue) <CKRecordValue>
@end
@interface NSData (CKRecordValue) <CKRecordValue>
@end

/* The keys and values of a record. */
@protocol CKRecordKeyValueSetting <NSObject>
- (id)objectForKey:(CKRecordFieldKey)key;
- (void)setObject:(id)object forKey:(CKRecordFieldKey)key;
- (id)objectForKeyedSubscript:(CKRecordFieldKey)key;
- (void)setObject:(id)object forKeyedSubscript:(CKRecordFieldKey)key;
- (NSArray *)allKeys;
- (NSArray *)changedKeys;
@end

@interface CKRecord : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithRecordType:(CKRecordType)recordType;
- (instancetype)initWithRecordType:(CKRecordType)recordType recordID:(CKRecordID *)recordID;
- (instancetype)initWithRecordType:(CKRecordType)recordType zoneID:(CKRecordZoneID *)zoneID;
@property (nonatomic, readonly, copy) CKRecordType recordType;
@property (nonatomic, readonly, copy) CKRecordID *recordID;
@property (nonatomic, readonly, copy) NSString *recordChangeTag;
@property (nonatomic, readonly, copy) CKRecordID *creatorUserRecordID;
@property (nonatomic, readonly, copy) NSDate *creationDate;
@property (nonatomic, readonly, copy) CKRecordID *lastModifiedUserRecordID;
@property (nonatomic, readonly, copy) NSDate *modificationDate;
@property (nonatomic, copy) CKReference *parent;
@property (nonatomic, readonly, copy) CKReference *share;
- (id)objectForKey:(CKRecordFieldKey)key;
- (void)setObject:(id)object forKey:(CKRecordFieldKey)key;
- (NSArray *)allKeys;
- (NSArray *)allTokens;
- (id)objectForKeyedSubscript:(CKRecordFieldKey)key;
- (void)setObject:(id)object forKeyedSubscript:(CKRecordFieldKey)key;
- (NSArray *)changedKeys;
- (void)encodeSystemFieldsWithCoder:(NSCoder *)coder;
- (void)setParentReferenceFromRecord:(CKRecord *)parentRecord;
- (void)setParentReferenceFromRecordID:(CKRecordID *)parentRecordID;
@end
