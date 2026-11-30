/*
 * DRBurnProgressPanel.h: the panel that shows the progress of a burn
 * (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording UI documentation.
 */
#import <AppKit/AppKit.h>
#import <DiscRecording/DiscRecording.h>

/* The notifications of the panel. */
extern NSString *const DRBurnProgressPanelWillBeginNotification;
extern NSString *const DRBurnProgressPanelDidFinishNotification;

/* The burn progress panel. */
@interface DRBurnProgressPanel : NSPanel {
	void *_retro_DRBurnProgressPanel_reserved[12];
}
+ (DRBurnProgressPanel *)progressPanel;
- (void)beginProgressSheetForBurn:(DRBurn *)burn layout:(id)layout modalForWindow:(NSWindow *)docWindow;
- (void)beginProgressPanelForBurn:(DRBurn *)burn layout:(id)layout;
- (void)setDescription:(NSString *)description;
- (NSString *)description;
- (BOOL)verboseProgressStatus;
- (void)setVerboseProgressStatus:(BOOL)verbose;
- (IBAction)stopBurn:(id)sender;
@end

/* The messages that the delegate of the panel gets. */
@interface NSObject (DRBurnProgressPanelDelegateMethods)
- (void)burnProgressPanelWillBegin:(NSNotification *)aNotification;
- (void)burnProgressPanelDidFinish:(NSNotification *)aNotification;
- (BOOL)burnProgressPanel:(DRBurnProgressPanel *)theBurnPanel burnDidFinish:(DRBurn *)burn;
@end
