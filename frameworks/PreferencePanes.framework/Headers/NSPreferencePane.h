/*
 * NSPreferencePane.h: the base class of the preference panes of System
 * Preferences (Mac OS X 10.1 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Preference Panes documentation.
 */
#import <AvailabilityMacros.h>
#import <AppKit/AppKit.h>

/* The replies to shouldUnselect. */
typedef enum NSPreferencePaneUnselectReply {
	NSUnselectCancel = 0,
	NSUnselectNow = 1,
	NSUnselectLater = 2
} NSPreferencePaneUnselectReply;

/* The keys of the help menu items in the Info.plist file of a pane. */
#define kNSPrefPaneHelpMenuInfoPListKey @"NSPrefPaneHelpAnchors"
#define kNSPrefPaneHelpMenuTitleKey @"title"
#define kNSPrefPaneHelpMenuAnchorKey @"anchor"

/* Post one of these after a reply of NSUnselectLater. */
extern NSString *NSPreferencePaneDoUnselectNotification;
extern NSString *NSPreferencePaneCancelUnselectNotification;

/* A preference pane: the principal class of a .prefPane bundle. */
@interface NSPreferencePane : NSObject
{
@private
	IBOutlet NSWindow *_window;
	IBOutlet NSView *_initialKeyView;
	IBOutlet NSView *_firstKeyView;
	IBOutlet NSView *_lastKeyView;
	NSView *_mainView;
	NSBundle *_bundle;
	id _reserved1;
	id _reserved2;
	id _reserved3;
}
- (id)initWithBundle:(NSBundle *)bundle;
- (NSBundle *)bundle;

/* The main view. */
- (NSView *)loadMainView;
- (void)mainViewDidLoad;
- (NSString *)mainNibName;
- (void)assignMainView;
- (NSView *)mainView;
- (void)setMainView:(NSView *)view;

/* Selection. */
- (void)willSelect;
- (void)didSelect;
- (NSPreferencePaneUnselectReply)shouldUnselect;
- (void)replyToShouldUnselect:(BOOL)shouldUnselect;
- (void)willUnselect;
- (void)didUnselect;
- (BOOL)isSelected;

/* The key view loop. */
- (NSView *)initialKeyView;
- (void)setInitialKeyView:(NSView *)view;
- (NSView *)firstKeyView;
- (void)setFirstKeyView:(NSView *)view;
- (NSView *)lastKeyView;
- (void)setLastKeyView:(NSView *)view;
- (BOOL)autoSaveTextFields;

/* Change the help menu of System Preferences (Mac OS X 10.3 and later). */
- (void)updateHelpMenuWithArray:(NSArray *)inArrayOfMenuItems;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The keys of the help menu items of a preference pane (10.7). The
   kNSPrefPaneHelpMenu macros above have the same values. */
extern NSString * const NSPrefPaneHelpMenuInfoPListKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern NSString * const NSPrefPaneHelpMenuTitleKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern NSString * const NSPrefPaneHelpMenuAnchorKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
