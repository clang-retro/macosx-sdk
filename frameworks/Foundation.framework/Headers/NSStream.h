/*
 * NSStream.h: streams of bytes (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSData, NSDictionary, NSError, NSHost, NSInputStream, NSOutputStream, NSRunLoop, NSString, NSURL;

/* The states of a stream. */
typedef enum {
	NSStreamStatusNotOpen = 0,
	NSStreamStatusOpening = 1,
	NSStreamStatusOpen = 2,
	NSStreamStatusReading = 3,
	NSStreamStatusWriting = 4,
	NSStreamStatusAtEnd = 5,
	NSStreamStatusClosed = 6,
	NSStreamStatusError = 7
} NSStreamStatus;

/* The events that a stream sends to its delegate. */
typedef enum {
	NSStreamEventNone = 0,
	NSStreamEventOpenCompleted = 1 << 0,
	NSStreamEventHasBytesAvailable = 1 << 1,
	NSStreamEventHasSpaceAvailable = 1 << 2,
	NSStreamEventErrorOccurred = 1 << 3,
	NSStreamEventEndEncountered = 1 << 4
} NSStreamEvent;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSStreamDelegate;
#endif

/* The abstract class of input and output streams. */
@interface NSStream : NSObject
- (void)open;
- (void)close;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (id <NSStreamDelegate>)delegate;
- (void)setDelegate:(id <NSStreamDelegate>)delegate;
#else
- (id)delegate;
- (void)setDelegate:(id)delegate;
#endif
- (id)propertyForKey:(NSString *)key;
- (BOOL)setProperty:(id)property forKey:(NSString *)key;
- (void)scheduleInRunLoop:(NSRunLoop *)aRunLoop forMode:(NSString *)mode;
- (void)removeFromRunLoop:(NSRunLoop *)aRunLoop forMode:(NSString *)mode;
- (NSStreamStatus)streamStatus;
- (NSError *)streamError;
@end

/* A stream that bytes are read from. */
@interface NSInputStream : NSStream
- (NSInteger)read:(uint8_t *)buffer maxLength:(NSUInteger)len;
- (BOOL)getBuffer:(uint8_t **)buffer length:(NSUInteger *)len;
- (BOOL)hasBytesAvailable;
@end

/* A stream that bytes are written to. */
@interface NSOutputStream : NSStream
- (NSInteger)write:(const uint8_t *)buffer maxLength:(NSUInteger)len;
- (BOOL)hasSpaceAvailable;
@end

@interface NSStream (NSSocketStreamCreationExtensions)
+ (void)getStreamsToHost:(NSHost *)host port:(NSInteger)port inputStream:(NSInputStream **)inputStream outputStream:(NSOutputStream **)outputStream;
@end

@interface NSInputStream (NSInputStreamExtensions)
- (id)initWithData:(NSData *)data;
- (id)initWithFileAtPath:(NSString *)path;
+ (id)inputStreamWithData:(NSData *)data;
+ (id)inputStreamWithFileAtPath:(NSString *)path;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (id)inputStreamWithURL:(NSURL *)url;
- (id)initWithURL:(NSURL *)url;
#endif
@end

@interface NSOutputStream (NSOutputStreamExtensions)
- (id)initToMemory;
- (id)initToBuffer:(uint8_t *)buffer capacity:(NSUInteger)capacity;
- (id)initToFileAtPath:(NSString *)path append:(BOOL)shouldAppend;
+ (id)outputStreamToMemory;
+ (id)outputStreamToBuffer:(uint8_t *)buffer capacity:(NSUInteger)capacity;
+ (id)outputStreamToFileAtPath:(NSString *)path append:(BOOL)shouldAppend;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (id)outputStreamWithURL:(NSURL *)url append:(BOOL)flag;
- (id)initWithURL:(NSURL *)url append:(BOOL)flag;
#endif
@end

/* The method that the delegate of a stream implements. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSStreamDelegate <NSObject>
@optional
#else
@interface NSObject (NSStreamDelegateEventExtensions)
#endif
- (void)stream:(NSStream *)aStream handleEvent:(NSStreamEvent)eventCode;
@end

FOUNDATION_EXPORT NSString * const NSStreamSocketSecurityLevelKey;
FOUNDATION_EXPORT NSString * const NSStreamSocketSecurityLevelNone;
FOUNDATION_EXPORT NSString * const NSStreamSocketSecurityLevelSSLv2;
FOUNDATION_EXPORT NSString * const NSStreamSocketSecurityLevelSSLv3;
FOUNDATION_EXPORT NSString * const NSStreamSocketSecurityLevelTLSv1;
FOUNDATION_EXPORT NSString * const NSStreamSocketSecurityLevelNegotiatedSSL;
FOUNDATION_EXPORT NSString * const NSStreamSOCKSProxyConfigurationKey;
FOUNDATION_EXPORT NSString * const NSStreamSOCKSProxyHostKey;
FOUNDATION_EXPORT NSString * const NSStreamSOCKSProxyPortKey;
FOUNDATION_EXPORT NSString * const NSStreamSOCKSProxyVersionKey;
FOUNDATION_EXPORT NSString * const NSStreamSOCKSProxyUserKey;
FOUNDATION_EXPORT NSString * const NSStreamSOCKSProxyPasswordKey;
FOUNDATION_EXPORT NSString * const NSStreamSOCKSProxyVersion4;
FOUNDATION_EXPORT NSString * const NSStreamSOCKSProxyVersion5;
FOUNDATION_EXPORT NSString * const NSStreamDataWrittenToMemoryStreamKey;
FOUNDATION_EXPORT NSString * const NSStreamFileCurrentOffsetKey;
FOUNDATION_EXPORT NSString * const NSStreamSocketSSLErrorDomain;
FOUNDATION_EXPORT NSString * const NSStreamSOCKSErrorDomain;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The property key and the values of the network service type of a stream. */
FOUNDATION_EXPORT NSString * const NSStreamNetworkServiceType;
FOUNDATION_EXPORT NSString * const NSStreamNetworkServiceTypeVoIP;
FOUNDATION_EXPORT NSString * const NSStreamNetworkServiceTypeVideo;
FOUNDATION_EXPORT NSString * const NSStreamNetworkServiceTypeBackground;
FOUNDATION_EXPORT NSString * const NSStreamNetworkServiceTypeVoice;
#endif
