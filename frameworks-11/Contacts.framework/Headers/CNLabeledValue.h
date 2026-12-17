/*
 * CNLabeledValue.h: a value of a contact with a label (for example
 * "home"), and the usual labels.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/ContactsDefines.h>

@interface CNLabeledValue : NSObject <NSCopying, NSSecureCoding>
@property (readonly, copy) NSString *identifier;
@property (readonly, copy) NSString *label;
@property (readonly, copy) id value;
+ (instancetype)labeledValueWithLabel:(NSString *)label value:(id)value;
- (instancetype)initWithLabel:(NSString *)label value:(id)value;
- (instancetype)labeledValueBySettingLabel:(NSString *)label;
- (instancetype)labeledValueBySettingValue:(id)value;
- (instancetype)labeledValueBySettingLabel:(NSString *)label value:(id)value;
+ (NSString *)localizedStringForLabel:(NSString *)label;
@end

/* The usual labels. */
CONTACTS_EXTERN NSString * const CNLabelContactRelationAssistant;
CONTACTS_EXTERN NSString * const CNLabelContactRelationBrother;
CONTACTS_EXTERN NSString * const CNLabelContactRelationChild;
CONTACTS_EXTERN NSString * const CNLabelContactRelationDaughter;
CONTACTS_EXTERN NSString * const CNLabelContactRelationFather;
CONTACTS_EXTERN NSString * const CNLabelContactRelationFriend;
CONTACTS_EXTERN NSString * const CNLabelContactRelationManager;
CONTACTS_EXTERN NSString * const CNLabelContactRelationMother;
CONTACTS_EXTERN NSString * const CNLabelContactRelationParent;
CONTACTS_EXTERN NSString * const CNLabelContactRelationPartner;
CONTACTS_EXTERN NSString * const CNLabelContactRelationSister;
CONTACTS_EXTERN NSString * const CNLabelContactRelationSon;
CONTACTS_EXTERN NSString * const CNLabelContactRelationSpouse;
CONTACTS_EXTERN NSString * const CNLabelDateAnniversary;
CONTACTS_EXTERN NSString * const CNLabelEmailiCloud;
CONTACTS_EXTERN NSString * const CNLabelHome;
CONTACTS_EXTERN NSString * const CNLabelOther;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberAssistant;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberCallback;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberCar;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberCompanyMain;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberHomeFax;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberISDN;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberMain;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberMobile;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberOtherFax;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberPager;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberRadio;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberTTY;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberTelex;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberWorkFax;
CONTACTS_EXTERN NSString * const CNLabelPhoneNumberiPhone;
CONTACTS_EXTERN NSString * const CNLabelURLAddressHomePage;
CONTACTS_EXTERN NSString * const CNLabelWork;
