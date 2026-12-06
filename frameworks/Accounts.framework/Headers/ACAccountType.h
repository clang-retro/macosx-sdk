/*
 * ACAccountType.h: the type of an account, such as Twitter or Facebook.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Accounts documentation.
 */
#import <Accounts/ACDefines.h>

/* The identifiers of the account types. */
ACCOUNTS_EXTERN NSString *const ACAccountTypeIdentifierTwitter;
ACCOUNTS_EXTERN NSString *const ACAccountTypeIdentifierFacebook;
ACCOUNTS_EXTERN NSString *const ACAccountTypeIdentifierSinaWeibo;

/* The keys of the options of a Facebook access request. */
ACCOUNTS_EXTERN NSString *const ACFacebookAppIdKey;
ACCOUNTS_EXTERN NSString *const ACFacebookPermissionsKey;
ACCOUNTS_EXTERN NSString *const ACFacebookAudienceKey;

/* The values of ACFacebookAudienceKey. */
ACCOUNTS_EXTERN NSString *const ACFacebookAudienceEveryone;
ACCOUNTS_EXTERN NSString *const ACFacebookAudienceFriends;
ACCOUNTS_EXTERN NSString *const ACFacebookAudienceOnlyMe;

/* The type of an account. */
ACCOUNTS_CLASS_AVAILABLE(10_8, 5_0)
@interface ACAccountType : NSObject

@property(readonly, nonatomic) NSString *accountTypeDescription;
@property(readonly, nonatomic) NSString *identifier;
@property(readonly, nonatomic) BOOL accessGranted;

@end
