/*
 * GKLeaderboard.h: a request for the scores of a leaderboard.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

@class GKScore;

/* The time range of the scores. */
enum {
	GKLeaderboardTimeScopeToday = 0,
	GKLeaderboardTimeScopeWeek,
	GKLeaderboardTimeScopeAllTime
};
typedef NSInteger GKLeaderboardTimeScope;

/* The players of the scores. */
enum {
	GKLeaderboardPlayerScopeGlobal = 0,
	GKLeaderboardPlayerScopeFriendsOnly
};
typedef NSInteger GKLeaderboardPlayerScope;

/* A leaderboard. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKLeaderboard : NSObject

/* Load the leaderboards of the game, then call HANDLER. */
+ (void)loadLeaderboardsWithCompletionHandler:(void (^)(NSArray *leaderboards, NSError *error))completionHandler;
/* Load the names of the categories, then call HANDLER. */
+ (void)loadCategoriesWithCompletionHandler:(void (^)(NSArray *categories, NSArray *titles, NSError *error))completionHandler;
/* Set the default leaderboard of the local player. */
+ (void)setDefaultLeaderboard:(NSString *)categoryID withCompletionHandler:(void (^)(NSError *error))completionHandler;

- (id)init;
/* Initialize for the scores of PLAYERIDS. */
- (id)initWithPlayerIDs:(NSArray *)playerIDs;
/* Load the scores, then call HANDLER. */
- (void)loadScoresWithCompletionHandler:(void (^)(NSArray *scores, NSError *error))completionHandler;

@property(assign, nonatomic) GKLeaderboardTimeScope timeScope;
@property(assign, nonatomic) GKLeaderboardPlayerScope playerScope;
@property(copy, nonatomic) NSString *category;
@property(readonly, copy, nonatomic) NSString *title;
@property(assign, nonatomic) NSRange range;
@property(readonly, retain, nonatomic) NSArray *scores;
@property(readonly, assign, nonatomic) NSUInteger maxRange;
@property(readonly, retain, nonatomic) GKScore *localPlayerScore;
@property(readonly, getter=isLoading) BOOL loading;
@property(readonly, copy, nonatomic) NSString *groupIdentifier;

@end
