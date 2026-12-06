/*
 * GKAchievementDescription.h: the text and images of an achievement.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

@class NSImage;

/* The description of an achievement. */
NS_CLASS_AVAILABLE_GK(10_8, 4_1)
@interface GKAchievementDescription : NSObject <NSCoding>

/* Load the descriptions of the achievements of the game, then call HANDLER. */
+ (void)loadAchievementDescriptionsWithCompletionHandler:(void (^)(NSArray *descriptions, NSError *error))completionHandler;
/* The image of an achievement that is not complete. */
+ (NSImage *)incompleteAchievementImage;
/* The image of an achievement that has no image. */
+ (NSImage *)placeholderCompletedAchievementImage;

@property(copy, readonly, nonatomic) NSString *identifier;
@property(copy, readonly, nonatomic) NSString *groupIdentifier;
@property(copy, readonly, nonatomic) NSString *title;
@property(copy, readonly, nonatomic) NSString *achievedDescription;
@property(copy, readonly, nonatomic) NSString *unachievedDescription;
@property(assign, readonly, nonatomic) NSInteger maximumPoints;
@property(getter=isHidden, assign, readonly, nonatomic) BOOL hidden;
@property(getter=isReplayable, assign, readonly, nonatomic) BOOL replayable;
@property(retain, readonly, nonatomic) NSImage *image;

/* Load the image, then call HANDLER. */
- (void)loadImageWithCompletionHandler:(void (^)(NSImage *image, NSError *error))completionHandler;

@end
