/*
 * QuartzFilterManager.h: the manager of the Quartz filters of the user,
 * and its notifications.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Filters documentation.
 */
#import <AppKit/AppKit.h>
#import <QuartzFilters/QuartzFilter.h>

/* Notifications. */
extern NSString * const kQuartzFilterManagerDidAddFilterNotification;
extern NSString * const kQuartzFilterManagerDidRemoveFilterNotification;
extern NSString * const kQuartzFilterManagerDidModifyFilterNotification;
extern NSString * const kQuartzFilterManagerDidSelectFilterNotification;

@interface QuartzFilterManager : NSObject
{
@private
	void *_privateData;
}
+ (QuartzFilterManager *)filterManager;
/* Return the filters of the given domains (application, PDF workflow,
   printing). */
+ (NSArray *)filtersInDomains:(NSArray *)domains;
- (NSPanel *)filterPanel;
- (NSView *)filterView;
- (QuartzFilter *)selectedFilter;
- (BOOL)selectFilter:(QuartzFilter *)filter;
- (void)setDelegate:(id)aDelegate;
- (id)delegate;
- (QuartzFilter *)importFilter:(NSDictionary *)filterProperties;
@end

/* The methods of the delegate of the manager. */
@interface NSObject (QuartzFilterManagerDelegate)
- (void)quartzFilterManager:(QuartzFilterManager *)sender didAddFilter:(QuartzFilter *)filter;
- (void)quartzFilterManager:(QuartzFilterManager *)sender didRemoveFilter:(QuartzFilter *)filter;
- (void)quartzFilterManager:(QuartzFilterManager *)sender didModifyFilter:(QuartzFilter *)filter;
- (void)quartzFilterManager:(QuartzFilterManager *)sender didSelectFilter:(QuartzFilter *)filter;
@end
