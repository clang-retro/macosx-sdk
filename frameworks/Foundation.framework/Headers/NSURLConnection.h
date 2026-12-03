/*
 * NSURLConnection.h: load the resource of a URL request (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSCachedURLResponse, NSData, NSError, NSURLAuthenticationChallenge, NSURLRequest, NSURLResponse, NSRunLoop, NSString, NSURLProtectionSpace, NSInputStream;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSURLConnectionInternal;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSOperationQueue;
#endif

/* Loads a request and sends the data to its delegate. */
@interface NSURLConnection : NSObject {
@private
	void *_retro_internal;
}
+ (BOOL)canHandleRequest:(NSURLRequest *)request;
+ (NSURLConnection *)connectionWithRequest:(NSURLRequest *)request delegate:(id)delegate;
- (id)initWithRequest:(NSURLRequest *)request delegate:(id)delegate;
- (id)initWithRequest:(NSURLRequest *)request delegate:(id)delegate startImmediately:(BOOL)startImmediately AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)start AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)scheduleInRunLoop:(NSRunLoop *)aRunLoop forMode:(NSString *)mode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)unscheduleFromRunLoop:(NSRunLoop *)aRunLoop forMode:(NSString *)mode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)cancel;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)setDelegateQueue:(NSOperationQueue *)queue;
#endif
@end

/* The methods that the delegate of a connection can implement. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@protocol NSURLConnectionDelegate <NSObject>
@optional
#else
@interface NSObject (NSURLConnectionDelegate)
#endif
- (NSURLRequest *)connection:(NSURLConnection *)connection willSendRequest:(NSURLRequest *)request redirectResponse:(NSURLResponse *)response;
- (void)connection:(NSURLConnection *)connection didReceiveAuthenticationChallenge:(NSURLAuthenticationChallenge *)challenge;
- (void)connection:(NSURLConnection *)connection didCancelAuthenticationChallenge:(NSURLAuthenticationChallenge *)challenge;
- (void)connection:(NSURLConnection *)connection didReceiveResponse:(NSURLResponse *)response;
- (void)connection:(NSURLConnection *)connection didReceiveData:(NSData *)data;
- (void)connectionDidFinishLoading:(NSURLConnection *)connection;
- (void)connection:(NSURLConnection *)connection didFailWithError:(NSError *)error;
- (NSCachedURLResponse *)connection:(NSURLConnection *)connection willCacheResponse:(NSCachedURLResponse *)cachedResponse;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (BOOL)connection:(NSURLConnection *)connection canAuthenticateAgainstProtectionSpace:(NSURLProtectionSpace *)protectionSpace;
- (void)connection:(NSURLConnection *)connection didSendBodyData:(NSInteger)bytesWritten totalBytesWritten:(NSInteger)totalBytesWritten totalBytesExpectedToWrite:(NSInteger)totalBytesExpectedToWrite;
- (NSInputStream *)connection:(NSURLConnection *)connection needNewBodyStream:(NSURLRequest *)request;
- (BOOL)connectionShouldUseCredentialStorage:(NSURLConnection *)connection;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)connection:(NSURLConnection *)connection willSendRequestForAuthenticationChallenge:(NSURLAuthenticationChallenge *)challenge;
#endif
@end

@interface NSURLConnection (NSURLConnectionSynchronousLoading)
+ (NSData *)sendSynchronousRequest:(NSURLRequest *)request returningResponse:(NSURLResponse **)response error:(NSError **)error;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Loads a request and gives the result to a block on an operation queue. */
@interface NSURLConnection (NSURLConnectionQueuedLoading)
#if NS_BLOCKS_AVAILABLE
+ (void)sendAsynchronousRequest:(NSURLRequest *)request queue:(NSOperationQueue *)queue completionHandler:(void (^)(NSURLResponse *, NSData *, NSError *))handler;
#endif
@end
#endif
