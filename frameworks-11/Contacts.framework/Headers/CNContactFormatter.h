/*
 * CNContactFormatter.h: make the full name of a contact.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/CNContact.h>

/* The style of a formatted name. */
enum {
	CNContactFormatterStyleFullName = 0,
	CNContactFormatterStylePhoneticFullName = 1
};
typedef NSInteger CNContactFormatterStyle;

/* The order of the parts of a name. */
enum {
	CNContactDisplayNameOrderUserDefault = 0,
	CNContactDisplayNameOrderGivenNameFirst = 1,
	CNContactDisplayNameOrderFamilyNameFirst = 2
};
typedef NSInteger CNContactDisplayNameOrder;

@interface CNContactFormatter : NSFormatter <NSSecureCoding>
+ (id <CNKeyDescriptor>)descriptorForRequiredKeysForStyle:(CNContactFormatterStyle)style;
+ (NSString *)stringFromContact:(CNContact *)contact style:(CNContactFormatterStyle)style;
+ (CNContactDisplayNameOrder)nameOrderForContact:(CNContact *)contact;
+ (NSString *)delimiterForContact:(CNContact *)contact;
@property CNContactFormatterStyle style;
- (NSString *)stringFromContact:(CNContact *)contact;
@end
