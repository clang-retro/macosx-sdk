/*
 * CNContactVCardSerialization.h: convert contacts to and from vCard data.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/CNContact.h>

@interface CNContactVCardSerialization : NSObject
+ (id <CNKeyDescriptor>)descriptorForRequiredKeys;
+ (NSData *)dataWithContacts:(NSArray *)contacts error:(NSError **)error;
+ (NSArray *)contactsWithData:(NSData *)data error:(NSError **)error;
@end
