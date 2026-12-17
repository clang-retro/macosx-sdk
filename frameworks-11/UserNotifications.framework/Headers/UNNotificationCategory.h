/*
 * UNNotificationCategory.h: a type of notification and its actions.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#import <Foundation/Foundation.h>
#import <UserNotifications/UNError.h>

/* The options of a category. */
enum {
	UNNotificationCategoryOptionNone = 0,
	UNNotificationCategoryOptionCustomDismissAction = (1 << 0),
	UNNotificationCategoryOptionAllowInCarPlay = (1 << 1),
	UNNotificationCategoryOptionHiddenPreviewsShowTitle = (1 << 2),
	UNNotificationCategoryOptionHiddenPreviewsShowSubtitle = (1 << 3)
};
typedef NSUInteger UNNotificationCategoryOptions;

@interface UNNotificationCategory : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly, copy) NSString *identifier;
@property (nonatomic, readonly, copy) NSArray *actions;
@property (nonatomic, readonly, copy) NSArray *intentIdentifiers;
@property (nonatomic, readonly) UNNotificationCategoryOptions options;
@property (nonatomic, readonly, copy) NSString *hiddenPreviewsBodyPlaceholder;
@property (nonatomic, readonly, copy) NSString *categorySummaryFormat;
+ (instancetype)categoryWithIdentifier:(NSString *)identifier actions:(NSArray *)actions
		intentIdentifiers:(NSArray *)intentIdentifiers
		options:(UNNotificationCategoryOptions)options;
+ (instancetype)categoryWithIdentifier:(NSString *)identifier actions:(NSArray *)actions
		intentIdentifiers:(NSArray *)intentIdentifiers
		hiddenPreviewsBodyPlaceholder:(NSString *)hiddenPreviewsBodyPlaceholder
		options:(UNNotificationCategoryOptions)options;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end
