/*
 * WebHistoryItem.h: one visited page in the history or in a
 * back-forward list.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>

@class WebHistoryItemPrivate;

/* Posted when a history item changes. */
extern NSString *WebHistoryItemChangedNotification;

@interface WebHistoryItem : NSObject <NSCopying>
{
@private
	WebHistoryItemPrivate *_private;
}
- (id)initWithURLString:(NSString *)URLString title:(NSString *)title lastVisitedTimeInterval:(NSTimeInterval)time;
- (NSString *)originalURLString;
- (NSString *)URLString;
- (NSString *)title;
- (NSTimeInterval)lastVisitedTimeInterval;
- (void)setAlternateTitle:(NSString *)alternateTitle;
- (NSString *)alternateTitle;
- (NSImage *)icon;
@end
