/*
 * DREraseSetupPanel.h: the panel in which the user sets up an erase
 * (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording UI documentation.
 */
#import <DiscRecordingUI/DRSetupPanel.h>

/* The erase setup panel. */
@interface DREraseSetupPanel : DRSetupPanel {
	void *_retro_DREraseSetupPanel_reserved[4];
}
+ (DREraseSetupPanel *)setupPanel;
- (DRErase *)eraseObject;
- (IBAction)eraseType:(id)sender;
@end
