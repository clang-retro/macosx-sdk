/*
 * NSScriptKeyValueCoding.h: the key-value coding methods of scripting.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSString;

FOUNDATION_EXPORT NSString *NSOperationNotSupportedForKeyException;

/* Get and change the elements of the to-many relationships of an object,
   for scripting. */
@interface NSObject (NSScriptKeyValueCoding)
- (id)valueAtIndex:(NSUInteger)index inPropertyWithKey:(NSString *)key;
- (id)valueWithName:(NSString *)name inPropertyWithKey:(NSString *)key;
- (id)valueWithUniqueID:(id)uniqueID inPropertyWithKey:(NSString *)key;
- (void)insertValue:(id)value atIndex:(NSUInteger)index inPropertyWithKey:(NSString *)key;
- (void)removeValueAtIndex:(NSUInteger)index fromPropertyWithKey:(NSString *)key;
- (void)replaceValueAtIndex:(NSUInteger)index inPropertyWithKey:(NSString *)key withValue:(id)value;
- (void)insertValue:(id)value inPropertyWithKey:(NSString *)key;
- (id)coerceValue:(id)value forKey:(NSString *)key;
@end
