/*
 * WebFrameView.h: the view of a WebFrame. It holds the document view
 * and the scroll bars.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <WebKit/WebDocument.h>

@class WebFrame;
@class WebFrameViewPrivate;

@interface WebFrameView : NSView
{
@private
	WebFrameViewPrivate *_private;
}
- (WebFrame *)webFrame;
- (NSView <WebDocumentView> *)documentView;
- (void)setAllowsScrolling:(BOOL)flag;
- (BOOL)allowsScrolling;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)canPrintHeadersAndFooters AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSPrintOperation *)printOperationWithPrintInfo:(NSPrintInfo *)printInfo AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)documentViewShouldHandlePrint AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)printDocumentView AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
