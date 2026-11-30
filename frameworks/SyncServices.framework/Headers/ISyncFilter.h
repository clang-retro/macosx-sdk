/*
 * ISyncFilter.h: the filters that decide which records a client gets (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

/* A filter of records. A filter must support NSCoding. */
@protocol ISyncFiltering <NSObject, NSCoding>
- (BOOL)isEqual:(id)anotherFilter;
- (NSArray *)supportedEntityNames;
- (BOOL)shouldApplyRecord:(NSDictionary *)record withRecordIdentifier:(NSString *)recordId;
@end

@interface ISyncFilter : NSObject
+ (id <ISyncFiltering>)filterMatchingAllFilters:(NSArray *)filters;
+ (id <ISyncFiltering>)filterMatchingAtLeastOneFilter:(NSArray *)filters;
@end
