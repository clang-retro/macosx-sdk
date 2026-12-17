/*
 * NEVPNManager.h: the object that keeps the VPN configuration of the
 * app.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network Extension documentation.
 */
#import <NetworkExtension/NEVPNConnection.h>
#import <NetworkExtension/NEVPNProtocol.h>
#import <NetworkExtension/NEOnDemandRule.h>

/* The error codes in NEVPNErrorDomain. */
enum {
	NEVPNErrorConfigurationInvalid = 1,
	NEVPNErrorConfigurationDisabled = 2,
	NEVPNErrorConnectionFailed = 3,
	NEVPNErrorConfigurationStale = 4,
	NEVPNErrorConfigurationReadWriteFailed = 5,
	NEVPNErrorConfigurationUnknown = 6
};
typedef NSInteger NEVPNError;

NE_EXTERN NSString * const NEVPNErrorDomain;
NE_EXTERN NSString * const NEVPNConfigurationChangeNotification;

/* The VPN configuration of the app. */
@interface NEVPNManager : NSObject
+ (NEVPNManager *)sharedManager;
- (void)loadFromPreferencesWithCompletionHandler:(void (^)(NSError *error))completionHandler;
- (void)removeFromPreferencesWithCompletionHandler:(void (^)(NSError *error))completionHandler;
- (void)saveToPreferencesWithCompletionHandler:(void (^)(NSError *error))completionHandler;
@property (copy) NSArray *onDemandRules;
@property (getter=isOnDemandEnabled) BOOL onDemandEnabled;
@property (copy) NSString *localizedDescription;
@property (strong) NEVPNProtocol *protocolConfiguration;
@property (readonly) NEVPNConnection *connection;
@property (getter=isEnabled) BOOL enabled;
@end
