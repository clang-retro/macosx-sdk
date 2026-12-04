/*
 * QLPreviewPanel.h: the shared Quick Look panel, its data source and
 * its delegate (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quick Look documentation.
 */
#import <AppKit/AppKit.h>
#import <QuickLookUI/QLPreviewItem.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class QLPreviewPanel;

/* The Quick Look panel. There is one panel for each application. Do not
   make a subclass of it on i386. */
@interface QLPreviewPanel : NSPanel {
	void *_retro_QLPreviewPanel_reserved[4];
}
+ (QLPreviewPanel *)sharedPreviewPanel;
+ (BOOL)sharedPreviewPanelExists;
- (id)currentController;
- (void)updateController;
- (id)dataSource;
- (void)setDataSource:(id)dataSource;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (void)reloadData;
- (void)refreshCurrentPreviewItem;
- (NSInteger)currentPreviewItemIndex;
- (void)setCurrentPreviewItemIndex:(NSInteger)index;
- (id <QLPreviewItem>)currentPreviewItem;
- (id)displayState;
- (void)setDisplayState:(id)state;
- (BOOL)enterFullScreenMode:(NSScreen *)screen withOptions:(NSDictionary *)options;
- (void)exitFullScreenModeWithOptions:(NSDictionary *)options;
- (BOOL)isInFullScreenMode;
@end

/* The messages that the object that controls the panel gets. The panel
   finds this object in the responder chain. */
@interface NSObject (QLPreviewPanelController)
- (BOOL)acceptsPreviewPanelControl:(QLPreviewPanel *)panel;
- (void)beginPreviewPanelControl:(QLPreviewPanel *)panel;
- (void)endPreviewPanelControl:(QLPreviewPanel *)panel;
@end

/* The data source of the panel gives the items to show. */
@protocol QLPreviewPanelDataSource <NSObject>
@required
- (NSInteger)numberOfPreviewItemsInPreviewPanel:(QLPreviewPanel *)panel;
- (id <QLPreviewItem>)previewPanel:(QLPreviewPanel *)panel previewItemAtIndex:(NSInteger)index;
@end

/* The messages that the delegate of the panel gets. */
@protocol QLPreviewPanelDelegate <NSObject>
@optional
- (BOOL)previewPanel:(QLPreviewPanel *)panel handleEvent:(NSEvent *)event;
- (NSRect)previewPanel:(QLPreviewPanel *)panel sourceFrameOnScreenForPreviewItem:(id <QLPreviewItem>)item;
- (id)previewPanel:(QLPreviewPanel *)panel transitionImageForPreviewItem:(id <QLPreviewItem>)item
    contentRect:(NSRect *)contentRect;
@end
#endif
