/*
 * NSNetServices.h: publish and find Bonjour network services (10.2 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>

@class NSArray, NSData, NSDictionary, NSInputStream, NSOutputStream, NSRunLoop, NSString;

FOUNDATION_EXPORT NSString * const NSNetServicesErrorCode;
FOUNDATION_EXPORT NSString * const NSNetServicesErrorDomain;

/* The error codes of a net service. */
typedef enum {
	NSNetServicesUnknownError = -72000,
	NSNetServicesCollisionError = -72001,
	NSNetServicesNotFoundError = -72002,
	NSNetServicesActivityInProgress = -72003,
	NSNetServicesBadArgumentError = -72004,
	NSNetServicesCancelledError = -72005,
	NSNetServicesInvalidError = -72006,
	NSNetServicesTimeoutError = -72007
} NSNetServicesError;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Options for publishWithOptions:. */
enum {
	NSNetServiceNoAutoRename = 1 << 0
};
typedef NSUInteger NSNetServiceOptions;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSNetServiceDelegate, NSNetServiceBrowserDelegate;
#endif

/* A network service of a domain, a type and a name. */
@interface NSNetService : NSObject {
@private
	id _retro_netService;
	id _retro_delegate;
	id _retro_reserved;
}
- (id)initWithDomain:(NSString *)domain type:(NSString *)type name:(NSString *)name port:(int)port;
- (id)initWithDomain:(NSString *)domain type:(NSString *)type name:(NSString *)name;
- (void)scheduleInRunLoop:(NSRunLoop *)aRunLoop forMode:(NSString *)mode;
- (void)removeFromRunLoop:(NSRunLoop *)aRunLoop forMode:(NSString *)mode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (id <NSNetServiceDelegate>)delegate;
- (void)setDelegate:(id <NSNetServiceDelegate>)delegate;
#else
- (id)delegate;
- (void)setDelegate:(id)delegate;
#endif
- (NSString *)name;
- (NSString *)type;
- (NSString *)domain;
- (NSString *)hostName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)addresses;
- (NSInteger)port AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)publish;
- (void)resolve;
- (void)resolveWithTimeout:(NSTimeInterval)timeout AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)stop;
+ (NSDictionary *)dictionaryFromTXTRecordData:(NSData *)txtData AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (NSData *)dataFromTXTRecordDictionary:(NSDictionary *)txtDictionary AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)setTXTRecordData:(NSData *)recordData AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSData *)TXTRecordData AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)getInputStream:(NSInputStream **)inputStream outputStream:(NSOutputStream **)outputStream AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)startMonitoring AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)stopMonitoring AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)publishWithOptions:(NSNetServiceOptions)options;
#endif
@end

/* Finds the domains and the services of the network. */
@interface NSNetServiceBrowser : NSObject {
@private
	id _retro_netServiceBrowser;
	id _retro_delegate;
	void *_retro_reserved;
}
- (id)init;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (id <NSNetServiceBrowserDelegate>)delegate;
- (void)setDelegate:(id <NSNetServiceBrowserDelegate>)delegate;
#else
- (id)delegate;
- (void)setDelegate:(id)delegate;
#endif
- (void)scheduleInRunLoop:(NSRunLoop *)aRunLoop forMode:(NSString *)mode;
- (void)removeFromRunLoop:(NSRunLoop *)aRunLoop forMode:(NSString *)mode;
- (void)searchForBrowsableDomains AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)searchForRegistrationDomains AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)searchForServicesOfType:(NSString *)type inDomain:(NSString *)domainString;
- (void)stop;
@end

/* The deprecated methods of a net service. */
@interface NSNetService (NSDeprecated)
- (NSString *)protocolSpecificInformation;
- (void)setProtocolSpecificInformation:(NSString *)specificInformation;
@end

/* The deprecated methods of a net service browser. */
@interface NSNetServiceBrowser (NSDeprecated)
- (void)searchForAllDomains;
@end

/* The methods that the delegate of a net service can implement. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSNetServiceDelegate <NSObject>
@optional
#else
@interface NSObject (NSNetServiceDelegateMethods)
#endif
- (void)netServiceWillPublish:(NSNetService *)sender;
- (void)netServiceDidPublish:(NSNetService *)sender;
- (void)netService:(NSNetService *)sender didNotPublish:(NSDictionary *)errorDict;
- (void)netServiceWillResolve:(NSNetService *)sender;
- (void)netServiceDidResolveAddress:(NSNetService *)sender;
- (void)netService:(NSNetService *)sender didNotResolve:(NSDictionary *)errorDict;
- (void)netServiceDidStop:(NSNetService *)sender;
- (void)netService:(NSNetService *)sender didUpdateTXTRecordData:(NSData *)data;
@end

/* The methods that the delegate of a browser can implement. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSNetServiceBrowserDelegate <NSObject>
@optional
#else
@interface NSObject (NSNetServiceBrowserDelegateMethods)
#endif
- (void)netServiceBrowserWillSearch:(NSNetServiceBrowser *)aNetServiceBrowser;
- (void)netServiceBrowserDidStopSearch:(NSNetServiceBrowser *)aNetServiceBrowser;
- (void)netServiceBrowser:(NSNetServiceBrowser *)aNetServiceBrowser didNotSearch:(NSDictionary *)errorDict;
- (void)netServiceBrowser:(NSNetServiceBrowser *)aNetServiceBrowser didFindDomain:(NSString *)domainString moreComing:(BOOL)moreComing;
- (void)netServiceBrowser:(NSNetServiceBrowser *)aNetServiceBrowser didFindService:(NSNetService *)aNetService moreComing:(BOOL)moreComing;
- (void)netServiceBrowser:(NSNetServiceBrowser *)aNetServiceBrowser didRemoveDomain:(NSString *)domainString moreComing:(BOOL)moreComing;
- (void)netServiceBrowser:(NSNetServiceBrowser *)aNetServiceBrowser didRemoveService:(NSNetService *)aNetService moreComing:(BOOL)moreComing;
@end
