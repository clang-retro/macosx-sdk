/*
 * NSURLCredential.h: the credentials of an authentication (10.3 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSString;

/* How long a credential is kept. */
typedef enum {
	NSURLCredentialPersistenceNone,
	NSURLCredentialPersistenceForSession,
	NSURLCredentialPersistencePermanent
} NSURLCredentialPersistence;

/* A user name and a password, and how long they are kept. */
@interface NSURLCredential : NSObject <NSCopying> {
@private
	void *_retro_internal;
}
- (id)initWithUser:(NSString *)user password:(NSString *)password persistence:(NSURLCredentialPersistence)persistence;
+ (NSURLCredential *)credentialWithUser:(NSString *)user password:(NSString *)password persistence:(NSURLCredentialPersistence)persistence;
- (NSString *)user;
- (NSString *)password;
- (BOOL)hasPassword;
- (NSURLCredentialPersistence)persistence;
@end
