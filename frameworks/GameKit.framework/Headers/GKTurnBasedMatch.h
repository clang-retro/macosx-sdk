/*
 * GKTurnBasedMatch.h: a match where the players take turns.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

@class GKMatchRequest;

/* The states of a turn-based match. */
enum {
	GKTurnBasedMatchStatusUnknown = 0,
	GKTurnBasedMatchStatusOpen = 1,
	GKTurnBasedMatchStatusEnded = 2,
	GKTurnBasedMatchStatusMatching = 3
};
typedef NSInteger GKTurnBasedMatchStatus;

/* The states of a participant. */
enum {
	GKTurnBasedParticipantStatusUnknown = 0,
	GKTurnBasedParticipantStatusInvited = 1,
	GKTurnBasedParticipantStatusDeclined = 2,
	GKTurnBasedParticipantStatusMatching = 3,
	GKTurnBasedParticipantStatusActive = 4,
	GKTurnBasedParticipantStatusDone = 5
};
typedef NSInteger GKTurnBasedParticipantStatus;

/* The outcomes of a participant. */
enum {
	GKTurnBasedMatchOutcomeNone = 0,
	GKTurnBasedMatchOutcomeQuit = 1,
	GKTurnBasedMatchOutcomeWon = 2,
	GKTurnBasedMatchOutcomeLost = 3,
	GKTurnBasedMatchOutcomeTied = 4,
	GKTurnBasedMatchOutcomeTimeExpired = 5,
	GKTurnBasedMatchOutcomeFirst = 6,
	GKTurnBasedMatchOutcomeSecond = 7,
	GKTurnBasedMatchOutcomeThird = 8,
	GKTurnBasedMatchOutcomeFourth = 9,
	GKTurnBasedMatchOutcomeCustomRange = 0x00FF0000
};
typedef NSInteger GKTurnBasedMatchOutcome;

/* The time limits of a turn, in seconds. */
GK_EXTERN NSTimeInterval GKTurnTimeoutDefault;
GK_EXTERN NSTimeInterval GKTurnTimeoutNone;

/* A player of a turn-based match. */
NS_CLASS_AVAILABLE_GK(10_8, 5_0)
@interface GKTurnBasedParticipant : NSObject
@property(readonly, copy) NSString *playerID;
@property(readonly, copy) NSDate *lastTurnDate;
@property(readonly) GKTurnBasedParticipantStatus status;
@property(assign) GKTurnBasedMatchOutcome matchOutcome;
@property(readonly, copy) NSDate *timeoutDate;
@end

/* A turn-based match. */
NS_CLASS_AVAILABLE_GK(10_8, 5_0)
@interface GKTurnBasedMatch : NSObject

+ (void)findMatchForRequest:(GKMatchRequest *)request withCompletionHandler:(void (^)(GKTurnBasedMatch *match, NSError *error))completionHandler;
+ (void)loadMatchesWithCompletionHandler:(void (^)(NSArray *matches, NSError *error))completionHandler;
+ (void)loadMatchWithID:(NSString *)matchID withCompletionHandler:(void (^)(GKTurnBasedMatch *match, NSError *error))completionHandler;

@property(readonly, retain) NSString *matchID;
@property(readonly, retain) NSDate *creationDate;
@property(readonly, retain) NSArray *participants;
@property(readonly) GKTurnBasedMatchStatus status;
@property(readonly, retain) GKTurnBasedParticipant *currentParticipant;
@property(readonly, retain) NSData *matchData;
@property(readwrite, copy) NSString *message;
@property(readonly) NSUInteger matchDataMaximumSize;

- (void)acceptInviteWithCompletionHandler:(void (^)(GKTurnBasedMatch *match, NSError *error))completionHandler;
- (void)declineInviteWithCompletionHandler:(void (^)(NSError *error))completionHandler;
- (void)rematchWithCompletionHandler:(void (^)(GKTurnBasedMatch *match, NSError *error))completionHandler;
- (void)removeWithCompletionHandler:(void (^)(NSError *error))completionHandler;
- (void)loadMatchDataWithCompletionHandler:(void (^)(NSData *matchData, NSError *error))completionHandler;
- (void)endTurnWithNextParticipants:(NSArray *)nextParticipants turnTimeout:(NSTimeInterval)timeout matchData:(NSData *)matchData completionHandler:(void (^)(NSError *error))completionHandler;
- (void)participantQuitInTurnWithOutcome:(GKTurnBasedMatchOutcome)matchOutcome nextParticipants:(NSArray *)nextParticipants turnTimeout:(NSTimeInterval)timeout matchData:(NSData *)matchData completionHandler:(void (^)(NSError *error))completionHandler;
- (void)participantQuitOutOfTurnWithOutcome:(GKTurnBasedMatchOutcome)matchOutcome withCompletionHandler:(void (^)(NSError *error))completionHandler;
- (void)endMatchInTurnWithMatchData:(NSData *)matchData completionHandler:(void (^)(NSError *error))completionHandler;
- (void)saveCurrentTurnWithMatchData:(NSData *)matchData completionHandler:(void (^)(NSError *error))completionHandler;

@end

/* The delegate of the turn-based events. */
@protocol GKTurnBasedEventHandlerDelegate <NSObject>
- (void)handleInviteFromGameCenter:(NSArray *)playersToInvite;
- (void)handleTurnEventForMatch:(GKTurnBasedMatch *)match didBecomeActive:(BOOL)didBecomeActive;
@optional
- (void)handleMatchEnded:(GKTurnBasedMatch *)match;
@end

/* Sends the turn-based events to its delegate. */
NS_CLASS_AVAILABLE_GK(10_8, 5_0)
@interface GKTurnBasedEventHandler : NSObject
+ (GKTurnBasedEventHandler *)sharedTurnBasedEventHandler;
@property(nonatomic, assign) NSObject <GKTurnBasedEventHandlerDelegate> *delegate;
@end
