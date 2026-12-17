/*
 * NEVPNConnection.h: the connection of a VPN configuration.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network Extension documentation.
 */
#import <NetworkExtension/NEDefines.h>

@class NEVPNManager;

/* The status of a VPN connection. */
enum {
	NEVPNStatusInvalid = 0,
	NEVPNStatusDisconnected = 1,
	NEVPNStatusConnecting = 2,
	NEVPNStatusConnected = 3,
	NEVPNStatusReasserting = 4,
	NEVPNStatusDisconnecting = 5
};
typedef NSInteger NEVPNStatus;

NE_EXTERN NSString * const NEVPNStatusDidChangeNotification;

/* The connection of a VPN configuration. */
@interface NEVPNConnection : NSObject
- (BOOL)startVPNTunnelAndReturnError:(NSError **)error;
- (BOOL)startVPNTunnelWithOptions:(NSDictionary *)options andReturnError:(NSError **)error;
- (void)stopVPNTunnel;
@property (readonly) NEVPNStatus status;
@property (readonly) NSDate *connectedDate;
@property (readonly) NEVPNManager *manager;
@end
