/*
 * DRSetupPanel.h: the superclass of the burn and erase setup panels,
 * in which the user selects a device (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording UI documentation.
 *
 * The instance variables of the Disc Recording UI classes are not
 * given. Do not make subclasses of them.
 */
#import <AppKit/AppKit.h>
#import <DiscRecording/DiscRecording.h>

/* A setup panel. */
@interface DRSetupPanel : NSPanel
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
