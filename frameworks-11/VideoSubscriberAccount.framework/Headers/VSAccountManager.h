/*
 * VSAccountManager.h: the object that asks for access to the TV
 * provider account of the user, and the metadata requests (macOS 10.14
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Subscriber Account documentation.
 */
#import <VideoSubscriberAccount/VSFoundation.h>
#import <AppKit/AppKit.h>

@protocol VSAccountManagerDelegate;

/* The state of the access of the app to the account. */
enum {
	VSAccountAccessStatusNotDetermined = 0,
	VSAccountAccessStatusRestricted = 1,
	VSAccountAccessStatusDenied = 2,
	VSAccountAccessStatusGranted = 3
};
typedef NSInteger VSAccountAccessStatus;

VS_EXPORT NSString * const VSCheckAccessOptionPrompt;
VS_EXPORT NSString * const VSAccountProviderAuthenticationSchemeSAML;

/* The response of the TV provider to a metadata request. */
@interface VSAccountProviderResponse : NSObject
@property (readonly, copy) NSString *authenticationScheme;
@property (readonly, copy) NSString *status;
@property (readonly, copy) NSString *body;
@end

/* The metadata of the account. */
@interface VSAccountMetadata : NSObject
@property (readonly, copy) NSString *accountProviderIdentifier;
@property (readonly, copy) NSDate *authenticationExpirationDate;
@property (readonly, copy) NSData *verificationData;
@property (readonly, copy) NSString *SAMLAttributeQueryResponse;
@property (readonly, strong) VSAccountProviderResponse *accountProviderResponse;
@end

/* A request for the metadata of the account. */
@interface VSAccountMetadataRequest : NSObject
@property (copy) NSString *channelIdentifier;
@property (copy) NSArray *supportedAccountProviderIdentifiers;
@property (copy) NSArray *featuredAccountProviderIdentifiers;
@property (copy) NSString *verificationToken;
@property BOOL includeAccountProviderIdentifier;
@property BOOL includeAuthenticationExpirationDate;
@property (copy) NSString *localizedVideoTitle;
@property (getter=isInterruptionAllowed) BOOL interruptionAllowed;
@property BOOL forceAuthentication;
@property (copy) NSArray *attributeNames;
@property (copy) NSArray *supportedAuthenticationSchemes;
@end

/* The result of an enqueued request; it can cancel the request. */
@interface VSAccountManagerResult : NSObject
- (void)cancel;
@end

/* The object that asks for access to the account. */
@interface VSAccountManager : NSObject
@property (assign) id <VSAccountManagerDelegate> delegate;
- (void)checkAccessStatusWithOptions:(NSDictionary *)options
		completionHandler:(void (^)(VSAccountAccessStatus accessStatus, NSError *error))completionHandler;
- (VSAccountManagerResult *)enqueueAccountMetadataRequest:(VSAccountMetadataRequest *)request
		completionHandler:(void (^)(VSAccountMetadata *metadata, NSError *error))completionHandler;
@end

/* The methods that show and hide the user interface of the provider. */
@protocol VSAccountManagerDelegate <NSObject>
- (void)accountManager:(VSAccountManager *)accountManager
		presentViewController:(NSViewController *)viewController;
- (void)accountManager:(VSAccountManager *)accountManager
		dismissViewController:(NSViewController *)viewController;
@optional
- (BOOL)accountManager:(VSAccountManager *)accountManager
		shouldAuthenticateAccountProviderWithIdentifier:(NSString *)accountProviderIdentifier;
@end
