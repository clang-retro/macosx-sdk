/*
 * CNPostalAddress.h: a postal address, and a formatter for it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/ContactsDefines.h>

@interface CNPostalAddress : NSObject <NSCopying, NSMutableCopying, NSSecureCoding>
@property (readonly, copy) NSString *street;
@property (readonly, copy) NSString *subLocality;
@property (readonly, copy) NSString *city;
@property (readonly, copy) NSString *subAdministrativeArea;
@property (readonly, copy) NSString *state;
@property (readonly, copy) NSString *postalCode;
@property (readonly, copy) NSString *country;
@property (readonly, copy) NSString *ISOCountryCode;
+ (NSString *)localizedStringForKey:(NSString *)key;
@end

@interface CNMutablePostalAddress : CNPostalAddress
@property (copy) NSString *street;
@property (copy) NSString *subLocality;
@property (copy) NSString *city;
@property (copy) NSString *subAdministrativeArea;
@property (copy) NSString *state;
@property (copy) NSString *postalCode;
@property (copy) NSString *country;
@property (copy) NSString *ISOCountryCode;
@end

/* The style of a formatted postal address. */
enum {
	CNPostalAddressFormatterStyleMailingAddress = 0
};
typedef NSInteger CNPostalAddressFormatterStyle;

@interface CNPostalAddressFormatter : NSFormatter
+ (NSString *)stringFromPostalAddress:(CNPostalAddress *)postalAddress
		style:(CNPostalAddressFormatterStyle)style;
- (NSString *)stringFromPostalAddress:(CNPostalAddress *)postalAddress;
@property CNPostalAddressFormatterStyle style;
@end

/* The keys of the properties of a postal address. */
CONTACTS_EXTERN NSString * const CNPostalAddressCityKey;
CONTACTS_EXTERN NSString * const CNPostalAddressCountryKey;
CONTACTS_EXTERN NSString * const CNPostalAddressISOCountryCodeKey;
CONTACTS_EXTERN NSString * const CNPostalAddressPostalCodeKey;
CONTACTS_EXTERN NSString * const CNPostalAddressStateKey;
CONTACTS_EXTERN NSString * const CNPostalAddressStreetKey;
CONTACTS_EXTERN NSString * const CNPostalAddressSubAdministrativeAreaKey;
CONTACTS_EXTERN NSString * const CNPostalAddressSubLocalityKey;
