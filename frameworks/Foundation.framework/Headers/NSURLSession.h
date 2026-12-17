/*
 * NSURLSession.h: load URL data in tasks of a session (10.9 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSURLRequest.h>
#import <Foundation/NSHTTPCookieStorage.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090

@class NSArray, NSCachedURLResponse, NSData, NSDictionary, NSError,
       NSHTTPCookieStorage, NSHTTPURLResponse, NSInputStream, NSOperationQueue,
       NSOutputStream, NSString, NSURL, NSURLAuthenticationChallenge, NSURLCache,
       NSURLCredential, NSURLCredentialStorage, NSURLProtectionSpace,
       NSURLResponse;
@class NSURLSession, NSURLSessionConfiguration, NSURLSessionTask,
       NSURLSessionDataTask, NSURLSessionUploadTask, NSURLSessionDownloadTask,
       NSURLSessionStreamTask;
@protocol NSURLSessionDelegate;

/* The value of a byte count that the session does not know. */
extern const int64_t NSURLSessionTransferSizeUnknown;

/* The key of the resume data in the userInfo of a download error. */
extern NSString * const NSURLSessionDownloadTaskResumeData;

/* The usual values of the priority property of a task (10.10 and later). */
extern const float NSURLSessionTaskPriorityDefault;
extern const float NSURLSessionTaskPriorityLow;
extern const float NSURLSessionTaskPriorityHigh;

/* The state of a task. */
enum {
	NSURLSessionTaskStateRunning = 0,
	NSURLSessionTaskStateSuspended = 1,
	NSURLSessionTaskStateCanceling = 2,
	NSURLSessionTaskStateCompleted = 3
};
typedef NSInteger NSURLSessionTaskState;

/* What a delegate tells the session to do with a response. */
enum {
	NSURLSessionResponseCancel = 0,
	NSURLSessionResponseAllow = 1,
	NSURLSessionResponseBecomeDownload = 2,
	NSURLSessionResponseBecomeStream = 3
};
typedef NSInteger NSURLSessionResponseDisposition;

/* What a delegate tells the session to do with an authentication challenge. */
enum {
	NSURLSessionAuthChallengeUseCredential = 0,
	NSURLSessionAuthChallengePerformDefaultHandling = 1,
	NSURLSessionAuthChallengeCancelAuthenticationChallenge = 2,
	NSURLSessionAuthChallengeRejectProtectionSpace = 3
};
typedef NSInteger NSURLSessionAuthChallengeDisposition;

/* What a session does when it must wait for a network connection
 * (10.13 and later). */
enum {
	NSURLSessionDelayedRequestContinueLoading = 0,
	NSURLSessionDelayedRequestUseNewRequest = 1,
	NSURLSessionDelayedRequestCancel = 2
};
typedef NSInteger NSURLSessionDelayedRequestDisposition;

/* A group of tasks that use the same configuration. */
@interface NSURLSession : NSObject

/* The shared session. It uses the default configuration and has no delegate. */
+ (NSURLSession *)sharedSession;
+ (NSURLSession *)sessionWithConfiguration:(NSURLSessionConfiguration *)configuration;
+ (NSURLSession *)sessionWithConfiguration:(NSURLSessionConfiguration *)configuration
                                  delegate:(id <NSURLSessionDelegate>)delegate
                             delegateQueue:(NSOperationQueue *)queue;

@property (readonly, retain) NSOperationQueue *delegateQueue;
@property (readonly, retain) id <NSURLSessionDelegate> delegate;
@property (readonly, copy) NSURLSessionConfiguration *configuration;
@property (copy) NSString *sessionDescription;

/* Lets the running tasks complete, then makes the session invalid. */
- (void)finishTasksAndInvalidate;
/* Cancels the tasks and makes the session invalid. */
- (void)invalidateAndCancel;
- (void)resetWithCompletionHandler:(void (^)(void))completionHandler;
- (void)flushWithCompletionHandler:(void (^)(void))completionHandler;
- (void)getTasksWithCompletionHandler:(void (^)(NSArray *dataTasks, NSArray *uploadTasks,
                                                NSArray *downloadTasks))completionHandler;
- (void)getAllTasksWithCompletionHandler:(void (^)(NSArray *tasks))completionHandler;

/* These methods make a task in the suspended state. Call -resume to start it. */
- (NSURLSessionDataTask *)dataTaskWithRequest:(NSURLRequest *)request;
- (NSURLSessionDataTask *)dataTaskWithURL:(NSURL *)url;
- (NSURLSessionUploadTask *)uploadTaskWithRequest:(NSURLRequest *)request fromFile:(NSURL *)fileURL;
- (NSURLSessionUploadTask *)uploadTaskWithRequest:(NSURLRequest *)request fromData:(NSData *)bodyData;
- (NSURLSessionUploadTask *)uploadTaskWithStreamedRequest:(NSURLRequest *)request;
- (NSURLSessionDownloadTask *)downloadTaskWithRequest:(NSURLRequest *)request;
- (NSURLSessionDownloadTask *)downloadTaskWithURL:(NSURL *)url;
- (NSURLSessionDownloadTask *)downloadTaskWithResumeData:(NSData *)resumeData;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
- (NSURLSessionStreamTask *)streamTaskWithHostName:(NSString *)hostname port:(NSInteger)port;
#endif

