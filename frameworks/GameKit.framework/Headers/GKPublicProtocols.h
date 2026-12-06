/*
 * GKPublicProtocols.h: the protocols of the GameKit session and voice chat.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKPublicConstants.h>

@class GKSession;

/* The delegate of a session. */
@protocol GKSessionDelegate <NSObject>
@optional
- (void)session:(GKSession *)session peer:(NSString *)peerID didChangeState:(GKPeerConnectionState)state;
- (void)session:(GKSession *)session didReceiveConnectionRequestFromPeer:(NSString *)peerID;
- (void)session:(GKSession *)session connectionWithPeerFailed:(NSString *)peerID withError:(NSError *)error;
- (void)session:(GKSession *)session didFailWithError:(NSError *)error;
@end

/* The client of the voice chat service. */
@protocol GKVoiceChatClient <NSObject>
@required
- (void)voiceChatService:(id)voiceChatService sendData:(NSData *)data toParticipantID:(NSString *)participantID;
- (NSString *)participantID;
@end
