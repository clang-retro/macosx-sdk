/*
 * DREraseProgressPanel.h: the panel that shows the progress of an
 * erase (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording UI documentation.
 */
#import <AppKit/AppKit.h>
#import <DiscRecording/DiscRecording.h>

/* The notifications of the panel. */
extern NSString *const DREraseProgressPanelWillBeginNotification;
extern NSString *const DREraseProgressPanelDidFinishNotification;

/* The erase progress panel. */
@interface DREraseProgressPanel : NSPanel {
	void *_retro_DREraseProgressPanel_reserved[8];
}
+ (DREraseProgressPanel *)progressPanel;
- (void)beginProgressSheetForErase:(DRErase *)erase modalForWindow:(NSWindow *)docWindow;
- (void)beginProgressPanelForErase:(DRErase *)erase;
- (void)setDescription:(NSString *)description;
- (NSString *)description;
@end

/* The messages that the delegate of the panel gets. */
@interface NSObject (DREraseProgressPanelDelegateMethods)
- (void)eraseProgressPanelWillBegin:(NSNotification *)aNotification;
- (void)eraseProgressPanelDidFinish:(NSNotification *)aNotification;
- (BOOL)eraseProgressPanel:(DREraseProgressPanel *)theErasePanel eraseDidFinish:(DRErase *)erase;
@end
