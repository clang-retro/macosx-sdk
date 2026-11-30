/*
 * NSRelationshipDescription.h: the description of a relationship of an
 * entity (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/NSPropertyDescription.h>

@class NSEntityDescription;

/* What happens to the destination objects when the source object is deleted. */
typedef enum {
	NSNoActionDeleteRule,
	NSNullifyDeleteRule,
	NSCascadeDeleteRule,
	NSDenyDeleteRule
} NSDeleteRule;

@interface NSRelationshipDescription : NSPropertyDescription
{
@private
	void *_retro_NSRelationshipDescription_reserved[9];
}
- (NSEntityDescription *)destinationEntity;
- (void)setDestinationEntity:(NSEntityDescription *)entity;
- (NSRelationshipDescription *)inverseRelationship;
- (void)setInverseRelationship:(NSRelationshipDescription *)relationship;
- (NSUInteger)maxCount;
- (void)setMaxCount:(NSUInteger)maxCount;
- (NSUInteger)minCount;
- (void)setMinCount:(NSUInteger)minCount;
- (NSDeleteRule)deleteRule;
- (void)setDeleteRule:(NSDeleteRule)rule;
- (BOOL)isToMany;
@end
