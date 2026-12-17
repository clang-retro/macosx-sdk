/*
 * CNContactStore.h: the database of contacts: fetch, enumerate and
 * save contacts, groups and containers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/CNContact.h>

@class CNContactFetchRequest, CNSaveRequest;

/* The kind of data that the app asks permission for. */
enum {
	CNEntityTypeContacts = 0
};
typedef NSInteger CNEntityType;

/* The state of the permission of the app. */
enum {
	CNAuthorizationStatusNotDetermined = 0,
	CNAuthorizationStatusRestricted = 1,
	CNAuthorizationStatusDenied = 2,
	CNAuthorizationStatusAuthorized = 3
};
typedef NSInteger CNAuthorizationStatus;

@interface CNContactStore : NSObject
+ (CNAuthorizationStatus)authorizationStatusForEntityType:(CNEntityType)entityType;
- (void)requestAccessForEntityType:(CNEntityType)entityType
		completionHandler:(void (^)(BOOL granted, NSError *error))completionHandler;
- (NSArray *)unifiedContactsMatchingPredicate:(NSPredicate *)predicate keysToFetch:(NSArray *)keys
		error:(NSError **)error;
- (CNContact *)unifiedContactWithIdentifier:(NSString *)identifier keysToFetch:(NSArray *)keys
		error:(NSError **)error;
- (CNContact *)unifiedMeContactWithKeysToFetch:(NSArray *)keys error:(NSError **)error;
- (BOOL)enumerateContactsWithFetchRequest:(CNContactFetchRequest *)fetchRequest error:(NSError **)error
		usingBlock:(void (^)(CNContact *contact, BOOL *stop))block;
- (NSArray *)groupsMatchingPredicate:(NSPredicate *)predicate error:(NSError **)error;
- (NSArray *)containersMatchingPredicate:(NSPredicate *)predicate error:(NSError **)error;
- (BOOL)executeSaveRequest:(CNSaveRequest *)saveRequest error:(NSError **)error;
- (NSString *)defaultContainerIdentifier;
@end

/* The notification that the store sends when it changes. */
CONTACTS_EXTERN NSString * const CNContactStoreDidChangeNotification;

/* A request for an enumeration of contacts. */
@interface CNContactFetchRequest : NSObject <NSSecureCoding>
- (instancetype)initWithKeysToFetch:(NSArray *)keysToFetch;
@property (copy) NSPredicate *predicate;
@property (copy) NSArray *keysToFetch;
@property BOOL mutableObjects;
@property BOOL unifyResults;
@property CNContactSortOrder sortOrder;
@end
