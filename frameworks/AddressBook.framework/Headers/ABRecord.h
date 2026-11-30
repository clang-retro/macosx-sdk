/*
 * ABRecord.h: the base class of the records of the Address Book.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#import <Foundation/Foundation.h>
#import <AddressBook/ABTypedefs.h>

/* A record: a person or a group. */
@interface ABRecord : NSObject {
	void *_retro_ABRecord_reserved[4];
}
/* Return the value of a property, or nil. */
- (id)valueForProperty:(NSString *)property;
/* Set the value of a property. Return NO if the value is not valid. */
- (BOOL)setValue:(id)value forProperty:(NSString *)property;
/* Remove the value of a property. */
- (BOOL)removeValueForProperty:(NSString *)property;
/* Return the unique identifier of the record. */
- (NSString *)uniqueId;
/* Return YES if the record cannot be changed (Mac OS X 10.4 and later). */
- (BOOL)isReadOnly;
@end
