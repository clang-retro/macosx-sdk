/*
 * ABSearchElement.h: the search queries of the Address Book.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#import <Foundation/Foundation.h>
#import <AddressBook/ABTypedefs.h>

@class ABRecord;

/* A query that matches records. */
@interface ABSearchElement : NSObject
/* Return a search element that joins the CHILDREN search elements. */
+ (ABSearchElement *)searchElementForConjunction:(ABSearchConjunction)conjuction children:(NSArray *)children;
/* Return YES if the record matches the query. */
- (BOOL)matchesRecord:(ABRecord *)record;
@end
