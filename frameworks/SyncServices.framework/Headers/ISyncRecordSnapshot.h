/*
 * ISyncRecordSnapshot.h: a read-only view of the records in the truth database (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

@interface ISyncRecordSnapshot : NSObject
- (NSDictionary *)recordsWithIdentifiers:(NSArray *)recordIds;
- (NSDictionary *)recordsWithMatchingAttributes:(NSDictionary *)attributes;
- (NSArray *)targetIdentifiersForRelationshipName:(NSString *)relationshipName withSourceIdentifier:(NSString *)sourceId;
@end
