/*
 * CKAsset.h: a file that a record keeps in iCloud.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKRecord.h>

@interface CKAsset : NSObject <CKRecordValue>
- (instancetype)initWithFileURL:(NSURL *)fileURL;
@property (nonatomic, readonly, copy) NSURL *fileURL;
@end
