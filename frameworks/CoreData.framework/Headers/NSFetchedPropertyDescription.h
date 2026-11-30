/*
 * NSFetchedPropertyDescription.h: a property whose value is the result
 * of a fetch request (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/NSPropertyDescription.h>

@class NSFetchRequest;

@interface NSFetchedPropertyDescription : NSPropertyDescription
{
@private
	void *_retro_NSFetchedPropertyDescription_reserved[4];
}
- (void)setFetchRequest:(NSFetchRequest *)fetchRequest;
- (NSFetchRequest *)fetchRequest;
@end
