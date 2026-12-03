/*
 * NSURLDownload.h: download the resource of a URL to a file (10.3 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSData, NSError, NSString, NSURLAuthenticationChallenge, NSURLRequest, NSURLResponse, NSURLProtectionSpace;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSURLDownloadInternal;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@protocol NSURLDownloadDelegate;
#endif

/* Loads a request into a file and decodes the file if it can. */
@interface NSURLDownload : NSObject {
@private
	void *_retro_internal;
}
+ (BOOL)canResumeDownloadDecodedWithEncodingMIMEType:(NSString *)MIMEType;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (id)initWithRequest:(NSURLRequest *)request delegate:(id <NSURLDownloadDelegate>)delegate;
#else
- (id)initWithRequest:(NSURLRequest *)request delegate:(id)delegate;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (id)initWithResumeData:(NSData *)resumeData delegate:(id <NSURLDownloadDelegate>)delegate path:(NSString *)path;
#else
- (id)initWithResumeData:(NSData *)resumeData delegate:(id)delegate path:(NSString *)path;
#endif
- (void)cancel;
- (void)setDestination:(NSString *)path allowOverwrite:(BOOL)allowOverwrite;
- (NSURLRequest *)request;
- (NSData *)resumeData;
- (void)setDeletesFileUponFailure:(BOOL)deletesFileUponFailure;
- (BOOL)deletesFileUponFailure;
@end

/* The methods that the delegate of a download can implement. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@protocol NSURLDownloadDelegate <NSObject>
@optional
#else
@interface NSObject (NSURLDownloadDelegate)
#endif
- (void)downloadDidBegin:(NSURLDownload *)download;
- (NSURLRequest *)download:(NSURLDownload *)download willSendRequest:(NSURLRequest *)request redirectResponse:(NSURLResponse *)redirectResponse;
- (void)download:(NSURLDownload *)download didReceiveAuthenticationChallenge:(NSURLAuthenticationChallenge *)challenge;
- (void)download:(NSURLDownload *)download didCancelAuthenticationChallenge:(NSURLAuthenticationChallenge *)challenge;
- (void)download:(NSURLDownload *)download didReceiveResponse:(NSURLResponse *)response;
- (void)download:(NSURLDownload *)download willResumeWithResponse:(NSURLResponse *)response fromByte:(long long)startingByte;
- (void)download:(NSURLDownload *)download didReceiveDataOfLength:(NSUInteger)length;
- (BOOL)download:(NSURLDownload *)download shouldDecodeSourceDataOfMIMEType:(NSString *)encodingType;
- (void)download:(NSURLDownload *)download decideDestinationWithSuggestedFilename:(NSString *)filename;
- (void)download:(NSURLDownload *)download didCreateDestination:(NSString *)path;
- (void)downloadDidFinish:(NSURLDownload *)download;
- (void)download:(NSURLDownload *)download didFailWithError:(NSError *)error;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (BOOL)download:(NSURLDownload *)download canAuthenticateAgainstProtectionSpace:(NSURLProtectionSpace *)protectionSpace;
- (BOOL)downloadShouldUseCredentialStorage:(NSURLDownload *)download;
#endif
@end
