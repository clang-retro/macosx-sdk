/*
 * WebBackForwardList.h: the back and forward lists of a WebView.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>

@class WebHistoryItem;
@class WebBackForwardListPrivate;

@interface WebBackForwardList : NSObject
{
@private
	WebBackForwardListPrivate *_private;
}
- (void)addItem:(WebHistoryItem *)item;
- (void)goBack;
- (void)goForward;
- (void)goToItem:(WebHistoryItem *)item;
- (WebHistoryItem *)backItem;
- (WebHistoryItem *)currentItem;
- (WebHistoryItem *)forwardItem;
- (NSArray *)backListWithLimit:(int)limit;
- (NSArray *)forwardListWithLimit:(int)limit;
- (int)capacity;
- (void)setCapacity:(int)size;
- (int)backListCount;
- (int)forwardListCount;
- (BOOL)containsItem:(WebHistoryItem *)item;
- (WebHistoryItem *)itemAtIndex:(int)index;
@end

@interface WebBackForwardList (WebBackForwardListDeprecated)
- (void)setPageCacheSize:(unsigned)size;
- (unsigned)pageCacheSize;
@end
