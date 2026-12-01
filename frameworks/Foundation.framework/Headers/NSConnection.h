/*
 * NSConnection.h: the connections of distributed objects.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>

@class NSDistantObjectRequest;
@class NSArray, NSData, NSDictionary, NSDistantObject, NSException, NSMutableData,
	NSPort, NSPortNameServer, NSRunLoop, NSString;

FOUNDATION_EXPORT NSString * const NSConnectionReplyMode;
FOUNDATION_EXPORT NSString * const NSConnectionDidDieNotification;
FOUNDATION_EXPORT NSString * const NSConnectionDidInitializeNotification;
FOUNDATION_EXPORT NSString * const NSFailedAuthenticationException;

/* The keys of the dictionary that -statistics returns. */
FOUNDATION_EXPORT NSString * const NSConnectionRepliesReceived;
FOUNDATION_EXPORT NSString * const NSConnectionRepliesSent;
FOUNDATION_EXPORT NSString * const NSConnectionRequestsReceived;
FOUNDATION_EXPORT NSString * const NSConnectionRequestsSent;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSConnectionDelegate;
#endif

/* A connection between two threads or two processes. */
@interface NSConnection : NSObject {
@private
	void *_retro_NSConnection_reserved[19];
}
+ (NSArray *)allConnections;
+ (NSConnection *)defaultConnection;
+ (id)connectionWithRegisteredName:(NSString *)name host:(NSString *)hostName;
+ (id)connectionWithRegisteredName:(NSString *)name host:(NSString *)hostName usingNameServer:(NSPortNameServer *)server;
+ (NSDistantObject *)rootProxyForConnectionWithRegisteredName:(NSString *)name host:(NSString *)hostName;
+ (NSDistantObject *)rootProxyForConnectionWithRegisteredName:(NSString *)name host:(NSString *)hostName usingNameServer:(NSPortNameServer *)server;
+ (id)serviceConnectionWithName:(NSString *)name rootObject:(id)root usingNameServer:(NSPortNameServer *)server AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (id)serviceConnectionWithName:(NSString *)name rootObject:(id)root AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (id)currentConversation;
+ (id)connectionWithReceivePort:(NSPort *)receivePort sendPort:(NSPort *)sendPort;
- (id)initWithReceivePort:(NSPort *)receivePort sendPort:(NSPort *)sendPort;
- (void)setRequestTimeout:(NSTimeInterval)ti;
- (NSTimeInterval)requestTimeout;
- (void)setReplyTimeout:(NSTimeInterval)ti;
- (NSTimeInterval)replyTimeout;
- (void)setRootObject:(id)anObject;
- (id)rootObject;
- (NSDistantObject *)rootProxy;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (void)setDelegate:(id <NSConnectionDelegate>)anObject;
- (id <NSConnectionDelegate>)delegate;
#else
- (void)setDelegate:(id)anObject;
- (id)delegate;
#endif
- (void)setIndependentConversationQueueing:(BOOL)yorn;
- (BOOL)independentConversationQueueing;
- (BOOL)isValid;
- (void)invalidate;
- (void)addRequestMode:(NSString *)rmode;
- (void)removeRequestMode:(NSString *)rmode;
- (NSArray *)requestModes;
- (BOOL)registerName:(NSString *)name;
- (BOOL)registerName:(NSString *)name withNameServer:(NSPortNameServer *)server;
- (NSPort *)sendPort;
- (NSPort *)receivePort;
- (void)enableMultipleThreads;
- (BOOL)multipleThreadsEnabled;
- (void)addRunLoop:(NSRunLoop *)runloop;
- (void)removeRunLoop:(NSRunLoop *)runloop;
- (void)runInNewThread;
- (NSArray *)remoteObjects;
- (NSArray *)localObjects;
- (NSDictionary *)statistics;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)dispatchWithComponents:(NSArray *)components;
#endif
@end

/* The methods that the delegate of a connection can have. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSConnectionDelegate <NSObject>
@optional
#else
@interface NSObject (NSConnectionDelegateMethods)
#endif
- (BOOL)makeNewConnection:(NSConnection *)conn sender:(NSConnection *)ancestor;
- (BOOL)connection:(NSConnection *)ancestor shouldMakeNewConnection:(NSConnection *)conn;
- (NSData *)authenticationDataForComponents:(NSArray *)components;
- (BOOL)authenticateComponents:(NSArray *)components withData:(NSData *)signature;
- (id)createConversationForConnection:(NSConnection *)conn;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (BOOL)connection:(NSConnection *)connection handleRequest:(NSDistantObjectRequest *)doreq;
#endif
@end

/* A request that a connection receives. */
@interface NSDistantObjectRequest : NSObject
- (NSInvocation *)invocation;
- (NSConnection *)connection;
- (id)conversation;
- (void)replyWithException:(NSException *)exception;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The method that a delegate of a connection can implement to handle
 * each request itself. */
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
@interface NSObject (NSDistantObjectRequestMethods)
- (BOOL)connection:(NSConnection *)connection handleRequest:(NSDistantObjectRequest *)doreq;
@end
#endif
#endif
