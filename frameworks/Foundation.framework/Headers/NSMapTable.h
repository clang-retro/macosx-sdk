/*
 * NSMapTable.h: the C functions of map tables.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSArray, NSString;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#import <Foundation/NSPointerFunctions.h>
#import <Foundation/NSEnumerator.h>

@class NSEnumerator, NSDictionary;

/* The options of a map table object. */
enum {
	NSMapTableStrongMemory = 0,
	NSMapTableZeroingWeakMemory = NSPointerFunctionsZeroingWeakMemory,
	NSMapTableCopyIn = NSPointerFunctionsCopyIn,
	NSMapTableObjectPointerPersonality = NSPointerFunctionsObjectPointerPersonality
};
typedef NSUInteger NSMapTableOptions;

/* A map from keys to values, with the memory options of its pointer functions. */
@interface NSMapTable : NSObject <NSCopying, NSCoding, NSFastEnumeration>
- (id)initWithKeyOptions:(NSPointerFunctionsOptions)keyOptions valueOptions:(NSPointerFunctionsOptions)valueOptions capacity:(NSUInteger)initialCapacity;
- (id)initWithKeyPointerFunctions:(NSPointerFunctions *)keyFunctions valuePointerFunctions:(NSPointerFunctions *)valueFunctions capacity:(NSUInteger)initialCapacity;
+ (id)mapTableWithKeyOptions:(NSPointerFunctionsOptions)keyOptions valueOptions:(NSPointerFunctionsOptions)valueOptions;
+ (id)mapTableWithStrongToStrongObjects;
+ (id)mapTableWithWeakToStrongObjects;
+ (id)mapTableWithStrongToWeakObjects;
+ (id)mapTableWithWeakToWeakObjects;
- (NSPointerFunctions *)keyPointerFunctions;
- (NSPointerFunctions *)valuePointerFunctions;
- (id)objectForKey:(id)aKey;
- (void)removeObjectForKey:(id)aKey;
- (void)setObject:(id)anObject forKey:(id)aKey;
- (NSUInteger)count;
- (NSEnumerator *)keyEnumerator;
- (NSEnumerator *)objectEnumerator;
- (void)removeAllObjects;
- (NSDictionary *)dictionaryRepresentation;
@end
#else
/* An opaque map table. */
typedef struct _NSMapTable NSMapTable;
#endif

/* The state of an enumeration of a map table. Do not use its fields. */
typedef struct {
	NSUInteger _pi;
	NSUInteger _si;
	void *_bs;
} NSMapEnumerator;

/* The functions that a map table calls for its keys. */
typedef struct {
	NSUInteger (*hash)(NSMapTable *table, const void *);
	BOOL (*isEqual)(NSMapTable *table, const void *, const void *);
	void (*retain)(NSMapTable *table, const void *);
	void (*release)(NSMapTable *table, void *);
	NSString *(*describe)(NSMapTable *table, const void *);
	const void *notAKeyMarker;
} NSMapTableKeyCallBacks;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#define NSNotAnIntMapKey ((const void *)NSIntegerMin)
#else
#define NSNotAnIntMapKey ((const void *)0x80000000)
#endif
#define NSNotAPointerMapKey ((const void *)UINTPTR_MAX)
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#define NSNotAnIntegerMapKey ((const void *)NSIntegerMin)
#endif

/* The functions that a map table calls for its values. */
typedef struct {
	void (*retain)(NSMapTable *table, const void *);
	void (*release)(NSMapTable *table, void *);
	NSString *(*describe)(NSMapTable *table, const void *);
} NSMapTableValueCallBacks;

FOUNDATION_EXPORT NSMapTable *NSCreateMapTableWithZone(NSMapTableKeyCallBacks keyCallBacks, NSMapTableValueCallBacks valueCallBacks, NSUInteger capacity, NSZone *zone);
FOUNDATION_EXPORT NSMapTable *NSCreateMapTable(NSMapTableKeyCallBacks keyCallBacks, NSMapTableValueCallBacks valueCallBacks, NSUInteger capacity);
FOUNDATION_EXPORT void NSFreeMapTable(NSMapTable *table);
FOUNDATION_EXPORT void NSResetMapTable(NSMapTable *table);
FOUNDATION_EXPORT BOOL NSCompareMapTables(NSMapTable *table1, NSMapTable *table2);
FOUNDATION_EXPORT NSMapTable *NSCopyMapTableWithZone(NSMapTable *table, NSZone *zone);
FOUNDATION_EXPORT BOOL NSMapMember(NSMapTable *table, const void *key, void **originalKey, void **value);
FOUNDATION_EXPORT void *NSMapGet(NSMapTable *table, const void *key);
FOUNDATION_EXPORT void NSMapInsert(NSMapTable *table, const void *key, const void *value);
FOUNDATION_EXPORT void NSMapInsertKnownAbsent(NSMapTable *table, const void *key, const void *value);
FOUNDATION_EXPORT void *NSMapInsertIfAbsent(NSMapTable *table, const void *key, const void *value);
FOUNDATION_EXPORT void NSMapRemove(NSMapTable *table, const void *key);
FOUNDATION_EXPORT NSMapEnumerator NSEnumerateMapTable(NSMapTable *table);
FOUNDATION_EXPORT BOOL NSNextMapEnumeratorPair(NSMapEnumerator *enumerator, void **key, void **value);
FOUNDATION_EXPORT void NSEndMapTableEnumeration(NSMapEnumerator *enumerator);
FOUNDATION_EXPORT NSUInteger NSCountMapTable(NSMapTable *table);
FOUNDATION_EXPORT NSString *NSStringFromMapTable(NSMapTable *table);
FOUNDATION_EXPORT NSArray *NSAllMapTableKeys(NSMapTable *table);
FOUNDATION_EXPORT NSArray *NSAllMapTableValues(NSMapTable *table);

FOUNDATION_EXPORT const NSMapTableKeyCallBacks NSIntMapKeyCallBacks;
FOUNDATION_EXPORT const NSMapTableKeyCallBacks NSNonOwnedPointerMapKeyCallBacks;
FOUNDATION_EXPORT const NSMapTableKeyCallBacks NSNonOwnedPointerOrNullMapKeyCallBacks;
FOUNDATION_EXPORT const NSMapTableKeyCallBacks NSNonRetainedObjectMapKeyCallBacks;
FOUNDATION_EXPORT const NSMapTableKeyCallBacks NSObjectMapKeyCallBacks;
FOUNDATION_EXPORT const NSMapTableKeyCallBacks NSOwnedPointerMapKeyCallBacks;
FOUNDATION_EXPORT const NSMapTableKeyCallBacks NSIntegerMapKeyCallBacks AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

FOUNDATION_EXPORT const NSMapTableValueCallBacks NSIntMapValueCallBacks;
FOUNDATION_EXPORT const NSMapTableValueCallBacks NSNonOwnedPointerMapValueCallBacks;
FOUNDATION_EXPORT const NSMapTableValueCallBacks NSObjectMapValueCallBacks;
FOUNDATION_EXPORT const NSMapTableValueCallBacks NSNonRetainedObjectMapValueCallBacks;
FOUNDATION_EXPORT const NSMapTableValueCallBacks NSOwnedPointerMapValueCallBacks;
FOUNDATION_EXPORT const NSMapTableValueCallBacks NSIntegerMapValueCallBacks AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
