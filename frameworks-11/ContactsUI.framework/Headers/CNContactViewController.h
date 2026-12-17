/*
 * CNContactViewController.h: a view controller that shows one contact
 * (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts UI documentation.
 */
#import <AppKit/AppKit.h>
#import <Contacts/Contacts.h>

/* A view controller that shows a contact card. */
@interface CNContactViewController : NSViewController
+ (id <CNKeyDescriptor>)descriptorForRequiredKeys;
@property (copy) CNContact *contact;
@end
