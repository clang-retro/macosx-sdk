/*
 * GKMatch.h: a match between players that are connected to each other.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

@class GKVoiceChat;
@protocol GKMatchDelegate;

/* How a match sends data. */
enum {
	GKMatchSendDataReliable,
	GKMatchSendDataUnreliable
};
typedef NSInteger GKMatchSendDataMode;

/* The connection states of a player in a match. */
enum {
	GKPlayerStateUnknown,
	GKPlayerStateConnected,
	GKPlayerStateDisconnected
};
typedef NSInteger GKPlayerConnectionState;

/* A real-time match. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKMatch : NSObject

@property(readonly, nonatomic) NSArray *playerIDs;
@property(nonatomic, assign) id <GKMatchDelegate> delegate;
@property(readonly, nonatomic) NSUInteger expectedPlayerCount;

/* Send DATA to PLAYERIDS. */
- (BOOL)sendData:(NSData *)data toPlayers:(NSArray *)playerIDs withDataMode:(GKMatchSendDataMode)mode error:(NSError **)error;
/* Send DATA to all the players. */
- (BOOL)sendDataToAllPlayers:(NSData *)data withDataMode:(GKMatchSendDataMode)mode error:(NSError **)error;
/* Disconnect from the match. */
- (void)disconnect;
/* Return a voice chat channel with NAME. */
- (GKVoiceChat *)voiceChatWithName:(NSString *)name;
/* Find the player with the best connection to be the server. */
- (void)chooseBestHostPlayerWithCompletionHandler:(void (^)(NSString *playerID))completionHandler;
/* Invite more players to replace those who left. */
- (void)rematchWithCompletionHandler:(void (^)(GKMatch *match, NSError *error))completionHandler;

@end

/* The delegate of a match. */
@protocol GKMatchDelegate <NSObject>
@optional
- (void)match:(GKMatch *)match didReceiveData:(NSData *)data fromPlayer:(NSString *)playerID;
- (void)match:(GKMatch *)match player:(NSString *)playerID didChangeState:(GKPlayerConnectionState)state;
- (void)match:(GKMatch *)match connectionWithPlayerFailed:(NSString *)playerID withError:(NSError *)error;
- (void)match:(GKMatch *)match didFailWithError:(NSError *)error;
- (BOOL)match:(GKMatch *)match shouldReinvitePlayer:(NSString *)playerID;
@end
