/*
 * NSURLRequest.h: requests to load a URL (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>

@class NSData, NSDictionary, NSInputStream, NSString, NSURL;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSURLRequestInternal;
#endif

/* How a request uses the cache. */
typedef enum {
	NSURLRequestUseProtocolCachePolicy = 0,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
	NSURLRequestReloadIgnoringLocalCacheData = 1,
	NSURLRequestReloadIgnoringLocalAndRemoteCacheData = 4,
	NSURLRequestReloadIgnoringCacheData = NSURLRequestReloadIgnoringLocalCacheData,
#else
	NSURLRequestReloadIgnoringCacheData = 1,
#endif
	NSURLRequestReturnCacheDataElseLoad = 2,
	NSURLRequestReturnCacheDataDontLoad = 3
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
	,
	NSURLRequestReloadRevalidatingCacheData = 5
#endif
} NSURLRequestCachePolicy;

/* A request: a URL, a cache policy, a timeout and the HTTP fields. */
@interface NSURLRequest : NSObject <NSCoding, NSCopying, NSMutableCopying> {
@private
	void *_retro_internal;
}
+ (id)requestWithURL:(NSURL *)URL;
+ (id)requestWithURL:(NSURL *)URL cachePolicy:(NSURLRequestCachePolicy)cachePolicy timeoutInterval:(NSTimeInterval)timeoutInterval;
- (id)initWithURL:(NSURL *)URL;
- (id)initWithURL:(NSURL *)URL cachePolicy:(NSURLRequestCachePolicy)cachePolicy timeoutInterval:(NSTimeInterval)timeoutInterval;
- (NSURL *)URL;
- (NSURLRequestCachePolicy)cachePolicy;
- (NSTimeInterval)timeoutInterval;
- (NSURL *)mainDocumentURL;
@end

/* A request that can change after it is made. */
@interface NSMutableURLRequest : NSURLRequest
- (void)setURL:(NSURL *)URL;
- (void)setCachePolicy:(NSURLRequestCachePolicy)policy;
- (void)setTimeoutInterval:(NSTimeInterval)seconds;
- (void)setMainDocumentURL:(NSURL *)URL;
@end

@interface NSURLRequest (NSHTTPURLRequest)
- (NSString *)HTTPMethod;
- (NSDictionary *)allHTTPHeaderFields;
- (NSString *)valueForHTTPHeaderField:(NSString *)field;
- (NSData *)HTTPBody;
- (NSInputStream *)HTTPBodyStream AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)HTTPShouldHandleCookies;
@end

@interface NSMutableURLRequest (NSMutableHTTPURLRequest)
- (void)setHTTPMethod:(NSString *)method;
- (void)setAllHTTPHeaderFields:(NSDictionary *)headerFields;
- (void)setValue:(NSString *)value forHTTPHeaderField:(NSString *)field;
- (void)addValue:(NSString *)value forHTTPHeaderField:(NSString *)field;
- (void)setHTTPBody:(NSData *)data;
- (void)setHTTPBodyStream:(NSInputStream *)inputStream AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setHTTPShouldHandleCookies:(BOOL)should;
@end
