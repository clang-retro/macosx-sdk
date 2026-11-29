/*
 * NSURLProtectionSpace.h: the server or the realm that needs
 * authentication (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSString;

FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceHTTPProxy;
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceHTTPSProxy;
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceFTPProxy;
FOUNDATION_EXPORT NSString * const NSURLProtectionSpaceSOCKSProxy;
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodDefault;
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodHTTPBasic;
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodHTTPDigest;
FOUNDATION_EXPORT NSString * const NSURLAuthenticationMethodHTMLForm;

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
