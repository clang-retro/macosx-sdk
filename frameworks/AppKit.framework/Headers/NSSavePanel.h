/*
 * NSSavePanel.h: the panel that asks the user where to save a file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSPanel.h>
#import <AppKit/NSNibDeclarations.h>

@class NSArray, NSString, NSURL, NSView;

/* The tags of the controls of the panel. */
enum {
	NSFileHandlingPanelCancelButton = NSCancelButton,
	NSFileHandlingPanelOKButton = NSOKButton
};

/* A panel that gets a file name and a directory from the user. */
@interface NSSavePanel : NSPanel {
@private
	void *_retro_NSSavePanel_reserved[32];
}
+ (NSSavePanel *)savePanel;
- (NSURL *)URL;
- (NSString *)filename;
- (NSString *)directory;
- (void)setDirectory:(NSString *)path;
- (NSString *)requiredFileType;
- (void)setRequiredFileType:(NSString *)type;
- (NSArray *)allowedFileTypes AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setAllowedFileTypes:(NSArray *)types AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)allowsOtherFileTypes AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setAllowsOtherFileTypes:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSView *)accessoryView;
- (void)setAccessoryView:(NSView *)view;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (BOOL)isExpanded AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)canCreateDirectories AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setCanCreateDirectories:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)canSelectHiddenExtension;
- (void)setCanSelectHiddenExtension:(BOOL)flag;
- (BOOL)isExtensionHidden;
- (void)setExtensionHidden:(BOOL)flag;
- (BOOL)treatsFilePackagesAsDirectories;
- (void)setTreatsFilePackagesAsDirectories:(BOOL)flag;
- (NSString *)prompt;
- (void)setPrompt:(NSString *)prompt;
- (NSString *)title;
- (void)setTitle:(NSString *)title;
- (NSString *)nameFieldLabel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setNameFieldLabel:(NSString *)label AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSString *)message AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setMessage:(NSString *)message AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)validateVisibleColumns;
- (IBAction)ok:(id)sender;
- (IBAction)cancel:(id)sender;
- (void)beginSheetForDirectory:(NSString *)path file:(NSString *)name modalForWindow:(NSWindow *)docWindow modalDelegate:(id)delegate didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (int)runModalForDirectory:(NSString *)path file:(NSString *)name;
- (int)runModal;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)showsHiddenFiles AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setShowsHiddenFiles:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* The methods that a delegate of a save panel can have. */
@interface NSObject (NSSavePanelDelegate)
- (BOOL)panel:(id)sender shouldShowFilename:(NSString *)filename;
- (NSComparisonResult)panel:(id)sender compareFilename:(NSString *)name1 with:(NSString *)name2 caseSensitive:(BOOL)caseSensitive;
- (BOOL)panel:(id)sender isValidFilename:(NSString *)filename;
- (NSString *)panel:(id)sender userEnteredFilename:(NSString *)filename confirmed:(BOOL)okFlag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)panel:(id)sender willExpand:(BOOL)expanding AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)panel:(id)sender directoryDidChange:(NSString *)path AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)panelSelectionDidChange:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end