/* The completion handler variants. The session calls the handler on the
 * delegate queue in place of the delegate methods. */
- (NSURLSessionDataTask *)dataTaskWithRequest:(NSURLRequest *)request
                            completionHandler:(void (^)(NSData *data, NSURLResponse *response,
                                                        NSError *error))completionHandler;
- (NSURLSessionDataTask *)dataTaskWithURL:(NSURL *)url
                        completionHandler:(void (^)(NSData *data, NSURLResponse *response,
                                                    NSError *error))completionHandler;
- (NSURLSessionUploadTask *)uploadTaskWithRequest:(NSURLRequest *)request
                                         fromFile:(NSURL *)fileURL
                                completionHandler:(void (^)(NSData *data, NSURLResponse *response,
                                                            NSError *error))completionHandler;
- (NSURLSessionUploadTask *)uploadTaskWithRequest:(NSURLRequest *)request
                                         fromData:(NSData *)bodyData
                                completionHandler:(void (^)(NSData *data, NSURLResponse *response,
                                                            NSError *error))completionHandler;
- (NSURLSessionDownloadTask *)downloadTaskWithRequest:(NSURLRequest *)request
                                    completionHandler:(void (^)(NSURL *location, NSURLResponse *response,
                                                                NSError *error))completionHandler;
- (NSURLSessionDownloadTask *)downloadTaskWithURL:(NSURL *)url
                                completionHandler:(void (^)(NSURL *location, NSURLResponse *response,
                                                            NSError *error))completionHandler;
- (NSURLSessionDownloadTask *)downloadTaskWithResumeData:(NSData *)resumeData
                                       completionHandler:(void (^)(NSURL *location, NSURLResponse *response,
                                                                   NSError *error))completionHandler;
@end

/* One load of a URL in a session. */
@interface NSURLSessionTask : NSObject <NSCopying>
@property (readonly) NSUInteger taskIdentifier;
@property (readonly, copy) NSURLRequest *originalRequest;
@property (readonly, copy) NSURLRequest *currentRequest;
@property (readonly, copy) NSURLResponse *response;
@property (readonly) int64_t countOfBytesReceived;
@property (readonly) int64_t countOfBytesSent;
@property (readonly) int64_t countOfBytesExpectedToSend;
@property (readonly) int64_t countOfBytesExpectedToReceive;
@property (copy) NSString *taskDescription;
@property (readonly) NSURLSessionTaskState state;
@property (readonly, copy) NSError *error;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
@property float priority;
#endif
- (void)cancel;
- (void)suspend;
- (void)resume;
@end

/* A task that gives the response data to the delegate or the handler. */
@interface NSURLSessionDataTask : NSURLSessionTask
@end

/* A data task that sends a body from a file, from data or from a stream. */
@interface NSURLSessionUploadTask : NSURLSessionDataTask
@end

/* A task that writes the response data to a temporary file. */
@interface NSURLSessionDownloadTask : NSURLSessionTask
/* Cancels the download. The handler gets data to resume it, or nil. */
- (void)cancelByProducingResumeData:(void (^)(NSData *resumeData))completionHandler;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
/* A task with a TCP connection to a host (10.11 and later). */
@interface NSURLSessionStreamTask : NSURLSessionTask
- (void)readDataOfMinLength:(NSUInteger)minBytes maxLength:(NSUInteger)maxBytes
                    timeout:(NSTimeInterval)timeout
          completionHandler:(void (^)(NSData *data, BOOL atEOF, NSError *error))completionHandler;
- (void)writeData:(NSData *)data timeout:(NSTimeInterval)timeout
completionHandler:(void (^)(NSError *error))completionHandler;
- (void)captureStreams;
- (void)closeWrite;
- (void)closeRead;
- (void)startSecureConnection;
@end
#endif

/* The settings of a session. A session copies its configuration. */
@interface NSURLSessionConfiguration : NSObject <NSCopying>
+ (NSURLSessionConfiguration *)defaultSessionConfiguration;
/* A configuration that keeps no cache, cookies or credentials on disk. */
+ (NSURLSessionConfiguration *)ephemeralSessionConfiguration;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
/* A configuration for transfers that continue when the program stops. */
+ (NSURLSessionConfiguration *)backgroundSessionConfigurationWithIdentifier:(NSString *)identifier;
#endif

