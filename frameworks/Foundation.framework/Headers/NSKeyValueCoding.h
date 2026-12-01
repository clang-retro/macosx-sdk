/*
 * NSKeyValueCoding.h: get and set the properties of objects by name.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSArray.h>
#import <Foundation/NSDictionary.h>
#import <Foundation/NSSet.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <Foundation/NSOrderedSet.h>
#endif

@class NSError, NSString, NSMutableArray, NSMutableSet;

FOUNDATION_EXPORT NSString * const NSUndefinedKeyException;

/* The old exception of an unknown key, and the keys of its user info
   dictionary. Use NSUndefinedKeyException in new programs. */
FOUNDATION_EXPORT NSString *NSUnknownKeyException DEPRECATED_IN_MAC_OS_X_VERSION_10_3_AND_LATER;
FOUNDATION_EXPORT NSString *NSTargetObjectUserInfoKey DEPRECATED_IN_MAC_OS_X_VERSION_10_3_AND_LATER;
FOUNDATION_EXPORT NSString *NSUnknownUserInfoKey DEPRECATED_IN_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The operators of a key path, such as @sum. */
FOUNDATION_EXPORT NSString * const NSAverageKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSCountKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSDistinctUnionOfArraysKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSDistinctUnionOfObjectsKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSDistinctUnionOfSetsKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSMaximumKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSMinimumKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSSumKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSUnionOfArraysKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSUnionOfObjectsKeyValueOperator;
FOUNDATION_EXPORT NSString * const NSUnionOfSetsKeyValueOperator;

/* The key-value coding methods of every object. */
@interface NSObject (NSKeyValueCoding)
+ (BOOL)accessInstanceVariablesDirectly;
- (id)valueForKey:(NSString *)key;
- (void)setValue:(id)value forKey:(NSString *)key;
- (BOOL)validateValue:(id *)ioValue forKey:(NSString *)inKey error:(NSError **)outError;
- (NSMutableArray *)mutableArrayValueForKey:(NSString *)key;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (NSMutableOrderedSet *)mutableOrderedSetValueForKey:(NSString *)key;
#endif
- (NSMutableSet *)mutableSetValueForKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)valueForKeyPath:(NSString *)keyPath;
- (void)setValue:(id)value forKeyPath:(NSString *)keyPath;
- (BOOL)validateValue:(id *)ioValue forKeyPath:(NSString *)inKeyPath error:(NSError **)outError;
- (NSMutableArray *)mutableArrayValueForKeyPath:(NSString *)keyPath;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (NSMutableOrderedSet *)mutableOrderedSetValueForKeyPath:(NSString *)keyPath;
#endif
- (NSMutableSet *)mutableSetValueForKeyPath:(NSString *)keyPath AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)valueForUndefinedKey:(NSString *)key;
- (void)setValue:(id)value forUndefinedKey:(NSString *)key;
- (void)setNilValueForKey:(NSString *)key;
- (NSDictionary *)dictionaryWithValuesForKeys:(NSArray *)keys;
- (void)setValuesForKeysWithDictionary:(NSDictionary *)keyedValues;
@end

@interface NSArray (NSKeyValueCoding)
- (id)valueForKey:(NSString *)key;
- (void)setValue:(id)value forKey:(NSString *)key;
@end

@interface NSDictionary (NSKeyValueCoding)
- (id)valueForKey:(NSString *)key;
@end

@interface NSMutableDictionary (NSKeyValueCoding)
- (void)setValue:(id)value forKey:(NSString *)key;
@end

@interface NSSet (NSKeyValueCoding)
- (id)valueForKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setValue:(id)value forKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@interface NSOrderedSet (NSKeyValueCoding)
- (id)valueForKey:(NSString *)key;
- (void)setValue:(id)value forKey:(NSString *)key;
@end
#endif

/* The methods of 10.0 to 10.2. Use the methods above in new programs. */
@interface NSObject (NSDeprecatedKeyValueCoding)
+ (BOOL)useStoredAccessor;
- (id)storedValueForKey:(NSString *)key;
- (void)takeStoredValue:(id)value forKey:(NSString *)key;
- (void)takeValue:(id)value forKey:(NSString *)key;
- (void)takeValue:(id)value forKeyPath:(NSString *)keyPath;
- (id)handleQueryWithUnboundKey:(NSString *)key;
- (void)handleTakeValue:(id)value forUnboundKey:(NSString *)key;
- (void)unableToSetNilForKey:(NSString *)key;
- (NSDictionary *)valuesForKeys:(NSArray *)keys;
- (void)takeValuesFromDictionary:(NSDictionary *)properties;
@end
