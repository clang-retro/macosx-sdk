/*
 * IKFilterBrowserView.h: a view that lists the Core Image filters.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>

@interface IKFilterBrowserView : NSView
{
@private
	id _filterBrowser;
	void *_retro_IKFilterBrowserView_reserved[20];
}
- (void)setPreviewState:(BOOL)inState;
- (NSString *)filterName;
@end
