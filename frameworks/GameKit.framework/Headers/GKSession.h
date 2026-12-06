/*
 * GKSession.h: a peer-to-peer session on the local network.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKPublicProtocols.h>

/* A session between peers on the local network. */
NS_CLASS_AVAILABLE_GK(10_8, 3_0)
@interface GKSession : NSObject

- (id)initWithSessionID:(NSString *)sessionID displayName:(NSString *)name sessionMode:(GKSessionMode)mode;

@property(assign) id <GKSessionDelegate> delegate;
@property(readonly) NSString *sessionID;
@property(readonly) NSString *displayName;
@property(readonly) GKSessionMode sessionMode;
@property(readonly) NSString *peerID;
@property(getter=isAvailable) BOOL available;
@property(assign) NSTimeInterval disconnectTimeout;

- (NSString *)displayNameForPeer:(NSString *)peerID;
- (BOOL)sendData:(NSData *)data toPeers:(NSArray *)peers withDataMode:(GKSendDataMode)mode error:(NSError **)error;
- (BOOL)sendDataToAllPeers:(NSData *)data withDataMode:(GKSendDataMode)mode error:(NSError **)error;
- (void)setDataReceiveHandler:(id)handler withContext:(void *)context;
- (void)connectToPeer:(NSString *)peerID withTimeout:(NSTimeInterval)timeout;
- (void)cancelConnectToPeer:(NSString *)peerID;
- (BOOL)acceptConnectionFromPeer:(NSString *)peerID error:(NSError **)error;
- (void)denyConnectionFromPeer:(NSString *)peerID;
- (void)disconnectPeerFromAllPeers:(NSString *)peerID;
- (void)disconnectFromAllPeers;
- (NSArray *)peersWithConnectionState:(GKPeerConnectionState)state;

@end
