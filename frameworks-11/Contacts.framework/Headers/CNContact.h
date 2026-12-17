/*
 * CNContact.h: a contact: its names, organization, phone numbers,
 * addresses and dates. The object cannot change.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/ContactsDefines.h>

@class CNContactProperty;

/* The kind of a contact. */
enum {
	CNContactTypePerson = 0,
	CNContactTypeOrganization = 1
};
typedef NSInteger CNContactType;

/* The order of the contacts in a fetch. */
enum {
	CNContactSortOrderNone = 0,
	CNContactSortOrderUserDefault = 1,
	CNContactSortOrderGivenName = 2,
	CNContactSortOrderFamilyName = 3
};
typedef NSInteger CNContactSortOrder;

/* A key of a property to fetch: an NSString or a key descriptor. */
@protocol CNKeyDescriptor <NSObject, NSSecureCoding, NSCopying>
@end

@interface NSString (Contacts) <CNKeyDescriptor>
@end

@interface CNContact : NSObject <NSCopying, NSMutableCopying, NSSecureCoding>
@property (readonly, copy) NSString *identifier;
@property (readonly) CNContactType contactType;
@property (readonly, copy) NSString *namePrefix;
@property (readonly, copy) NSString *givenName;
@property (readonly, copy) NSString *middleName;
@property (readonly, copy) NSString *familyName;
@property (readonly, copy) NSString *previousFamilyName;
@property (readonly, copy) NSString *nameSuffix;
@property (readonly, copy) NSString *nickname;
@property (readonly, copy) NSString *organizationName;
@property (readonly, copy) NSString *departmentName;
@property (readonly, copy) NSString *jobTitle;
@property (readonly, copy) NSString *phoneticGivenName;
@property (readonly, copy) NSString *phoneticMiddleName;
@property (readonly, copy) NSString *phoneticFamilyName;
@property (readonly, copy) NSString *phoneticOrganizationName;
@property (readonly, copy) NSString *note;
@property (readonly, copy) NSData *imageData;
@property (readonly, copy) NSData *thumbnailImageData;
@property (readonly) BOOL imageDataAvailable;
@property (readonly, copy) NSArray *phoneNumbers;
@property (readonly, copy) NSArray *emailAddresses;
@property (readonly, copy) NSArray *postalAddresses;
@property (readonly, copy) NSArray *urlAddresses;
@property (readonly, copy) NSArray *contactRelations;
@property (readonly, copy) NSArray *socialProfiles;
@property (readonly, copy) NSArray *instantMessageAddresses;
@property (readonly, copy) NSDateComponents *birthday;
@property (readonly, copy) NSDateComponents *nonGregorianBirthday;
@property (readonly, copy) NSArray *dates;

+ (NSString *)localizedStringForKey:(NSString *)key;
+ (NSComparator)comparatorForNameSortOrder:(CNContactSortOrder)sortOrder;
+ (id <CNKeyDescriptor>)descriptorForAllComparatorKeys;
- (BOOL)isKeyAvailable:(NSString *)key;
- (BOOL)areKeysAvailable:(NSArray *)keyDescriptors;
- (BOOL)isUnifiedWithContactWithIdentifier:(NSString *)contactIdentifier;

+ (NSPredicate *)predicateForContactsMatchingName:(NSString *)name;
+ (NSPredicate *)predicateForContactsWithIdentifiers:(NSArray *)identifiers;
+ (NSPredicate *)predicateForContactsInGroupWithIdentifier:(NSString *)groupIdentifier;
+ (NSPredicate *)predicateForContactsInContainerWithIdentifier:(NSString *)containerIdentifier;
@end

/* The keys of the properties of a contact. */
CONTACTS_EXTERN NSString * const CNContactTypeKey;
CONTACTS_EXTERN NSString * const CNContactDatesKey;
CONTACTS_EXTERN NSString * const CNContactRelationsKey;
CONTACTS_EXTERN NSString * const CNContactPhoneticOrganizationNameKey;
CONTACTS_EXTERN NSString * const CNContactBirthdayKey;
CONTACTS_EXTERN NSString * const CNContactDepartmentNameKey;
CONTACTS_EXTERN NSString * const CNContactEmailAddressesKey;
CONTACTS_EXTERN NSString * const CNContactFamilyNameKey;
CONTACTS_EXTERN NSString * const CNContactGivenNameKey;
CONTACTS_EXTERN NSString * const CNContactIdentifierKey;
CONTACTS_EXTERN NSString * const CNContactImageDataAvailableKey;
CONTACTS_EXTERN NSString * const CNContactImageDataKey;
CONTACTS_EXTERN NSString * const CNContactInstantMessageAddressesKey;
CONTACTS_EXTERN NSString * const CNContactJobTitleKey;
CONTACTS_EXTERN NSString * const CNContactMiddleNameKey;
CONTACTS_EXTERN NSString * const CNContactNamePrefixKey;
CONTACTS_EXTERN NSString * const CNContactNameSuffixKey;
CONTACTS_EXTERN NSString * const CNContactNicknameKey;
CONTACTS_EXTERN NSString * const CNContactNonGregorianBirthdayKey;
CONTACTS_EXTERN NSString * const CNContactNoteKey;
CONTACTS_EXTERN NSString * const CNContactOrganizationNameKey;
CONTACTS_EXTERN NSString * const CNContactPhoneNumbersKey;
CONTACTS_EXTERN NSString * const CNContactPhoneticFamilyNameKey;
CONTACTS_EXTERN NSString * const CNContactPhoneticGivenNameKey;
CONTACTS_EXTERN NSString * const CNContactPhoneticMiddleNameKey;
CONTACTS_EXTERN NSString * const CNContactPostalAddressesKey;
CONTACTS_EXTERN NSString * const CNContactPreviousFamilyNameKey;
CONTACTS_EXTERN NSString * const CNContactSocialProfilesKey;
CONTACTS_EXTERN NSString * const CNContactThumbnailImageDataKey;
CONTACTS_EXTERN NSString * const CNContactUrlAddressesKey;
