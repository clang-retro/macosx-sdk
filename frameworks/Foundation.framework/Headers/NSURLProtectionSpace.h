/*
 * NSURLProtectionSpace.h: the server or the realm that needs
 * authentication (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#include <Security/Security.h>
#endif

@class NSString, NSArray;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSURLProtectionSpaceInternal;
#endif

FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceHTTPProxy;
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceHTTPSProxy;
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceFTPProxy;
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceSOCKSProxy;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The protocols of a protection space (10.5 and later). */
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceHTTP AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceHTTPS AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceFTP AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceFTPS AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodDefault;
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodHTTPBasic;
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodHTTPDigest;
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodHTMLForm;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The NTLM and Negotiate (Kerberos) methods (10.5 and later). */
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodNTLM AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodNegotiate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* A host, a port, a protocol, a realm and an authentication method. */
@interface NSURLProtectionSpace : NSObject <NSCopying> {
@private
	void *_retro_internal;
}
- (id)initWithHost:(NSString *)host port:(NSInteger)port protocol:(NSString *)protocol realm:(NSString *)realm authenticationMethod:(NSString *)authenticationMethod;
- (id)initWithProxyHost:(NSString *)host port:(NSInteger)port type:(NSString *)type realm:(NSString *)realm authenticationMethod:(NSString *)authenticationMethod;
- (NSString *)realm;
- (BOOL)receivesCredentialSecurely;
- (BOOL)isProxy;
- (NSString *)host;
- (NSInteger)port;
- (NSString *)proxyType;
- (NSString *)protocol;
- (NSString *)authenticationMethod;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The certificate authorities that a server accepts for a client certificate. */
@interface NSURLProtectionSpace (NSClientCertificateSpace)
- (NSArray *)distinguishedNames;
@end

/* The trust of a server, for the server trust authentication method. */
@interface NSURLProtectionSpace (NSServerTrustValidationSpace)
- (SecTrustRef)serverTrust;
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The authentication methods that use certificates. */
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodClientCertificate;
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodServerTrust;
#endif
