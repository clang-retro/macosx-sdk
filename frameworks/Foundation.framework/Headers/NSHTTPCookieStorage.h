/*
 * NSHTTPCookieStorage.h: the store of the HTTP cookies of the user (10.3
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSArray, NSHTTPCookie, NSURL, NSString;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSHTTPCookieStorageInternal;
#endif

/* Which cookies the storage accepts. */
typedef enum {
	NSHTTPCookieAcceptPolicyAlways,
	NSHTTPCookieAcceptPolicyNever,
	NSHTTPCookieAcceptPolicyOnlyFromMainDocumentDomain
} NSHTTPCookieAcceptPolicy;

/* The shared store of the cookies. */
@interface NSHTTPCookieStorage : NSObject {
@private
	void *_retro_internal;
}
+ (NSHTTPCookieStorage *)sharedHTTPCookieStorage;
- (NSArray *)cookies;
- (void)setCookie:(NSHTTPCookie *)cookie;
- (void)deleteCookie:(NSHTTPCookie *)cookie;
- (NSArray *)cookiesForURL:(NSURL *)URL;
- (void)setCookies:(NSArray *)cookies forURL:(NSURL *)URL mainDocumentURL:(NSURL *)mainDocumentURL;
- (NSHTTPCookieAcceptPolicy)cookieAcceptPolicy;
- (void)setCookieAcceptPolicy:(NSHTTPCookieAcceptPolicy)cookieAcceptPolicy;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 && MAC_OS_X_VERSION_MAX_ALLOWED < 1070
- (id)initWithStorageLocation:(NSURL *)url;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (NSArray *)sortedCookiesUsingDescriptors:(NSArray *)sortOrder;
#endif
@end

FOUNDATION_EXPORT NSString * const NSHTTPCookieManagerAcceptPolicyChangedNotification;
FOUNDATION_EXPORT NSString * const NSHTTPCookieManagerCookiesChangedNotification;
