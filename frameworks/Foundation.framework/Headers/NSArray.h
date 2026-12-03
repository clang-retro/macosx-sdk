/*
 * NSArray.h: ordered collections of objects.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>
#import <Foundation/NSEnumerator.h>

@class NSString, NSData, NSIndexSet, NSURL, NSError;

/* An ordered list of objects that does not change after it is made. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Options for indexOfObject:inSortedRange:options:usingComparator:. */
enum {
	NSBinarySearchingFirstEqual = (1UL << 8),
	NSBinarySearchingLastEqual = (1UL << 9),
	NSBinarySearchingInsertionIndex = (1UL << 10)
};
typedef NSUInteger NSBinarySearchingOptions;
#endif

@interface NSArray : NSObject <NSCopying, NSMutableCopying, NSCoding, NSFastEnumeration>
#else
@interface NSArray : NSObject <NSCopying, NSMutableCopying, NSCoding>
#endif
- (unsigned)count;
- (id)objectAtIndex:(unsigned)index;
@end

@interface NSArray (NSExtendedArray)
- (NSArray *)arrayByAddingObject:(id)anObject;
- (NSArray *)arrayByAddingObjectsFromArray:(NSArray *)otherArray;
- (NSString *)componentsJoinedByString:(NSString *)separator;
- (BOOL)containsObject:(id)anObject;
- (NSString *)description;
- (id)firstObjectCommonWithArray:(NSArray *)otherArray;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
- (void)getObjects:(id *)objects;
#endif
- (void)getObjects:(id *)objects range:(NSRange)range;
- (unsigned)indexOfObject:(id)anObject;
- (unsigned)indexOfObject:(id)anObject inRange:(NSRange)range;
- (unsigned)indexOfObjectIdenticalTo:(id)anObject;
- (BOOL)isEqualToArray:(NSArray *)otherArray;
- (id)lastObject;
- (NSEnumerator *)objectEnumerator;
- (NSEnumerator *)reverseObjectEnumerator;
- (NSArray *)sortedArrayUsingFunction:(int (*)(id, id, void *))comparator context:(void *)context;
- (NSArray *)sortedArrayUsingSelector:(SEL)comparator;
- (NSArray *)subarrayWithRange:(NSRange)range;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAuxiliaryFile;
- (void)makeObjectsPerformSelector:(SEL)aSelector;
- (void)makeObjectsPerformSelector:(SEL)aSelector withObject:(id)argument;
@end

