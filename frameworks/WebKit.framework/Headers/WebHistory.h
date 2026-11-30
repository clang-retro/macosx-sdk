/*
 * WebHistory.h: the list of visited pages, grouped by day.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>

@class WebHistoryItem;
@class WebHistoryPrivate;

/* The notifications of WebHistory. */
extern NSString *WebHistoryItemsAddedNotification;
extern NSString *WebHistoryItemsRemovedNotification;
extern NSString *WebHistoryAllItemsRemovedNotification;
extern NSString *WebHistoryLoadedNotification;
extern NSString *WebHistorySavedNotification;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *WebHistoryItemsDiscardedWhileLoadingNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The key of the items in the user information of a notification. */
extern NSString *WebHistoryItemsKey;

@interface WebHistory : NSObject
{
@private
	WebHistoryPrivate *_historyPrivate;
}
+ (WebHistory *)optionalSharedHistory;
+ (void)setOptionalSharedHistory:(WebHistory *)history;
- (BOOL)loadFromURL:(NSURL *)URL error:(NSError **)error;
- (BOOL)saveToURL:(NSURL *)URL error:(NSError **)error;
- (void)addItems:(NSArray *)newItems;
- (void)removeItems:(NSArray *)items;
- (void)removeAllItems;
- (NSArray *)orderedLastVisitedDays;
- (NSArray *)orderedItemsLastVisitedOnDay:(NSCalendarDate *)calendarDate;
- (WebHistoryItem *)itemForURL:(NSURL *)URL;
- (void)setHistoryItemLimit:(int)limit;
- (int)historyItemLimit;
- (void)setHistoryAgeInDaysLimit:(int)limit;
- (int)historyAgeInDaysLimit;
@end
