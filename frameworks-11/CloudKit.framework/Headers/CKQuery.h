/*
 * CKQuery.h: a query of the records of one type, with a predicate and
 * sort descriptors.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKRecord.h>

@interface CKQuery : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithRecordType:(CKRecordType)recordType predicate:(NSPredicate *)predicate;
@property (nonatomic, readonly, copy) CKRecordType recordType;
@property (nonatomic, readonly, copy) NSPredicate *predicate;
@property (nonatomic, copy) NSArray *sortDescriptors;
@end

/* A marker of the next batch of the results of a query. */
@interface CKQueryCursor : NSObject <NSCopying, NSSecureCoding>
@end
