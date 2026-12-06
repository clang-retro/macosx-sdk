/*
 * ACAccount.h: an account of the user, such as a Twitter account.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Accounts documentation.
 */
#import <Accounts/ACDefines.h>

@class ACAccountType, ACAccountCredential;

/* An account of the user. */
ACCOUNTS_CLASS_AVAILABLE(10_8, 5_0)
@interface ACAccount : NSObject

/* Initialize a new account of TYPE. */
- (id)initWithAccountType:(ACAccountType *)type;

@property(readonly, nonatomic) NSString *identifier;
@property(retain, nonatomic) ACAccountType *accountType;
@property(copy, nonatomic) NSString *accountDescription;
@property(copy, nonatomic) NSString *username;
@property(retain, nonatomic) ACAccountCredential *credential;

@end
