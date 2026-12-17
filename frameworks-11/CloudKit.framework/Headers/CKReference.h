/*
 * CKReference.h: a link from a record to another record.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKRecord.h>

/* What happens to the record when the target record is deleted. */
enum {
	CKReferenceActionNone = 0,
	CKReferenceActionDeleteSelf = 1
};
typedef NSUInteger CKReferenceAction;

@interface CKReference : NSObject <NSSecureCoding, NSCopying, CKRecordValue>
- (instancetype)initWithRecordID:(CKRecordID *)recordID action:(CKReferenceAction)action;
- (instancetype)initWithRecord:(CKRecord *)record action:(CKReferenceAction)action;
@property (nonatomic, readonly, assign) CKReferenceAction referenceAction;
@property (nonatomic, readonly, copy) CKRecordID *recordID;
@end
