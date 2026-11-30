/*
 * XGAuthenticator.h: the authenticators of a connection: the base class, Kerberos (GSS) and password (two-way random) (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Xgrid Foundation documentation.
 */
#import <Foundation/Foundation.h>

@class XGConnection;

@interface XGAuthenticator : NSObject
{
@private
	id _authenticatorInternal;
}
- (XGConnection *)connection;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (void)beginAuthentication;
- (void)authenticationDidSucceed;
- (void)authenticationDidFail:(NSError *)error;
@end

/* An authenticator that uses Kerberos (GSS-API). */
@interface XGGSSAuthenticator : XGAuthenticator
{
@private
	id _gssAuthenticatorInternal;
}
- (NSString *)servicePrincipal;
- (void)setServicePrincipal:(NSString *)servicePrincipal;
@end

/* An authenticator that uses a password. */
@interface XGTwoWayRandomAuthenticator : XGAuthenticator
{
@private
	id _twoWayRandomAuthenticatorInternal;
}
- (NSString *)password;
- (void)setPassword:(NSString *)password;
@end
