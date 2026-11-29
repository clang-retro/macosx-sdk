/*
 * NSQuickDrawView.h: a view that draws with QuickDraw.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 *
 * NSQuickDrawView is deprecated in Mac OS X 10.4. Draw with Quartz.
 */
#import <AppKit/NSView.h>

/* A view with a QuickDraw graphics port. */
@interface NSQuickDrawView : NSView {
@private
	void *_retro_NSQuickDrawView_reserved[3];
}
- (void *)qdPort;
@end
