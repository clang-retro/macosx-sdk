/*
 * DRBurnSetupPanel.h: the panel in which the user sets up a burn
 * (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording UI documentation.
 */
#import <DiscRecordingUI/DRSetupPanel.h>

/* The title of the default button. */
extern NSString *const DRBurnSetupPanelDefaultButtonDefaultTitle;

/* The burn setup panel. */
@interface DRBurnSetupPanel : DRSetupPanel {
	void *_retro_DRBurnSetupPanel_reserved[13];
}
+ (DRBurnSetupPanel *)setupPanel;
- (void)setDefaultButtonTitle:(NSString *)title;
- (void)setCanSelectTestBurn:(BOOL)flag;
- (void)setCanSelectAppendableMedia:(BOOL)flag;
- (DRBurn *)burnObject;
- (IBAction)expand:(id)sender;
- (IBAction)burnSpeed:(id)sender;
- (IBAction)appendable:(id)sender;
- (IBAction)completionActionEject:(id)sender;
- (IBAction)completionActionMount:(id)sender;
- (IBAction)testBurn:(id)sender;
- (IBAction)verifyBurn:(id)sender;
@end
