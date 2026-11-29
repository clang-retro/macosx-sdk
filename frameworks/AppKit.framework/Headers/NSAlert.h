/*
 * NSAlert.h: an alert that the program can show modally or as a sheet
 * (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSButton, NSError, NSImage, NSPanel, NSString, NSView, NSWindow;

/* The style of an alert. */
typedef enum {
	NSWarningAlertStyle = 0,
	NSInformationalAlertStyle = 1,
	NSCriticalAlertStyle = 2
} NSAlertStyle;

/* The return codes of the first three buttons. */
enum {
	NSAlertFirstButtonReturn = 1000,
	NSAlertSecondButtonReturn = 1001,
	NSAlertThirdButtonReturn = 1002
};

/* An alert: a message, informative text, an icon and buttons. */
@interface NSAlert : NSObject {
@private
	void *_retro_NSAlert_reserved[29];
}
+ (NSAlert *)alertWithError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (NSAlert *)alertWithMessageText:(NSString *)message defaultButton:(NSString *)defaultButton alternateButton:(NSString *)alternateButton otherButton:(NSString *)otherButton informativeTextWithFormat:(NSString *)format, ...;
- (void)setMessageText:(NSString *)messageText;
- (void)setInformativeText:(NSString *)informativeText;
- (NSString *)messageText;
- (NSString *)informativeText;
- (void)setIcon:(NSImage *)icon;
- (NSImage *)icon;
- (NSButton *)addButtonWithTitle:(NSString *)title;
- (NSArray *)buttons;
- (void)setShowsHelp:(BOOL)showsHelp;
- (BOOL)showsHelp;
- (void)setHelpAnchor:(NSString *)anchor;
- (NSString *)helpAnchor;
- (void)setAlertStyle:(NSAlertStyle)style;
- (NSAlertStyle)alertStyle;
- (void)setDelegate:(id)delegate;
- (id)delegate;
- (int)runModal;
- (void)beginSheetModalForWindow:(NSWindow *)window modalDelegate:(id)delegate didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (id)window;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setShowsSuppressionButton:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)showsSuppressionButton AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSButton *)suppressionButton AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAccessoryView:(NSView *)view AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSView *)accessoryView AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)layout AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* The method that a delegate of an alert can have. */
@interface NSObject (NSAlertDelegate)
- (BOOL)alertShowHelp:(NSAlert *)alert;
@end
