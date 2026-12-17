/*
 * MCNearbyService.h: the advertiser and the browser that find nearby
 * peers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Multipeer Connectivity documentation.
 */
#import <MultipeerConnectivity/MCSession.h>

@protocol MCNearbyServiceAdvertiserDelegate, MCNearbyServiceBrowserDelegate;

/* An object that tells nearby peers about this peer. */
@interface MCNearbyServiceAdvertiser : NSObject
- (instancetype)initWithPeer:(MCPeerID *)myPeerID discoveryInfo:(NSDictionary *)info
		serviceType:(NSString *)serviceType;
- (void)startAdvertisingPeer;
- (void)stopAdvertisingPeer;
@property (assign) id <MCNearbyServiceAdvertiserDelegate> delegate;
@property (readonly) MCPeerID *myPeerID;
@property (readonly) NSDictionary *discoveryInfo;
@property (readonly) NSString *serviceType;
@end

/* The methods that tell the advertiser delegate about invitations. */
@protocol MCNearbyServiceAdvertiserDelegate <NSObject>
- (void)advertiser:(MCNearbyServiceAdvertiser *)advertiser
		didReceiveInvitationFromPeer:(MCPeerID *)peerID withContext:(NSData *)context
		invitationHandler:(void (^)(BOOL accept, MCSession *session))invitationHandler;
@optional
- (void)advertiser:(MCNearbyServiceAdvertiser *)advertiser didNotStartAdvertisingPeer:(NSError *)error;
@end

/* An object that finds nearby peers. */
@interface MCNearbyServiceBrowser : NSObject
- (instancetype)initWithPeer:(MCPeerID *)myPeerID serviceType:(NSString *)serviceType;
- (void)startBrowsingForPeers;
- (void)stopBrowsingForPeers;
- (void)invitePeer:(MCPeerID *)peerID toSession:(MCSession *)session
		withContext:(NSData *)context timeout:(NSTimeInterval)timeout;
@property (assign) id <MCNearbyServiceBrowserDelegate> delegate;
@property (readonly) MCPeerID *myPeerID;
@property (readonly) NSString *serviceType;
@end

/* The methods that tell the browser delegate about peers. */
@protocol MCNearbyServiceBrowserDelegate <NSObject>
- (void)browser:(MCNearbyServiceBrowser *)browser foundPeer:(MCPeerID *)peerID
		withDiscoveryInfo:(NSDictionary *)info;
- (void)browser:(MCNearbyServiceBrowser *)browser lostPeer:(MCPeerID *)peerID;
@optional
- (void)browser:(MCNearbyServiceBrowser *)browser didNotStartBrowsingForPeers:(NSError *)error;
@end
