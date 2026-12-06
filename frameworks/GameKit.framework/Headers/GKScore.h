/*
 * GKScore.h: a score of the local player.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

/* A score for a leaderboard. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKScore : NSObject <NSCoding>

/* Initialize with the leaderboard CATEGORY. */
- (id)initWithCategory:(NSString *)category;

@property(assign, nonatomic) int64_t value;
@property(readonly, retain, nonatomic) NSString *formattedValue;
@property(copy, nonatomic) NSString *category;
@property(assign, nonatomic) uint64_t context;
@property(readonly, retain, nonatomic) NSDate *date;
@property(readonly, retain, nonatomic) NSString *playerID;
@property(readonly, assign, nonatomic) NSInteger rank;
@property(assign, nonatomic) BOOL shouldSetDefaultLeaderboard;

/* Report the score, then call HANDLER. */
- (void)reportScoreWithCompletionHandler:(void (^)(NSError *error))completionHandler;
/* Send a challenge for the score to PLAYERIDS. */
- (void)issueChallengeToPlayers:(NSArray *)playerIDs message:(NSString *)message;

@end
