/*
 * GKAchievement.h: an achievement of the local player.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

/* The progress of the local player for an achievement. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKAchievement : NSObject <NSCoding>

/* Load the achievements of the local player, then call HANDLER. */
+ (void)loadAchievementsWithCompletionHandler:(void (^)(NSArray *achievements, NSError *error))completionHandler;
/* Reset all the achievements of the local player. */
+ (void)resetAchievementsWithCompletionHandler:(void (^)(NSError *error))completionHandler;
/* Report ACHIEVEMENTS, then call HANDLER. */
+ (void)reportAchievements:(NSArray *)achievements withCompletionHandler:(void (^)(NSError *error))completionHandler;

/* Initialize with the achievement IDENTIFIER. */
- (id)initWithIdentifier:(NSString *)identifier;
/* Report the progress, then call HANDLER. */
- (void)reportAchievementWithCompletionHandler:(void (^)(NSError *error))completionHandler;
/* Send a challenge for the achievement to PLAYERIDS. */
- (void)issueChallengeToPlayers:(NSArray *)playerIDs message:(NSString *)message;
/* Select the players that can receive a challenge. */
- (void)selectChallengeablePlayerIDs:(NSArray *)playerIDs withCompletionHandler:(void (^)(NSArray *challengeablePlayerIDs, NSError *error))completionHandler;

@property(copy, nonatomic) NSString *identifier;
@property(assign, nonatomic) double percentComplete;
@property(readonly, nonatomic, getter=isCompleted) BOOL completed;
@property(copy, nonatomic) NSDate *lastReportedDate;
@property(assign, nonatomic) BOOL showsCompletionBanner;

@end
