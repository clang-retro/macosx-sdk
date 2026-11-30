/*
 * DRSetupPanel.h: the superclass of the burn and erase setup panels,
 * in which the user selects a device (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording UI documentation.
 *
 * The Disc Recording UI classes have reserved words in place of their
 * instance variables. They give the instance sizes of the classes on
 * Mac OS X 10.4 and 10.5 (measured).
 */
#import <AppKit/AppKit.h>
#import <DiscRecording/DiscRecording.h>

/* A setup panel. */
@interface DRSetupPanel : NSPanel {
	void *_retro_DRSetupPanel_reserved[9];
}
- (id)initWithNibName:(NSString *)nibName;
- (int)runSetupPanel;
- (void)beginSetupSheetForWindow:(NSWindow *)owner modalDelegate:(id)modalDelegate
                  didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (IBAction)ok:(id)sender;
- (IBAction)cancel:(id)sender;
- (IBAction)eject:(id)sender;
- (IBAction)open:(id)sender;
- (IBAction)close:(id)sender;
- (void)deviceSelectionChanged:(DRDevice *)device;
- (BOOL)mediaStateChanged:(NSDictionary *)status;
- (void)setupForDisplay;
@end

/* The messages that the delegate of a setup panel gets. */
@interface NSObject (DRSetupPanelDelegate)
- (BOOL)setupPanel:(DRSetupPanel *)aPanel deviceCouldBeTarget:(NSDictionary *)deviceInfo;
- (BOOL)setupPanel:(DRSetupPanel *)aPanel deviceContainsSuitableMedia:(NSDictionary *)deviceStatus
      promptString:(NSString **)prompt;
- (void)setupPanelDeviceSelectionChanged:(NSNotification *)aNotification;
- (BOOL)setupPanelShouldHandleMediaReservations:(DRSetupPanel *)aPanel;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern NSString *const DRSetupPanelPropertiesDidChangeNotification;
#endif
