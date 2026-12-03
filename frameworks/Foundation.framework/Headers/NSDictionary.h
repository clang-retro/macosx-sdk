/*
 * NSDictionary.h: collections of key and value pairs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSEnumerator.h>

@class NSArray, NSString, NSSet, NSURL, NSError;

/* A set of key and value pairs that does not change after it is made. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@interface NSDictionary : NSObject <NSCopying, NSMutableCopying, NSCoding, NSFastEnumeration>
#else
@interface NSDictionary : NSObject <NSCopying, NSMutableCopying, NSCoding>
#endif
- (unsigned)count;
- (NSEnumerator *)keyEnumerator;
- (id)objectForKey:(id)aKey;
@end

@interface NSDictionary (NSExtendedDictionary)
- (NSArray *)allKeys;
- (NSArray *)allKeysForObject:(id)anObject;
- (NSArray *)allValues;
- (NSString *)description;
- (BOOL)isEqualToDictionary:(NSDictionary *)otherDictionary;
- (NSEnumerator *)objectEnumerator;
- (NSArray *)objectsForKeys:(NSArray *)keys notFoundMarker:(id)marker;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAuxiliaryFile;
- (NSArray *)keysSortedByValueUsingSelector:(SEL)comparator;
@end

@interface NSDictionary (NSDictionaryCreation)
+ (id)dictionary;
+ (id)dictionaryWithContentsOfFile:(NSString *)path;
+ (id)dictionaryWithObjects:(NSArray *)objects forKeys:(NSArray *)keys;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
+ (id)dictionaryWithObjects:(const id *)objects forKeys:(const id *)keys count:(unsigned)count;
#else
+ (id)dictionaryWithObjects:(id *)objects forKeys:(id *)keys count:(unsigned)count;
#endif
+ (id)dictionaryWithObjectsAndKeys:(id)firstObject, ... NS_REQUIRES_NIL_TERMINATION;
+ (id)dictionaryWithDictionary:(NSDictionary *)dict;
+ (id)dictionaryWithObject:(id)object forKey:(id)key;
- (id)initWithContentsOfFile:(NSString *)path;
- (id)initWithObjects:(NSArray *)objects forKeys:(NSArray *)keys;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (id)initWithObjects:(const id *)objects forKeys:(const id *)keys count:(unsigned)count;
#else
- (id)initWithObjects:(id *)objects forKeys:(id *)keys count:(unsigned)count;
#endif
- (id)initWithObjectsAndKeys:(id)firstObject, ... NS_REQUIRES_NIL_TERMINATION;
- (id)initWithDictionary:(NSDictionary *)otherDictionary;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (id)dictionaryWithContentsOfURL:(NSURL *)url;
- (NSString *)descriptionInStringsFileFormat;
- (NSString *)descriptionWithLocale:(id)locale indent:(NSUInteger)indent;
- (NSString *)descriptionWithLocale:(id)locale;
- (void)getObjects:(id *)objects andKeys:(id *)keys;
- (id)initWithContentsOfURL:(NSURL *)url;
- (id)initWithDictionary:(NSDictionary *)dictionary copyItems:(BOOL)flag;
- (BOOL)writeToURL:(NSURL *)url atomically:(BOOL)atomically;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
- (void)enumerateKeysAndObjectsUsingBlock:(void (^)(id, id, BOOL *))block;
- (void)enumerateKeysAndObjectsWithOptions:(NSEnumerationOptions)options usingBlock:(void (^)(id, id, BOOL *))block;
- (NSSet *)keysOfEntriesPassingTest:(BOOL (^)(id, id, BOOL *))predicate;
- (NSSet *)keysOfEntriesWithOptions:(NSEnumerationOptions)opts passingTest:(BOOL (^)(id, id, BOOL *))predicate;
- (NSArray *)keysSortedByValueUsingComparator:(NSComparator)cmptr;
- (NSArray *)keysSortedByValueWithOptions:(NSSortOptions)opts usingComparator:(NSComparator)cmptr;
#endif
#endif
@end

/* A set of key and value pairs that can change after it is made. */
@interface NSMutableDictionary : NSDictionary
- (void)removeObjectForKey:(id)aKey;
- (void)setObject:(id)anObject forKey:(id)aKey;
@end

@interface NSMutableDictionary (NSExtendedMutableDictionary)
- (void)addEntriesFromDictionary:(NSDictionary *)otherDictionary;
- (void)removeAllObjects;
- (void)removeObjectsForKeys:(NSArray *)keyArray;
- (void)setDictionary:(NSDictionary *)otherDictionary;
@end

@interface NSMutableDictionary (NSMutableDictionaryCreation)
+ (id)dictionaryWithCapacity:(unsigned)numItems;
- (id)initWithCapacity:(unsigned)numItems;
@end