@property (readonly, copy) NSString *identifier;
@property NSURLRequestCachePolicy requestCachePolicy;
@property NSTimeInterval timeoutIntervalForRequest;
@property NSTimeInterval timeoutIntervalForResource;
@property NSURLRequestNetworkServiceType networkServiceType;
@property BOOL allowsCellularAccess;
@property (getter=isDiscretionary) BOOL discretionary;
@property (copy) NSDictionary *connectionProxyDictionary;
@property BOOL HTTPShouldUsePipelining;
@property BOOL HTTPShouldSetCookies;
@property NSHTTPCookieAcceptPolicy HTTPCookieAcceptPolicy;
@property (copy) NSDictionary *HTTPAdditionalHeaders;
@property NSInteger HTTPMaximumConnectionsPerHost;
@property (retain) NSHTTPCookieStorage *HTTPCookieStorage;
@property (retain) NSURLCredentialStorage *URLCredentialStorage;
@property (retain) NSURLCache *URLCache;
@property (copy) NSArray *protocolClasses;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
@property (copy) NSString *sharedContainerIdentifier;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101300
@property BOOL waitsForConnectivity;
#endif
@end

/* The methods that all session delegates can have. */
@protocol NSURLSessionDelegate <NSObject>
@optional
- (void)URLSession:(NSURLSession *)session didBecomeInvalidWithError:(NSError *)error;
- (void)URLSession:(NSURLSession *)session
    didReceiveChallenge:(NSURLAuthenticationChallenge *)challenge
      completionHandler:(void (^)(NSURLSessionAuthChallengeDisposition disposition,
                                  NSURLCredential *credential))completionHandler;
@end

/* The methods for the events of each task. */
@protocol NSURLSessionTaskDelegate <NSURLSessionDelegate>
@optional
- (void)URLSession:(NSURLSession *)session task:(NSURLSessionTask *)task
    willPerformHTTPRedirection:(NSHTTPURLResponse *)response
                    newRequest:(NSURLRequest *)request
             completionHandler:(void (^)(NSURLRequest *newRequest))completionHandler;
- (void)URLSession:(NSURLSession *)session task:(NSURLSessionTask *)task
    didReceiveChallenge:(NSURLAuthenticationChallenge *)challenge
      completionHandler:(void (^)(NSURLSessionAuthChallengeDisposition disposition,
                                  NSURLCredential *credential))completionHandler;
- (void)URLSession:(NSURLSession *)session task:(NSURLSessionTask *)task
    needNewBodyStream:(void (^)(NSInputStream *bodyStream))completionHandler;
- (void)URLSession:(NSURLSession *)session task:(NSURLSessionTask *)task
    didSendBodyData:(int64_t)bytesSent
     totalBytesSent:(int64_t)totalBytesSent
    totalBytesExpectedToSend:(int64_t)totalBytesExpectedToSend;
- (void)URLSession:(NSURLSession *)session task:(NSURLSessionTask *)task
    didCompleteWithError:(NSError *)error;
@end

/* The methods for the events of a data task. */
@protocol NSURLSessionDataDelegate <NSURLSessionTaskDelegate>
@optional
- (void)URLSession:(NSURLSession *)session dataTask:(NSURLSessionDataTask *)dataTask
    didReceiveResponse:(NSURLResponse *)response
     completionHandler:(void (^)(NSURLSessionResponseDisposition disposition))completionHandler;
- (void)URLSession:(NSURLSession *)session dataTask:(NSURLSessionDataTask *)dataTask
    didBecomeDownloadTask:(NSURLSessionDownloadTask *)downloadTask;
- (void)URLSession:(NSURLSession *)session dataTask:(NSURLSessionDataTask *)dataTask
    didReceiveData:(NSData *)data;
- (void)URLSession:(NSURLSession *)session dataTask:(NSURLSessionDataTask *)dataTask
    willCacheResponse:(NSCachedURLResponse *)proposedResponse
    completionHandler:(void (^)(NSCachedURLResponse *cachedResponse))completionHandler;
@end

/* The methods for the events of a download task. */
@protocol NSURLSessionDownloadDelegate <NSURLSessionTaskDelegate>
/* The file at LOCATION is temporary: move or read it before the method returns. */
- (void)URLSession:(NSURLSession *)session downloadTask:(NSURLSessionDownloadTask *)downloadTask
    didFinishDownloadingToURL:(NSURL *)location;
@optional
- (void)URLSession:(NSURLSession *)session downloadTask:(NSURLSessionDownloadTask *)downloadTask
    didWriteData:(int64_t)bytesWritten
    totalBytesWritten:(int64_t)totalBytesWritten
    totalBytesExpectedToWrite:(int64_t)totalBytesExpectedToWrite;
- (void)URLSession:(NSURLSession *)session downloadTask:(NSURLSessionDownloadTask *)downloadTask
    didResumeAtOffset:(int64_t)fileOffset
    expectedTotalBytes:(int64_t)expectedTotalBytes;
@end

#endif
