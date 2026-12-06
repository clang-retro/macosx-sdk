/*
 * ACAccountCredential.h: the credential of an account.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Accounts documentation.
 */
#import <Accounts/ACDefines.h>

/* The OAuth credential of an account. */
ACCOUNTS_CLASS_AVAILABLE(10_8, 5_0)
@interface ACAccountCredential : NSObject

/* Initialize with an OAuth token and its secret. */
- (id)initWithOAuthToken:(NSString *)token tokenSecret:(NSString *)secret;
/* Initialize with an OAuth 2 token, its refresh token and its expiry date. */
- (id)initWithOAuth2Token:(NSString *)token refreshToken:(NSString *)refreshToken expiryDate:(NSDate *)expiryDate;

@property(copy, nonatomic) NSString *oauthToken;

@end
