/*
 * ACAccountStore.h: the database of the accounts of the user.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Accounts documentation.
 */
#import <Accounts/ACDefines.h>

@class ACAccount, ACAccountType, ACAccountCredential;

/* The results of an account renewal. */
enum {
	ACAccountCredentialRenewResultRenewed = 0,
	ACAccountCredentialRenewResultRejected = 1,
	ACAccountCredentialRenewResultFailed = 2
};
typedef NSInteger ACAccountCredentialRenewResult;

typedef void (^ACAccountStoreSaveCompletionHandler)(BOOL success, NSError *error);
typedef void (^ACAccountStoreRemoveCompletionHandler)(BOOL success, NSError *error);
typedef void (^ACAccountStoreRequestAccessCompletionHandler)(BOOL granted, NSError *error);
typedef void (^ACAccountStoreCredentialRenewalHandler)(ACAccountCredentialRenewResult renewResult, NSError *error);

/* Gives access to the accounts of the user. */
ACCOUNTS_CLASS_AVAILABLE(10_8, 5_0)
@interface ACAccountStore : NSObject

@property(readonly, nonatomic) NSArray *accounts;

/* Return the account with IDENTIFIER. */
- (ACAccount *)accountWithIdentifier:(NSString *)identifier;
/* Return the account type with TYPEIDENTIFIER. */
- (ACAccountType *)accountTypeWithAccountTypeIdentifier:(NSString *)typeIdentifier;
/* Return the accounts of ACCOUNTTYPE. */
- (NSArray *)accountsWithAccountType:(ACAccountType *)accountType;
/* Save ACCOUNT in the database. */
- (void)saveAccount:(ACAccount *)account withCompletionHandler:(ACAccountStoreSaveCompletionHandler)completionHandler;
/* Ask the user for access to the accounts of ACCOUNTTYPE. */
- (void)requestAccessToAccountsWithType:(ACAccountType *)accountType options:(NSDictionary *)options completion:(ACAccountStoreRequestAccessCompletionHandler)completion;
/* Renew the credential of ACCOUNT. */
- (void)renewCredentialsForAccount:(ACAccount *)account completion:(ACAccountStoreCredentialRenewalHandler)completionHandler;
/* Remove ACCOUNT from the database. */
- (void)removeAccount:(ACAccount *)account withCompletionHandler:(ACAccountStoreRemoveCompletionHandler)completionHandler;

@end

/* Posted when the accounts in the database change. */
ACCOUNTS_EXTERN NSString *const ACAccountStoreDidChangeNotification;
