/*
 * GKMatchmaker.h: the object that finds players for a match.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

@class GKMatch, GKPlayer;

/* The responses to an invitation. */
enum {
	GKInviteeResponseAccepted = 0,
	GKInviteeResponseDeclined = 1,
	GKInviteeResponseFailed = 2,
	GKInviteeResponseIncompatible = 3,
	GKInviteeResponseUnableToConnect = 4,
	GKInviteeResponseNoAnswer = 5
};
typedef NSInteger GKInviteeResponse;

/* What players a match needs. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKMatchRequest : NSObject

/* Return the maximum number of players for MATCHTYPE. */
+ (NSUInteger)maxPlayersAllowedForMatchOfType:(NSUInteger)matchType;

@property(assign) NSUInteger minPlayers;
@property(assign) NSUInteger maxPlayers;
@property(assign) NSUInteger playerGroup;
@property(assign) uint32_t playerAttributes;
@property(retain) NSArray *playersToInvite;
@property(copy) NSString *inviteMessage;
@property(assign) NSUInteger defaultNumberOfPlayers;
@property(copy) void (^inviteeResponseHandler)(NSString *playerID, GKInviteeResponse response);

@end

/* An invitation to a match. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKInvite : NSObject
@property(readonly, retain) NSString *inviter;
@property(readonly, getter=isHosted) BOOL hosted;
@property(readonly) NSUInteger playerGroup;
@property(readonly) uint32_t playerAttributes;
@end

/* Finds players for matches. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKMatchmaker : NSObject

/* Return the matchmaker of the application. */
+ (GKMatchmaker *)sharedMatchmaker;

@property(nonatomic, copy) void (^inviteHandler)(GKInvite *acceptedInvite, NSArray *playersToInvite);

- (void)matchForInvite:(GKInvite *)invite completionHandler:(void (^)(GKMatch *match, NSError *error))completionHandler;
- (void)findMatchForRequest:(GKMatchRequest *)request withCompletionHandler:(void (^)(GKMatch *match, NSError *error))completionHandler;
- (void)findPlayersForHostedMatchRequest:(GKMatchRequest *)request withCompletionHandler:(void (^)(NSArray *playerIDs, NSError *error))completionHandler;
- (void)addPlayersToMatch:(GKMatch *)match matchRequest:(GKMatchRequest *)matchRequest completionHandler:(void (^)(NSError *error))completionHandler;
- (void)cancel;
- (void)cancelInviteToPlayer:(NSString *)playerID;
- (void)finishMatchmakingForMatch:(GKMatch *)match;
- (void)queryPlayerGroupActivity:(NSUInteger)playerGroup withCompletionHandler:(void (^)(NSInteger activity, NSError *error))completionHandler;
- (void)queryActivityWithCompletionHandler:(void (^)(NSInteger activity, NSError *error))completionHandler;
- (void)startBrowsingForNearbyPlayersWithReachableHandler:(void (^)(NSString *playerID, BOOL reachable))reachableHandler;
- (void)stopBrowsingForNearbyPlayers;

@end
