/*
 * SLRequest.h: a request to the HTTP interface of a social networking service.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Social documentation.
 */
#import <Foundation/Foundation.h>
#import <Social/SLServiceTypes.h>

@class ACAccount;

/* The HTTP methods of a request. */
enum {
	SLRequestMethodGET,
	SLRequestMethodPOST,
	SLRequestMethodDELETE
};
typedef NSInteger SLRequestMethod;

/* The block that receives the response of a request. */
typedef void (^SLRequestHandler)(NSData *responseData, NSHTTPURLResponse *urlResponse, NSError *error);

/* A request to a social networking service. */
@interface SLRequest : NSObject

/* Return a request to URL of the service SERVICETYPE. */
+ (SLRequest *)requestForServiceType:(NSString *)serviceType requestMethod:(SLRequestMethod)requestMethod URL:(NSURL *)url parameters:(NSDictionary *)parameters;

@property(retain) ACAccount *account;
@property(readonly) SLRequestMethod requestMethod;
@property(readonly) NSURL *URL;
@property(readonly) NSDictionary *parameters;

/* Add a part to a multipart POST request. */
- (void)addMultipartData:(NSData *)data withName:(NSString *)name type:(NSString *)type filename:(NSString *)filename;
/* Return an OAuth-signed URL request. */
- (NSURLRequest *)preparedURLRequest;
/* Send the request, then call HANDLER. */
- (void)performRequestWithHandler:(SLRequestHandler)handler;

@end
