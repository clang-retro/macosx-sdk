/*
 * WebDataSource.h: the data of a page that a WebFrame loads.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <WebKit/WebDocument.h>

@class WebArchive;
@class WebDataSourcePrivate;
@class WebFrame;
@class WebResource;

@interface WebDataSource : NSObject
{
@private
	WebDataSourcePrivate *_private;
}
- (id)initWithRequest:(NSURLRequest *)request;
- (NSData *)data;
- (id <WebDocumentRepresentation>)representation;
- (WebFrame *)webFrame;
- (NSURLRequest *)initialRequest;
- (NSMutableURLRequest *)request;
- (NSURLResponse *)response;
- (NSString *)textEncodingName;
- (BOOL)isLoading;
- (NSString *)pageTitle;
- (NSURL *)unreachableURL;
- (WebArchive *)webArchive AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (WebResource *)mainResource AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)subresources AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (WebResource *)subresourceForURL:(NSURL *)URL AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)addSubresource:(WebResource *)subresource AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
