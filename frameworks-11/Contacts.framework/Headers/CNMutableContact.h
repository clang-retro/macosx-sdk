/*
 * CNMutableContact.h: a contact that you can change.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/CNContact.h>

@interface CNMutableContact : CNContact
@property CNContactType contactType;
@property (copy) NSString *namePrefix;
@property (copy) NSString *givenName;
@property (copy) NSString *middleName;
@property (copy) NSString *familyName;
@property (copy) NSString *previousFamilyName;
@property (copy) NSString *nameSuffix;
@property (copy) NSString *nickname;
@property (copy) NSString *organizationName;
@property (copy) NSString *departmentName;
@property (copy) NSString *jobTitle;
@property (copy) NSString *phoneticGivenName;
@property (copy) NSString *phoneticMiddleName;
@property (copy) NSString *phoneticFamilyName;
@property (copy) NSString *phoneticOrganizationName;
@property (copy) NSString *note;
@property (copy) NSData *imageData;
@property (copy) NSArray *phoneNumbers;
@property (copy) NSArray *emailAddresses;
@property (copy) NSArray *postalAddresses;
@property (copy) NSArray *urlAddresses;
@property (copy) NSArray *contactRelations;
@property (copy) NSArray *socialProfiles;
@property (copy) NSArray *instantMessageAddresses;
@property (copy) NSDateComponents *birthday;
@property (copy) NSDateComponents *nonGregorianBirthday;
@property (copy) NSArray *dates;
@end
