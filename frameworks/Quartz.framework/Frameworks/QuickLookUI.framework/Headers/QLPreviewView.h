/*
 * QLPreviewView.h: a view that shows a Quick Look preview in a window
 * (Mac OS X 10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quick Look documentation.
 */
#import <AppKit/AppKit.h>
#import <QuickLookUI/QLPreviewItem.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The styles of the view. */
enum {
	QLPreviewViewStyleNormal = 0,
	QLPreviewViewStyleCompact = 1
};
typedef NSUInteger QLPreviewViewStyle;

/* The preview view. Do not make a subclass of it on i386. */
@interface QLPreviewView : NSView {
	void *_retro_QLPreviewView_reserved[4];
}
- (id)initWithFrame:(NSRect)frame style:(QLPreviewViewStyle)style;
- (id)initWithFrame:(NSRect)frame;
- (id <QLPreviewItem>)previewItem;
- (void)setPreviewItem:(id <QLPreviewItem>)item;
- (void)refreshPreviewItem;
- (id)displayState;
- (void)setDisplayState:(id)state;
- (void)close;
- (BOOL)shouldCloseWithWindow;
- (void)setShouldCloseWithWindow:(BOOL)flag;
- (BOOL)autostarts;
- (void)setAutostarts:(BOOL)flag;
@end
#endif
