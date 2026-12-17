/*
 * NETunnelProviderManager.h: the configuration of a VPN that a tunnel
 * provider extension of the app makes, and its session.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network Extension documentation.
 */
#import <NetworkExtension/NEVPNManager.h>

/* The protocol settings of a tunnel provider. */
@interface NETunnelProviderProtocol : NEVPNProtocol
@property (copy) NSDictionary *providerConfiguration;
@property (copy) NSString *providerBundleIdentifier;
@end

/* The connection of a tunnel provider. */
@interface NETunnelProviderSession : NEVPNConnection
- (BOOL)startTunnelWithOptions:(NSDictionary *)options andReturnError:(NSError **)error;
- (void)stopTunnel;
- (BOOL)sendProviderMessage:(NSData *)messageData returnError:(NSError **)error
		responseHandler:(void (^)(NSData *responseData))responseHandler;
@end

/* How the tunnel routes the traffic. */
enum {
	NETunnelProviderRoutingMethodDestinationIP = 1,
	NETunnelProviderRoutingMethodSourceApplication = 2,
	NETunnelProviderRoutingMethodNetworkRule = 3
};
typedef NSInteger NETunnelProviderRoutingMethod;

/* The configuration of a tunnel provider VPN. */
@interface NETunnelProviderManager : NEVPNManager
+ (void)loadAllFromPreferencesWithCompletionHandler:(void (^)(NSArray *managers, NSError *error))completionHandler;
+ (NETunnelProviderManager *)forPerAppVPN;
- (NSArray *)copyAppRules;
@property (readonly) NETunnelProviderRoutingMethod routingMethod;
@end

/* A rule that sends the traffic of an app through a per-app VPN. */
@interface NEAppRule : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithSigningIdentifier:(NSString *)signingIdentifier
		designatedRequirement:(NSString *)designatedRequirement;
@property (readonly) NSString *matchSigningIdentifier;
@property (readonly) NSString *matchDesignatedRequirement;
@property (copy) NSString *matchPath;
@property (copy) NSArray *matchDomains;
@end

/* The configuration of an app proxy provider. */
@interface NEAppProxyProviderManager : NETunnelProviderManager
+ (void)loadAllFromPreferencesWithCompletionHandler:(void (^)(NSArray *managers, NSError *error))completionHandler;
@end
