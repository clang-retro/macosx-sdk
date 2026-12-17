/*
 * CNValues.h: the small values of a contact: phone numbers,
 * relations, social profiles and instant message addresses.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/ContactsDefines.h>

@interface CNPhoneNumber : NSObject <NSCopying, NSSecureCoding>
+ (instancetype)phoneNumberWithStringValue:(NSString *)stringValue;
- (instancetype)initWithStringValue:(NSString *)string;
@property (readonly, copy) NSString *stringValue;
@end

@interface CNContactRelation : NSObject <NSCopying, NSSecureCoding>
+ (instancetype)contactRelationWithName:(NSString *)name;
- (instancetype)initWithName:(NSString *)name;
@property (readonly, copy) NSString *name;
@end

@interface CNSocialProfile : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithUrlString:(NSString *)urlString username:(NSString *)username
		userIdentifier:(NSString *)userIdentifier service:(NSString *)service;
@property (readonly, copy) NSString *urlString;
@property (readonly, copy) NSString *username;
@property (readonly, copy) NSString *userIdentifier;
@property (readonly, copy) NSString *service;
+ (NSString *)localizedStringForKey:(NSString *)key;
+ (NSString *)localizedStringForService:(NSString *)service;
@end

@interface CNInstantMessageAddress : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithUsername:(NSString *)username service:(NSString *)service;
@property (readonly, copy) NSString *username;
@property (readonly, copy) NSString *service;
+ (NSString *)localizedStringForKey:(NSString *)key;
+ (NSString *)localizedStringForService:(NSString *)service;
@end

CONTACTS_EXTERN NSString * const CNInstantMessageAddressServiceKey;
CONTACTS_EXTERN NSString * const CNInstantMessageAddressUserIdentifierKey;
CONTACTS_EXTERN NSString * const CNInstantMessageAddressUsernameKey;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceAIM;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceFacebook;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceGaduGadu;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceGoogleTalk;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceICQ;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceJabber;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceMSN;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceQQ;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceSkype;
CONTACTS_EXTERN NSString * const CNInstantMessageServiceYahoo;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceFacebook;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceFlickr;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceGameCenter;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceKey;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceLinkedIn;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceMySpace;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceSinaWeibo;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceTencentWeibo;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceTwitter;
CONTACTS_EXTERN NSString * const CNSocialProfileServiceYelp;
CONTACTS_EXTERN NSString * const CNSocialProfileURLStringKey;
CONTACTS_EXTERN NSString * const CNSocialProfileUserIdentifierKey;
CONTACTS_EXTERN NSString * const CNSocialProfileUsernameKey;
