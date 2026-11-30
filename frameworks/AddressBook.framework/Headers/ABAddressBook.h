/*
 * ABAddressBook.h: the address book of the user.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#import <Foundation/Foundation.h>
#import <AddressBook/ABTypedefs.h>
#import <AddressBook/ABGlobals.h>

@class ABRecord;
@class ABPerson;
@class ABSearchElement;

/* The database of people and groups. */
@interface ABAddressBook : NSObject {
	void *_retro_ABAddressBook_reserved[13];
}
/* Return the address book of the user. */
+ (ABAddressBook *)sharedAddressBook;
- (NSArray *)recordsMatchingSearchElement:(ABSearchElement *)search;
- (BOOL)save;
- (BOOL)hasUnsavedChanges;
/* The record of the user. */
- (ABPerson *)me;
- (void)setMe:(ABPerson *)moi;
/* Mac OS X 10.3 and later. */
- (ABRecord *)recordForUniqueId:(NSString *)uniqueId;
- (NSString *)recordClassFromUniqueId:(NSString *)uniqueId;
- (NSAttributedString *)formattedAddressFromDictionary:(NSDictionary *)address;
- (NSString *)defaultCountryCode;
- (NSInteger)defaultNameOrdering;
/* All records. */
- (BOOL)addRecord:(ABRecord *)record;
- (BOOL)removeRecord:(ABRecord *)record;
- (NSArray *)people;
- (NSArray *)groups;
@end
