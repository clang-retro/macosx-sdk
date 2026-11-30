/*
 * ABMultiValue.h: the values of the multi-value properties of the
 * Address Book: lists of labeled values with identifiers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#import <Foundation/Foundation.h>
#import <AddressBook/ABTypedefs.h>

/* A list of labeled values that cannot be changed. */
@interface ABMultiValue : NSObject <NSCopying, NSMutableCopying> {
	void *_retro_ABMultiValue_reserved[4];
}
- (NSUInteger)count;
- (id)valueAtIndex:(NSUInteger)index;
- (NSString *)labelAtIndex:(NSUInteger)index;
- (NSString *)identifierAtIndex:(NSUInteger)index;
- (NSUInteger)indexForIdentifier:(NSString *)identifier;
- (NSString *)primaryIdentifier;
- (ABPropertyType)propertyType;
@end

/* A list of labeled values that can be changed. */
@interface ABMutableMultiValue : ABMultiValue
/* Add a value. Return the identifier of the new value. */
- (NSString *)addValue:(id)value withLabel:(NSString *)label;
- (NSString *)insertValue:(id)value withLabel:(NSString *)label atIndex:(NSUInteger)index;
- (BOOL)removeValueAndLabelAtIndex:(NSUInteger)index;
- (BOOL)replaceValueAtIndex:(NSUInteger)index withValue:(id)value;
- (BOOL)replaceLabelAtIndex:(NSUInteger)index withLabel:(NSString *)label;
- (BOOL)setPrimaryIdentifier:(NSString *)identifier;
@end
