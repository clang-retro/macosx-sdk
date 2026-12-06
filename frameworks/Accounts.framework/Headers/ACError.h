/*
 * ACError.h: the errors of the Accounts framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Accounts documentation.
 */
#import <Accounts/ACDefines.h>

/* The domain of the errors of the Accounts framework. */
ACCOUNTS_EXTERN NSString *const ACErrorDomain;

/* The error codes. */
enum ACErrorCode {
	ACErrorUnknown = 1,
	ACErrorAccountMissingRequiredProperty,
	ACErrorAccountAuthenticationFailed,
	ACErrorAccountTypeInvalid,
	ACErrorAccountAlreadyExists,
	ACErrorAccountNotFound,
	ACErrorPermissionDenied,
	ACErrorAccessInfoInvalid,
	ACErrorClientPermissionDenied,
	ACErrorAccessDeniedByProtectionPolicy,
	ACErrorCredentialNotFound,
	ACErrorFetchCredentialFailed,
	ACErrorStoreCredentialFailed,
	ACErrorRemoveCredentialFailed,
	ACErrorUpdatingNonexistentAccount,
	ACErrorInvalidClientBundleID
};
typedef enum ACErrorCode ACErrorCode;
