/*
 * ISyncRecordSnapshot.h: a read-only view of the records in the truth database (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class ISyncRecordReference;
#endif

@interface ISyncRecordSnapshot : NSObject
- (NSDictionary *)recordsWithIdentifiers:(NSArray *)recordIds;
- (NSDictionary *)recordsWithMatchingAttributes:(NSDictionary *)attributes;
- (NSArray *)targetIdentifiersForRelationshipName:(NSString *)relationshipName withSourceIdentifier:(NSString *)sourceId;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Return the identifier of the record of a reference (Mac OS X 10.5 and later). */
- (NSString *)recordIdentifierForReference:(ISyncRecordReference *)reference isModified:(BOOL *)isModified AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
