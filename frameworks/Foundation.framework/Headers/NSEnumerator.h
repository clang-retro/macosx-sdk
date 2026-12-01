/*
 * NSEnumerator.h: the abstract class that walks the objects of a
 * collection.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>

@class NSArray;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The state of a fast enumeration. The collection sets the fields, and
 * the "for ... in" loop of the compiler reads them. */
typedef struct {
	unsigned long state;
	id *itemsPtr;
	unsigned long *mutationsPtr;
	unsigned long extra[5];
} NSFastEnumerationState;

/* The protocol of the objects that a "for ... in" loop can walk. */
@protocol NSFastEnumeration
- (NSUInteger)countByEnumeratingWithState:(NSFastEnumerationState *)state objects:(id *)stackbuf count:(NSUInteger)len;
@end
#endif

/* An object that gives the objects of a collection one at a time. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@interface NSEnumerator : NSObject <NSFastEnumeration>
#else
@interface NSEnumerator : NSObject
#endif
- (id)nextObject;
@end

@interface NSEnumerator (NSExtendedEnumerator)
- (NSArray *)allObjects;
@end
