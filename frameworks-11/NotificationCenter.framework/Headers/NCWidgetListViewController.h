/*
 * NCWidgetListViewController.h: a view controller that shows a list of
 * rows in a widget, and one that shows a search field.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Notification Center documentation.
 */
#import <AppKit/AppKit.h>

@protocol NCWidgetListViewDelegate, NCWidgetSearchViewDelegate;

/* A view controller that shows a list of rows. */
@interface NCWidgetListViewController : NSViewController
@property (assign) IBOutlet id <NCWidgetListViewDelegate> delegate;
@property (copy) NSArray *contents;
@property NSUInteger minimumVisibleRowCount;
@property (readonly) BOOL hasDividerLines;
@property BOOL editing;
@property BOOL showsAddButtonWhenEditing;
- (NSViewController *)viewControllerAtRow:(NSUInteger)row makeIfNecessary:(BOOL)makeIfNecesary;
- (NSUInteger)rowForViewController:(NSViewController *)viewController;
@end

/* The methods that the list calls on its delegate. */
@protocol NCWidgetListViewDelegate <NSObject>
- (NSViewController *)widgetList:(NCWidgetListViewController *)list viewControllerForRow:(NSUInteger)row;
@optional
- (void)widgetListPerformAddAction:(NCWidgetListViewController *)list;
- (BOOL)widgetList:(NCWidgetListViewController *)list shouldReorderRow:(NSUInteger)row;
- (void)widgetList:(NCWidgetListViewController *)list didReorderRow:(NSUInteger)row toRow:(NSUInteger)newIndex;
- (BOOL)widgetList:(NCWidgetListViewController *)list shouldRemoveRow:(NSUInteger)row;
- (void)widgetList:(NCWidgetListViewController *)list didRemoveRow:(NSUInteger)row;
@end

/* A view controller that shows a search field and its results. */
@interface NCWidgetSearchViewController : NSViewController
@property (assign) IBOutlet id <NCWidgetSearchViewDelegate> delegate;
@property (copy) NSArray *searchResults;
@property (copy) NSString *searchDescription;
@property (copy) NSString *searchResultsPlaceholderString;
@property (copy) NSString *searchResultKeyPath;
@end

/* The methods that the search view calls on its delegate. */
@protocol NCWidgetSearchViewDelegate <NSObject>
- (void)widgetSearch:(NCWidgetSearchViewController *)controller
		searchForTerm:(NSString *)searchTerm maxResults:(NSUInteger)max;
- (void)widgetSearchTermCleared:(NCWidgetSearchViewController *)controller;
- (void)widgetSearch:(NCWidgetSearchViewController *)controller resultSelected:(id)object;
@end
