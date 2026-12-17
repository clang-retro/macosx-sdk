/*
 * CNContactProperty.h: one property of a contact, such as one phone
 * number, that the user selected.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/CNContact.h>

/* One property of a contact. */
@interface CNContactProperty : NSObject <NSCopying, NSSecureCoding>
@property (readonly, copy) CNContact *contact;
@property (readonly, copy) NSString *key;
@property (readonly) id value;
@property (readonly, copy) NSString *identifier;
@property (readonly, copy) NSString *label;
@end
