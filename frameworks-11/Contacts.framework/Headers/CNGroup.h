/*
 * CNGroup.h: the groups and the containers of contacts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/ContactsDefines.h>

@interface CNGroup : NSObject <NSCopying, NSMutableCopying, NSSecureCoding>
@property (readonly, copy) NSString *identifier;
@property (readonly, copy) NSString *name;
+ (NSPredicate *)predicateForGroupsWithIdentifiers:(NSArray *)identifiers;
+ (NSPredicate *)predicateForGroupsInContainerWithIdentifier:(NSString *)containerIdentifier;
@end

@interface CNMutableGroup : CNGroup
@property (copy) NSString *name;
@end

/* The kind of a container. */
enum {
	CNContainerTypeUnassigned = 0,
	CNContainerTypeLocal = 1,
	CNContainerTypeExchange = 2,
	CNContainerTypeCardDAV = 3
};
typedef NSInteger CNContainerType;

@interface CNContainer : NSObject <NSCopying, NSSecureCoding>
@property (readonly, copy) NSString *identifier;
@property (readonly, copy) NSString *name;
@property (readonly) CNContainerType type;
+ (NSPredicate *)predicateForContainersWithIdentifiers:(NSArray *)identifiers;
+ (NSPredicate *)predicateForContainerOfContactWithIdentifier:(NSString *)contactIdentifier;
+ (NSPredicate *)predicateForContainerOfGroupWithIdentifier:(NSString *)groupIdentifier;
@end

CONTACTS_EXTERN NSString * const CNContainerIdentifierKey;
CONTACTS_EXTERN NSString * const CNContainerNameKey;
CONTACTS_EXTERN NSString * const CNContainerTypeKey;
CONTACTS_EXTERN NSString * const CNGroupCreationDateKey;
CONTACTS_EXTERN NSString * const CNGroupIdentifierKey;
CONTACTS_EXTERN NSString * const CNGroupModificationDateKey;
CONTACTS_EXTERN NSString * const CNGroupNameKey;
