/*
 * NEProvider.h: the base classes of provider extensions: the tunnel,
 * packet tunnel and app proxy providers, and their flows.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network Extension documentation.
 */
#import <NetworkExtension/NETunnelNetworkSettings.h>
#import <NetworkExtension/NWEndpoint.h>
#import <NetworkExtension/NETunnelProviderManager.h>

/* The reasons why a provider stops. */
enum {
	NEProviderStopReasonNone = 0,
	NEProviderStopReasonUserInitiated = 1,
	NEProviderStopReasonProviderFailed = 2,
	NEProviderStopReasonNoNetworkAvailable = 3,
	NEProviderStopReasonUnrecoverableNetworkChange = 4,
	NEProviderStopReasonProviderDisabled = 5,
	NEProviderStopReasonAuthenticationCanceled = 6,
	NEProviderStopReasonConfigurationFailed = 7,
	NEProviderStopReasonIdleTimeout = 8,
	NEProviderStopReasonConfigurationDisabled = 9,
	NEProviderStopReasonConfigurationRemoved = 10,
	NEProviderStopReasonSuperceded = 11,
	NEProviderStopReasonUserLogout = 12,
	NEProviderStopReasonUserSwitch = 13,
	NEProviderStopReasonConnectionFailed = 14,
	NEProviderStopReasonSleep = 15,
	NEProviderStopReasonAppUpdate = 16
};
typedef NSInteger NEProviderStopReason;

/* The base class of all providers. */
@interface NEProvider : NSObject
- (void)sleepWithCompletionHandler:(void (^)(void))completionHandler;
- (void)wake;
- (void)displayMessage:(NSString *)message completionHandler:(void (^)(BOOL success))completionHandler;
@end

/* The error codes in NETunnelProviderErrorDomain. */
enum {
	NETunnelProviderErrorNetworkSettingsInvalid = 1,
	NETunnelProviderErrorNetworkSettingsCanceled = 2,
	NETunnelProviderErrorNetworkSettingsFailed = 3
};
typedef NSInteger NETunnelProviderError;

NE_EXTERN NSString * const NETunnelProviderErrorDomain;

/* The base class of the tunnel providers. */
@interface NETunnelProvider : NEProvider
- (void)handleAppMessage:(NSData *)messageData completionHandler:(void (^)(NSData *responseData))completionHandler;
- (void)setTunnelNetworkSettings:(NETunnelNetworkSettings *)tunnelNetworkSettings
		completionHandler:(void (^)(NSError *error))completionHandler;
@property (readonly) NEVPNProtocol *protocolConfiguration;
@property (readonly) NSArray *appRules;
@property (readonly) NETunnelProviderRoutingMethod routingMethod;
@property BOOL reasserting;
@end

/* One IP packet. */
@interface NEPacket : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithData:(NSData *)data protocolFamily:(sa_family_t)protocolFamily;
@property (readonly, copy) NSData *data;
@property (readonly) sa_family_t protocolFamily;
@end

/* The flow of IP packets of a packet tunnel. */
@interface NEPacketTunnelFlow : NSObject
- (void)readPacketsWithCompletionHandler:(void (^)(NSArray *packets, NSArray *protocols))completionHandler;
- (BOOL)writePackets:(NSArray *)packets withProtocols:(NSArray *)protocols;
- (void)readPacketObjectsWithCompletionHandler:(void (^)(NSArray *packets))completionHandler;
- (BOOL)writePacketObjects:(NSArray *)packets;
@end

/* A provider that moves IP packets through a tunnel. */
@interface NEPacketTunnelProvider : NETunnelProvider
- (void)startTunnelWithOptions:(NSDictionary *)options completionHandler:(void (^)(NSError *error))completionHandler;
- (void)stopTunnelWithReason:(NEProviderStopReason)reason completionHandler:(void (^)(void))completionHandler;
- (void)cancelTunnelWithError:(NSError *)error;
@property (readonly) NEPacketTunnelFlow *packetFlow;
@end

/* The error codes in NEAppProxyErrorDomain. */
enum {
	NEAppProxyFlowErrorNotConnected = 1,
	NEAppProxyFlowErrorPeerReset = 2,
	NEAppProxyFlowErrorHostUnreachable = 3,
	NEAppProxyFlowErrorInvalidArgument = 4,
	NEAppProxyFlowErrorAborted = 5,
	NEAppProxyFlowErrorRefused = 6,
	NEAppProxyFlowErrorTimedOut = 7,
	NEAppProxyFlowErrorInternal = 8,
	NEAppProxyFlowErrorDatagramTooLarge = 9,
	NEAppProxyFlowErrorReadAlreadyPending = 10
};
typedef NSInteger NEAppProxyFlowError;

NE_EXTERN NSString * const NEAppProxyErrorDomain;

/* The metadata of a flow. */
@interface NEFlowMetaData : NSObject <NSCopying, NSSecureCoding>
@property (readonly) NSString *sourceAppSigningIdentifier;
@property (readonly) NSData *sourceAppUniqueIdentifier;
@end

/* The base class of the flows of an app proxy. */
@interface NEAppProxyFlow : NSObject
- (void)openWithLocalEndpoint:(NWHostEndpoint *)localEndpoint completionHandler:(void (^)(NSError *error))completionHandler;
- (void)closeReadWithError:(NSError *)error;
- (void)closeWriteWithError:(NSError *)error;
@property (readonly) NEFlowMetaData *metaData;
@end

/* A TCP flow. */
@interface NEAppProxyTCPFlow : NEAppProxyFlow
- (void)readDataWithCompletionHandler:(void (^)(NSData *data, NSError *error))completionHandler;
- (void)writeData:(NSData *)data withCompletionHandler:(void (^)(NSError *error))completionHandler;
@property (readonly) NWEndpoint *remoteEndpoint;
@end

/* A UDP flow. */
@interface NEAppProxyUDPFlow : NEAppProxyFlow
- (void)readDatagramsWithCompletionHandler:(void (^)(NSArray *datagrams, NSArray *remoteEndpoints, NSError *error))completionHandler;
- (void)writeDatagrams:(NSArray *)datagrams sentByEndpoints:(NSArray *)remoteEndpoints
		completionHandler:(void (^)(NSError *error))completionHandler;
@property (readonly) NWEndpoint *localEndpoint;
@end

/* A provider that handles the TCP and UDP flows of apps. */
@interface NEAppProxyProvider : NETunnelProvider
- (void)startProxyWithOptions:(NSDictionary *)options completionHandler:(void (^)(NSError *error))completionHandler;
- (void)stopProxyWithReason:(NEProviderStopReason)reason completionHandler:(void (^)(void))completionHandler;
- (void)cancelProxyWithError:(NSError *)error;
- (BOOL)handleNewFlow:(NEAppProxyFlow *)flow;
@end
