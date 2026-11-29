/*
 * NSEnumerator.h: the abstract class that walks the objects of a
 * collection.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>

@class NSArray;

/* An object that gives the objects of a collection one at a time. */
@interface NSEnumerator : NSObject
- (id)nextObject;
@end

@interface NSEnumerator (NSExtendedEnumerator)
- (NSArray *)allObjects;
@end
