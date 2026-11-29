/*
 * NSURLHandle.h: the old interface that loads the resources of URLs. Use
 * NSURLConnection (10.3 and later) in new programs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSURL, NSMutableArray, NSMutableData, NSData, NSString;
@class NSURLHandle;

FOUNDATION_EXPORT NSString * const NSHTTPPropertyStatusCodeKey;
FOUNDATION_EXPORT NSString * const NSHTTPPropertyStatusReasonKey;
FOUNDATION_EXPORT NSString * const NSHTTPPropertyServerHTTPVersionKey;
FOUNDATION_EXPORT NSString * const NSHTTPPropertyRedirectionHeadersKey;
FOUNDATION_EXPORT NSString * const NSHTTPPropertyErrorPageDataKey;
FOUNDATION_EXPORT NSString * const NSHTTPPropertyHTTPProxy;
FOUNDATION_EXPORT NSString * const NSFTPPropertyUserLoginKey;
FOUNDATION_EXPORT NSString * const NSFTPPropertyUserPasswordKey;
FOUNDATION_EXPORT NSString * const NSFTPPropertyActiveTransferModeKey;
FOUNDATION_EXPORT NSString * const NSFTPPropertyFileOffsetKey;
FOUNDATION_EXPORT NSString * const NSFTPPropertyFTPProxy;

/* The states of a URL handle. */
typedef enum {
	NSURLHandleNotLoaded = 0,
	NSURLHandleLoadSucceeded,
	NSURLHandleLoadInProgress,
	NSURLHandleLoadFailed
} NSURLHandleStatus;

/* The methods that the client of a URL handle implements. */
@protocol NSURLHandleClient
- (void)URLHandle:(NSURLHandle *)sender resourceDataDidBecomeAvailable:(NSData *)newBytes;
- (void)URLHandleResourceDidBeginLoading:(NSURLHandle *)sender;
- (void)URLHandleResourceDidFinishLoading:(NSURLHandle *)sender;
- (void)URLHandleResourceDidCancelLoading:(NSURLHandle *)sender;
- (void)URLHandle:(NSURLHandle *)sender resourceDidFailLoadingWithReason:(NSString *)reason;
@end

/* Loads the resource of a URL. */
@interface NSURLHandle : NSObject {
@private
	NSMutableArray *_retro_clients;
	id _retro_data;
	NSURLHandleStatus _retro_status;
	NSInteger _retro_reserved;
}
+ (void)registerURLHandleClass:(Class)anURLHandleSubclass;
+ (Class)URLHandleClassForURL:(NSURL *)anURL;
- (NSURLHandleStatus)status;
- (NSString *)failureReason;
- (void)addClient:(id <NSURLHandleClient>)client;
- (void)removeClient:(id <NSURLHandleClient>)client;
- (void)loadInBackground;
- (void)cancelLoadInBackground;
- (NSData *)resourceData;
- (NSData *)availableResourceData;
- (long long)expectedResourceDataSize;
- (void)flushCachedData;
- (void)backgroundLoadDidFailWithReason:(NSString *)reason;
- (void)didLoadBytes:(NSData *)newBytes loadComplete:(BOOL)yorn;
+ (BOOL)canInitWithURL:(NSURL *)anURL;
+ (NSURLHandle *)cachedHandleForURL:(NSURL *)anURL;
- (id)initWithURL:(NSURL *)anURL cached:(BOOL)willCache;
- (id)propertyForKey:(NSString *)propertyKey;
- (id)propertyForKeyIfAvailable:(NSString *)propertyKey;
- (BOOL)writeProperty:(id)propertyValue forKey:(NSString *)propertyKey;
- (BOOL)writeData:(NSData *)data;
- (NSData *)loadInForeground;
- (void)beginLoadInBackground;
- (void)endLoadInBackground;
@end
