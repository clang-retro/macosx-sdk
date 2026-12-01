/*
 * NSURLResponse.h: the responses to URL requests (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSDictionary, NSString, NSURL, NSURLRequest;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSHTTPURLResponseInternal, NSURLResponseInternal;
#endif

#define NSURLResponseUnknownLength ((long long)-1)

/* The metadata of the response to a request. */
@interface NSURLResponse : NSObject <NSCoding, NSCopying> {
@private
	void *_retro_internal;
}
- (id)initWithURL:(NSURL *)URL MIMEType:(NSString *)MIMEType expectedContentLength:(NSInteger)length textEncodingName:(NSString *)name;
- (NSURL *)URL;
- (NSString *)MIMEType;
- (long long)expectedContentLength;
- (NSString *)textEncodingName;
- (NSString *)suggestedFilename;
@end

/* The response to an HTTP request. */
@interface NSHTTPURLResponse : NSURLResponse {
@private
	void *_retro_httpInternal;
}
- (NSInteger)statusCode;
- (NSDictionary *)allHeaderFields;
+ (NSString *)localizedStringForStatusCode:(NSInteger)statusCode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (id)initWithURL:(NSURL *)url statusCode:(NSInteger)statusCode HTTPVersion:(NSString *)HTTPVersion headerFields:(NSDictionary *)headerFields;
#endif
@end
