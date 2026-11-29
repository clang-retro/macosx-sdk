/*
 * NSPageLayout.h: the page setup panel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSPanel.h>
#import <AppKit/NSApplication.h>

@class NSPrintInfo, NSView, NSWindow;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
/* The page setup panel. From 10.4 it is an object that runs a panel. */
@interface NSPageLayout : NSObject {
@private
	void *_retro_NSPageLayout_reserved[46];
}
#else
/* The page setup panel. */
@interface NSPageLayout : NSPanel {
@private
	void *_retro_NSPageLayout_reserved[8];
}
#endif
+ (NSPageLayout *)pageLayout;
- (void)beginSheetWithPrintInfo:(NSPrintInfo *)printInfo modalForWindow:(NSWindow *)docWindow delegate:(id)delegate didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (int)runModalWithPrintInfo:(NSPrintInfo *)printInfo;
- (int)runModal;
- (NSPrintInfo *)printInfo;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1050
- (void)setAccessoryView:(NSView *)aView;
- (NSView *)accessoryView;
- (void)readPrintInfo;
- (void)writePrintInfo;
#endif
@end

/* The method that opens the page setup panel for the application. */
@interface NSApplication (NSPageLayoutPanel)
- (void)runPageLayout:(id)sender;
@end
