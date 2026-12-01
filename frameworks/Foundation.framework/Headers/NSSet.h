/*
 * NSSet.h: unordered collections of distinct objects.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSEnumerator.h>

@class NSArray, NSString;

/* An unordered set of distinct objects that does not change. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@interface NSSet : NSObject <NSCopying, NSMutableCopying, NSCoding, NSFastEnumeration>
#else
@interface NSSet : NSObject <NSCopying, NSMutableCopying, NSCoding>
#endif
- (unsigned)count;
- (id)member:(id)object;
- (NSEnumerator *)objectEnumerator;
@end

@interface NSSet (NSExtendedSet)
- (NSArray *)allObjects;
- (id)anyObject;
- (BOOL)containsObject:(id)anObject;
- (NSString *)description;
- (BOOL)intersectsSet:(NSSet *)otherSet;
- (BOOL)isEqualToSet:(NSSet *)otherSet;
- (BOOL)isSubsetOfSet:(NSSet *)otherSet;
- (void)makeObjectsPerformSelector:(SEL)aSelector;
- (void)makeObjectsPerformSelector:(SEL)aSelector withObject:(id)argument;
@end

@interface NSSet (NSSetCreation)
+ (id)set;
+ (id)setWithArray:(NSArray *)array;
+ (id)setWithObject:(id)object;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
+ (id)setWithObjects:(const id *)objects count:(unsigned)cnt;
#else
+ (id)setWithObjects:(id *)objects count:(unsigned)cnt;
#endif
+ (id)setWithObjects:(id)firstObj, ... NS_REQUIRES_NIL_TERMINATION;
+ (id)setWithSet:(NSSet *)set;
- (id)initWithArray:(NSArray *)array;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (id)initWithObjects:(const id *)objects count:(unsigned)cnt;
#else
- (id)initWithObjects:(id *)objects count:(unsigned)cnt;
#endif
- (id)initWithObjects:(id)firstObj, ... NS_REQUIRES_NIL_TERMINATION;
- (id)initWithSet:(NSSet *)set;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)descriptionWithLocale:(id)locale;
- (id)initWithSet:(NSSet *)set copyItems:(BOOL)flag;
- (NSSet *)setByAddingObject:(id)anObject;
- (NSSet *)setByAddingObjectsFromArray:(NSArray *)other;
- (NSSet *)setByAddingObjectsFromSet:(NSSet *)other;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
- (void)enumerateObjectsUsingBlock:(void (^)(id, BOOL *))block;
- (void)enumerateObjectsWithOptions:(NSEnumerationOptions)options usingBlock:(void (^)(id, BOOL *))block;
- (NSSet *)objectsPassingTest:(BOOL (^)(id, BOOL *))predicate;
- (NSSet *)objectsWithOptions:(NSEnumerationOptions)options passingTest:(BOOL (^)(id, BOOL *))predicate;
#endif
#endif
@end

/* An unordered set of distinct objects that can change. */
@interface NSMutableSet : NSSet
- (void)addObject:(id)object;
- (void)removeObject:(id)object;
@end

@interface NSMutableSet (NSExtendedMutableSet)
- (void)addObjectsFromArray:(NSArray *)array;
- (void)intersectSet:(NSSet *)otherSet;
- (void)minusSet:(NSSet *)otherSet;
- (void)removeAllObjects;
- (void)unionSet:(NSSet *)otherSet;
- (void)setSet:(NSSet *)otherSet;
@end

@interface NSMutableSet (NSMutableSetCreation)
+ (id)setWithCapacity:(unsigned)numItems;
- (id)initWithCapacity:(unsigned)numItems;
@end

/* A set that counts how many times each object is added. */
@interface NSCountedSet : NSMutableSet {
	void *_table;
	void *_reserved;
}
- (id)initWithCapacity:(unsigned)numItems;
- (unsigned)countForObject:(id)object;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)addObject:(id)object;
- (id)initWithArray:(NSArray *)array;
- (id)initWithSet:(NSSet *)set;
- (NSEnumerator *)objectEnumerator;
- (void)removeObject:(id)object;
#endif
@end
