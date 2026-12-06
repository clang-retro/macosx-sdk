/*
 * GKVoiceChat.h: a voice chat channel of a match.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

/* The states of a player in a voice chat. */
enum {
	GKVoiceChatPlayerConnected,
	GKVoiceChatPlayerDisconnected,
	GKVoiceChatPlayerSpeaking,
	GKVoiceChatPlayerSilent,
	GKVoiceChatPlayerConnecting
};
typedef NSInteger GKVoiceChatPlayerState;

/* A voice chat channel. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKVoiceChat : NSObject

/* Return YES when the computer can send and receive voice. */
+ (BOOL)isVoIPAllowed;

- (void)start;
- (void)stop;
- (void)setMute:(BOOL)isMuted forPlayer:(NSString *)playerID;

@property(copy) void (^playerStateUpdateHandler)(NSString *playerID, GKVoiceChatPlayerState state);
@property(readonly) NSString *name;
@property(assign, getter=isActive) BOOL active;
@property(assign) float volume;
@property(readonly) NSArray *playerIDs;

@end