@interface NSArray (NSArrayCreation)
+ (id)array;
+ (id)arrayWithObject:(id)anObject;
+ (id)arrayWithObjects:(const id *)objects count:(unsigned)cnt;
+ (id)arrayWithObjects:(id)firstObj, ... NS_REQUIRES_NIL_TERMINATION;
+ (id)arrayWithArray:(NSArray *)array;
- (id)initWithObjects:(const id *)objects count:(unsigned)cnt;
- (id)initWithObjects:(id)firstObj, ... NS_REQUIRES_NIL_TERMINATION;
- (id)initWithArray:(NSArray *)array;
+ (id)arrayWithContentsOfFile:(NSString *)path;
- (id)initWithContentsOfFile:(NSString *)path;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (id)arrayWithContentsOfURL:(NSURL *)url;
- (NSString *)descriptionWithLocale:(id)locale indent:(NSUInteger)indent;
- (NSString *)descriptionWithLocale:(id)locale;
- (NSUInteger)indexOfObjectIdenticalTo:(id)anObject inRange:(NSRange)range;
- (id)initWithArray:(NSArray *)array copyItems:(BOOL)flag;
- (id)initWithContentsOfURL:(NSURL *)url;
- (NSArray *)objectsAtIndexes:(NSIndexSet *)indexes;
- (NSData *)sortedArrayHint;
- (NSArray *)sortedArrayUsingFunction:(NSInteger (*)(id, id, void *))function context:(void *)context hint:(NSData *)hint;
- (BOOL)writeToURL:(NSURL *)url atomically:(BOOL)atomically;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
- (void)enumerateObjectsAtIndexes:(NSIndexSet *)indexes options:(NSEnumerationOptions)opts usingBlock:(void (^)(id, NSUInteger, BOOL *))block;
- (void)enumerateObjectsUsingBlock:(void (^)(id, NSUInteger, BOOL *))block;
- (void)enumerateObjectsWithOptions:(NSEnumerationOptions)options usingBlock:(void (^)(id, NSUInteger, BOOL *))block;
- (NSUInteger)indexOfObject:(id)object inSortedRange:(NSRange)range options:(NSBinarySearchingOptions)opts usingComparator:(NSComparator)cmptr;
- (NSUInteger)indexOfObjectAtIndexes:(NSIndexSet *)indexes options:(NSEnumerationOptions)opts passingTest:(BOOL (^)(id, NSUInteger, BOOL *))predicate;
- (NSUInteger)indexOfObjectPassingTest:(BOOL (^)(id, NSUInteger, BOOL *))predicate;
- (NSUInteger)indexOfObjectWithOptions:(NSEnumerationOptions)opts passingTest:(BOOL (^)(id, NSUInteger, BOOL *))predicate;
- (NSIndexSet *)indexesOfObjectsAtIndexes:(NSIndexSet *)indexes options:(NSEnumerationOptions)opts passingTest:(BOOL (^)(id, NSUInteger, BOOL *))predicate;
- (NSIndexSet *)indexesOfObjectsPassingTest:(BOOL (^)(id, NSUInteger, BOOL *))predicate;
- (NSIndexSet *)indexesOfObjectsWithOptions:(NSEnumerationOptions)opts passingTest:(BOOL (^)(id, NSUInteger, BOOL *))predicate;
- (NSArray *)sortedArrayUsingComparator:(NSComparator)comparator;
- (NSArray *)sortedArrayWithOptions:(NSSortOptions)options usingComparator:(NSComparator)cmptr;
#endif
#endif
@end

/* An ordered list of objects that can change after it is made. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@interface NSArray (NSDeprecated)
- (void)getObjects:(id *)objects;
@end
#endif

@interface NSMutableArray : NSArray
- (void)addObject:(id)anObject;
- (void)insertObject:(id)anObject atIndex:(unsigned)index;
- (void)removeLastObject;
- (void)removeObjectAtIndex:(unsigned)index;
- (void)replaceObjectAtIndex:(unsigned)index withObject:(id)anObject;
@end

@interface NSMutableArray (NSExtendedMutableArray)
- (void)addObjectsFromArray:(NSArray *)otherArray;
- (void)exchangeObjectAtIndex:(unsigned)idx1 withObjectAtIndex:(unsigned)idx2;
- (void)removeAllObjects;
- (void)removeObject:(id)anObject;
- (void)removeObject:(id)anObject inRange:(NSRange)range;
- (void)removeObjectIdenticalTo:(id)anObject;
- (void)removeObjectsInArray:(NSArray *)otherArray;
- (void)removeObjectsInRange:(NSRange)range;
- (void)setArray:(NSArray *)otherArray;
- (void)sortUsingFunction:(int (*)(id, id, void *))compare context:(void *)context;
- (void)sortUsingSelector:(SEL)comparator;
@end

@interface NSMutableArray (NSMutableArrayCreation)
+ (id)arrayWithCapacity:(unsigned)numItems;
- (id)initWithCapacity:(unsigned)numItems;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)insertObjects:(NSArray *)objects atIndexes:(NSIndexSet *)indexes;
- (void)removeObjectIdenticalTo:(id)anObject inRange:(NSRange)range;
- (void)removeObjectsAtIndexes:(NSIndexSet *)indexes;
- (void)removeObjectsFromIndices:(NSUInteger *)indices numIndices:(NSUInteger)cnt;
- (void)replaceObjectsAtIndexes:(NSIndexSet *)indexes withObjects:(NSArray *)objects;
- (void)replaceObjectsInRange:(NSRange)range withObjectsFromArray:(NSArray *)array range:(NSRange)range2;
- (void)replaceObjectsInRange:(NSRange)range withObjectsFromArray:(NSArray *)array;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
- (void)sortUsingComparator:(NSComparator)comparator;
- (void)sortWithOptions:(NSSortOptions)options usingComparator:(NSComparator)cmptr;
#endif
#endif
@end

