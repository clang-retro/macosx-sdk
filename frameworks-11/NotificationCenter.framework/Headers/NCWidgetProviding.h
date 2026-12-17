/*
 * NCWidgetProviding.h: the protocol of the view controller of a Today
 * widget (macOS 10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Notification Center documentation.
 */
#import <AppKit/AppKit.h>

/* The result of a widget update. */
enum {
	NCUpdateResultNewData = 0,
	NCUpdateResultNoData = 1,
	NCUpdateResultFailed = 2
};
typedef NSUInteger NCUpdateResult;

/* The methods that Notification Center calls on a widget. */
@protocol NCWidgetProviding <NSObject>
@optional
- (void)widgetPerformUpdateWithCompletionHandler:(void (^)(NCUpdateResult result))completionHandler;
- (NSEdgeInsets)widgetMarginInsetsForProposedMarginInsets:(NSEdgeInsets)defaultMarginInset;
@property (readonly) BOOL widgetAllowsEditing;
- (void)widgetDidBeginEditing;
- (void)widgetDidEndEditing;
@end

/* The object that shows or hides the widget of the app. */
@interface NCWidgetController : NSObject
+ (instancetype)widgetController;
- (void)setHasContent:(BOOL)flag forWidgetWithBundleIdentifier:(NSString *)bundleID;
@end
