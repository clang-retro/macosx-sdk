/*
 * NETunnelNetworkSettings.h: the network settings that a tunnel
 * provider sets: addresses, routes, DNS and proxies.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network Extension documentation.
 */
#import <NetworkExtension/NEDefines.h>

/* An IPv4 route. */
@interface NEIPv4Route : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithDestinationAddress:(NSString *)address subnetMask:(NSString *)subnetMask;
@property (readonly) NSString *destinationAddress;
@property (readonly) NSString *destinationSubnetMask;
@property (copy) NSString *gatewayAddress;
+ (NEIPv4Route *)defaultRoute;
@end

/* An IPv6 route. */
@interface NEIPv6Route : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithDestinationAddress:(NSString *)address networkPrefixLength:(NSNumber *)networkPrefixLength;
@property (readonly) NSString *destinationAddress;
@property (readonly) NSNumber *destinationNetworkPrefixLength;
@property (copy) NSString *gatewayAddress;
+ (NEIPv6Route *)defaultRoute;
@end

/* The IPv4 settings of a tunnel. */
@interface NEIPv4Settings : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithAddresses:(NSArray *)addresses subnetMasks:(NSArray *)subnetMasks;
@property (readonly) NSArray *addresses;
@property (readonly) NSArray *subnetMasks;
@property (copy) NSArray *includedRoutes;
@property (copy) NSArray *excludedRoutes;
@end

/* The IPv6 settings of a tunnel. */
@interface NEIPv6Settings : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithAddresses:(NSArray *)addresses networkPrefixLengths:(NSArray *)networkPrefixLengths;
@property (readonly) NSArray *addresses;
@property (readonly) NSArray *networkPrefixLengths;
@property (copy) NSArray *includedRoutes;
@property (copy) NSArray *excludedRoutes;
@end

/* The DNS settings of a tunnel. */
@interface NEDNSSettings : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithServers:(NSArray *)servers;
@property (readonly) NSArray *servers;
@property (copy) NSArray *searchDomains;
@property (copy) NSString *domainName;
@property (copy) NSArray *matchDomains;
@property BOOL matchDomainsNoSearch;
@end

/* One proxy server. */
@interface NEProxyServer : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithAddress:(NSString *)address port:(NSInteger)port;
@property (readonly) NSString *address;
@property (readonly) NSInteger port;
@property BOOL authenticationRequired;
@property (copy) NSString *username;
@property (copy) NSString *password;
@end

/* The proxy settings of a tunnel. */
@interface NEProxySettings : NSObject <NSSecureCoding, NSCopying>
@property BOOL autoProxyConfigurationEnabled;
@property (copy) NSURL *proxyAutoConfigurationURL;
@property (copy) NSString *proxyAutoConfigurationJavaScript;
@property BOOL HTTPEnabled;
@property (copy) NEProxyServer *HTTPServer;
@property BOOL HTTPSEnabled;
@property (copy) NEProxyServer *HTTPSServer;
@property BOOL excludeSimpleHostnames;
@property (copy) NSArray *exceptionList;
@property (copy) NSArray *matchDomains;
@end

/* The network settings of a tunnel. */
@interface NETunnelNetworkSettings : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithTunnelRemoteAddress:(NSString *)address;
@property (readonly) NSString *tunnelRemoteAddress;
@property (copy) NEDNSSettings *DNSSettings;
@property (copy) NEProxySettings *proxySettings;
@end

/* The network settings of a packet tunnel. */
@interface NEPacketTunnelNetworkSettings : NETunnelNetworkSettings
@property (copy) NEIPv4Settings *IPv4Settings;
@property (copy) NEIPv6Settings *IPv6Settings;
@property (copy) NSNumber *tunnelOverheadBytes;
@property (copy) NSNumber *MTU;
@end
