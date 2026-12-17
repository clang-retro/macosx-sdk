/*
 * MCSession.h: a session that sends data, resources and streams
 * between peers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Multipeer Connectivity documentation.
 */
#import <MultipeerConnectivity/MCPeerID.h>

@protocol MCSessionDelegate;

/* How the session sends data. */
enum {
	MCSessionSendDataReliable = 0,
	MCSessionSendDataUnreliable = 1
};
typedef NSInteger MCSessionSendDataMode;

/* The connection state of a peer. */
enum {
	MCSessionStateNotConnected = 0,
	MCSessionStateConnecting = 1,
	MCSessionStateConnected = 2
};
typedef NSInteger MCSessionState;

/* The encryption of a session. */
enum {
	MCEncryptionOptional = 0,
	MCEncryptionRequired = 1,
	MCEncryptionNone = 2
};
typedef NSInteger MCEncryptionPreference;

MC_EXTERN const NSUInteger kMCSessionMinimumNumberOfPeers;
MC_EXTERN const NSUInteger kMCSessionMaximumNumberOfPeers;

/* A session between peers. */
@interface MCSession : NSObject
- (instancetype)initWithPeer:(MCPeerID *)myPeerID;
- (instancetype)initWithPeer:(MCPeerID *)myPeerID securityIdentity:(NSArray *)identity
		encryptionPreference:(MCEncryptionPreference)encryptionPreference;
- (BOOL)sendData:(NSData *)data toPeers:(NSArray *)peerIDs
		withMode:(MCSessionSendDataMode)mode error:(NSError **)error;
- (void)disconnect;
- (NSProgress *)sendResourceAtURL:(NSURL *)resourceURL withName:(NSString *)resourceName
		toPeer:(MCPeerID *)peerID withCompletionHandler:(void (^)(NSError *error))completionHandler;
- (NSOutputStream *)startStreamWithName:(NSString *)streamName toPeer:(MCPeerID *)peerID
		error:(NSError **)error;
@property (assign) id <MCSessionDelegate> delegate;
@property (readonly) MCPeerID *myPeerID;
@property (readonly) NSArray *securityIdentity;
@property (readonly) MCEncryptionPreference encryptionPreference;
@property (readonly) NSArray *connectedPeers;
@end

/* The methods that tell the delegate about the peers and their data. */
@protocol MCSessionDelegate <NSObject>
- (void)session:(MCSession *)session peer:(MCPeerID *)peerID didChangeState:(MCSessionState)state;
- (void)session:(MCSession *)session didReceiveData:(NSData *)data fromPeer:(MCPeerID *)peerID;
- (void)session:(MCSession *)session didReceiveStream:(NSInputStream *)stream
		withName:(NSString *)streamName fromPeer:(MCPeerID *)peerID;
- (void)session:(MCSession *)session didStartReceivingResourceWithName:(NSString *)resourceName
		fromPeer:(MCPeerID *)peerID withProgress:(NSProgress *)progress;
- (void)session:(MCSession *)session didFinishReceivingResourceWithName:(NSString *)resourceName
		fromPeer:(MCPeerID *)peerID atURL:(NSURL *)localURL withError:(NSError *)error;
@optional
- (void)session:(MCSession *)session didReceiveCertificate:(NSArray *)certificate
		fromPeer:(MCPeerID *)peerID certificateHandler:(void (^)(BOOL accept))certificateHandler;
@end
