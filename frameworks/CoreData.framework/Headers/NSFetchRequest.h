/*
 * NSFetchRequest.h: the description of the objects to fetch from the
 * persistent stores (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

@class NSEntityDescription;
@class NSPredicate;

@interface NSFetchRequest : NSObject <NSCoding, NSCopying>
{
@private
	void *_retro_NSFetchRequest_reserved[12];
}
- (NSEntityDescription *)entity;
- (void)setEntity:(NSEntityDescription *)entity;
- (NSPredicate *)predicate;
- (void)setPredicate:(NSPredicate *)predicate;
- (NSArray *)sortDescriptors;
- (void)setSortDescriptors:(NSArray *)sortDescriptors;
- (NSUInteger)fetchLimit;
- (void)setFetchLimit:(NSUInteger)limit;
- (NSArray *)affectedStores;
- (void)setAffectedStores:(NSArray *)stores;
@end
