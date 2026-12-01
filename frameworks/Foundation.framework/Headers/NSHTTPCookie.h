/*
 * NSHTTPCookie.h: HTTP cookies (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSArray, NSDate, NSDictionary, NSNumber, NSString, NSURL;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSHTTPCookieInternal;
#endif

FOUNDATION_EXPORT NSString * const NSHTTPCookieName;
FOUNDATION_EXPORT NSString * const NSHTTPCookieValue;
FOUNDATION_EXPORT NSString * const NSHTTPCookieOriginURL;
FOUNDATION_EXPORT NSString * const NSHTTPCookieVersion;
FOUNDATION_EXPORT NSString * const NSHTTPCookieDomain;
FOUNDATION_EXPORT NSString * const NSHTTPCookiePath;
FOUNDATION_EXPORT NSString * const NSHTTPCookieSecure;
FOUNDATION_EXPORT NSString * const NSHTTPCookieExpires;
FOUNDATION_EXPORT NSString * const NSHTTPCookieComment;
FOUNDATION_EXPORT NSString * const NSHTTPCookieCommentURL;
FOUNDATION_EXPORT NSString * const NSHTTPCookieDiscard;
FOUNDATION_EXPORT NSString * const NSHTTPCookieMaximumAge;
FOUNDATION_EXPORT NSString * const NSHTTPCookiePort;

/* An HTTP cookie: a name, a value and the properties of the cookie. */
@interface NSHTTPCookie : NSObject {
@private
	void *_retro_internal;
}
- (id)initWithProperties:(NSDictionary *)properties;
+ (id)cookieWithProperties:(NSDictionary *)properties;
+ (NSDictionary *)requestHeaderFieldsWithCookies:(NSArray *)cookies;
+ (NSArray *)cookiesWithResponseHeaderFields:(NSDictionary *)headerFields forURL:(NSURL *)URL;
- (NSDictionary *)properties;
- (NSUInteger)version;
- (NSString *)name;
- (NSString *)value;
- (NSDate *)expiresDate;
- (BOOL)isSessionOnly;
- (NSString *)domain;
- (NSString *)path;
- (BOOL)isSecure;
- (NSString *)comment;
- (NSURL *)commentURL;
- (NSArray *)portList;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (BOOL)isHTTPOnly;
#endif
@end
