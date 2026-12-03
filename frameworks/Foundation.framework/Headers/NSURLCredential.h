/*
 * NSURLCredential.h: the credentials of an authentication (10.3 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#include <Security/Security.h>
#endif

@class NSString, NSArray;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSURLCredentialInternal;
#endif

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
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
- (id)initWithUser:(NSString *)user password:(NSString *)password persistence:(NSURLCredentialPersistence)persistence;
+ (NSURLCredential *)credentialWithUser:(NSString *)user password:(NSString *)password persistence:(NSURLCredentialPersistence)persistence;
- (NSString *)user;
- (NSString *)password;
- (BOOL)hasPassword;
#endif
- (NSURLCredentialPersistence)persistence;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* A credential of a user name and a password. */
@interface NSURLCredential (NSInternetPassword)
- (id)initWithUser:(NSString *)user password:(NSString *)password persistence:(NSURLCredentialPersistence)persistence;
+ (NSURLCredential *)credentialWithUser:(NSString *)user password:(NSString *)password persistence:(NSURLCredentialPersistence)persistence;
- (NSString *)user;
- (NSString *)password;
- (BOOL)hasPassword;
@end

/* A credential of a client certificate. */
@interface NSURLCredential (NSClientCertificate)
- (id)initWithIdentity:(SecIdentityRef)identity certificates:(NSArray *)certArray persistence:(NSURLCredentialPersistence)persistence;
+ (NSURLCredential *)credentialWithIdentity:(SecIdentityRef)identity certificates:(NSArray *)certArray persistence:(NSURLCredentialPersistence)persistence;
- (SecIdentityRef)identity;
- (NSArray *)certificates;
@end

/* A credential that accepts the trust of a server. */
@interface NSURLCredential (NSServerTrust)
- (id)initWithTrust:(SecTrustRef)trust;
+ (NSURLCredential *)credentialForTrust:(SecTrustRef)trust;
@end
#endif
