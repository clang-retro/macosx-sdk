/*
 * GKPlayer.h: a player of Game Center.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

@class NSImage;

/* The photo sizes of a player. */
enum {
	GKPhotoSizeSmall = 0,
	GKPhotoSizeNormal
};
typedef NSInteger GKPhotoSize;

/* A player. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKPlayer : NSObject

/* Load the players with IDENTIFIERS, then call HANDLER. */
+ (void)loadPlayersForIdentifiers:(NSArray *)identifiers withCompletionHandler:(void (^)(NSArray *players, NSError *error))completionHandler;

@property(readonly, retain, nonatomic) NSString *playerID;
@property(readonly, nonatomic) NSString *alias;
@property(readonly, nonatomic) NSString *displayName;
@property(readonly, nonatomic) BOOL isFriend;

/* Load the photo of the player, then call HANDLER. */
- (void)loadPhotoForSize:(GKPhotoSize)size withCompletionHandler:(void (^)(NSImage *photo, NSError *error))completionHandler;

@end

/* Posted when the information of a player changes. */
GK_EXTERN NSString *GKPlayerDidChangeNotificationName;
