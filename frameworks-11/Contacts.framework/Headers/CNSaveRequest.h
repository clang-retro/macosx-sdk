/*
 * CNSaveRequest.h: a set of changes to save in the contact store.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/ContactsDefines.h>

@class CNMutableContact, CNMutableGroup;

@interface CNSaveRequest : NSObject
- (void)addContact:(CNMutableContact *)contact toContainerWithIdentifier:(NSString *)identifier;
- (void)updateContact:(CNMutableContact *)contact;
- (void)deleteContact:(CNMutableContact *)contact;
- (void)addGroup:(CNMutableGroup *)group toContainerWithIdentifier:(NSString *)identifier;
- (void)updateGroup:(CNMutableGroup *)group;
- (void)deleteGroup:(CNMutableGroup *)group;
@end
