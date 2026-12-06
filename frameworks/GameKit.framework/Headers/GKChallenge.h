/*
 * GKChallenge.h: the challenges between players.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

@class GKScore, GKAchievement;

/* The states of a challenge. */
enum {
	GKChallengeStateInvalid = 0,
	GKChallengeStatePending = 1,
	GKChallengeStateCompleted = 2,
	GKChallengeStateDeclined = 3
};
typedef NSInteger GKChallengeState;

/* A challenge from another player. */
NS_CLASS_AVAILABLE_GK(10_8, 6_0)
@interface GKChallenge : NSObject <NSCoding>

/* Load the challenges of the local player, then call HANDLER. */
+ (void)loadReceivedChallengesWithCompletionHandler:(void (^)(NSArray *challenges, NSError *error))completionHandler;
/* Decline the challenge. */
- (void)decline;

@property(readonly, copy, nonatomic) NSString *issuingPlayerID;
@property(readonly, copy, nonatomic) NSString *receivingPlayerID;
@property(readonly, assign, nonatomic) GKChallengeState state;
@property(readonly, retain, nonatomic) NSDate *issueDate;
@property(readonly, retain, nonatomic) NSDate *completionDate;
@property(readonly, copy, nonatomic) NSString *message;

@end

/* A challenge to get a better score. */
NS_CLASS_AVAILABLE_GK(10_8, 6_0)
@interface GKScoreChallenge : GKChallenge
@property(readonly, retain, nonatomic) GKScore *score;
@end

/* A challenge to complete an achievement. */
NS_CLASS_AVAILABLE_GK(10_8, 6_0)
@interface GKAchievementChallenge : GKChallenge
@property(readonly, retain, nonatomic) GKAchievement *achievement;
@end
