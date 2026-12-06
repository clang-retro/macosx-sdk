/*
 * GKLocalPlayer.h: the player who uses the computer.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKPlayer.h>

@class NSViewController;

/* The authenticated local player. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKLocalPlayer : GKPlayer

/* Return the local player. */
+ (GKLocalPlayer *)localPlayer;

@property(readonly, getter=isAuthenticated, nonatomic) BOOL authenticated;
@property(readonly, getter=isUnderage, nonatomic) BOOL underage;
@property(nonatomic, copy) void (^authenticateHandler)(NSViewController *viewController, NSError *error);
@property(readonly, retain, nonatomic) NSArray *friends;

/* Load the identifiers of the friends, then call HANDLER. */
- (void)loadFriendsWithCompletionHandler:(void (^)(NSArray *friendIDs, NSError *error))completionHandler;
/* Load the default leaderboard category, then call HANDLER. */
- (void)loadDefaultLeaderboardCategoryIDWithCompletionHandler:(void (^)(NSString *categoryID, NSError *error))completionHandler;
/* Set the default leaderboard category. */
- (void)setDefaultLeaderboardCategoryID:(NSString *)categoryID completionHandler:(void (^)(NSError *error))completionHandler;

@end

/* Posted when the local player signs in or out. */
GK_EXTERN NSString *GKPlayerAuthenticationDidChangeNotificationName;
