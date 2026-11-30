/*
 * NSPrintPanel.h: the panel that gets the print settings from the user.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSPanel.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSPrintInfo, NSSet, NSView, NSViewController, NSWindow;

/* The keys of the job style hints (10.2 and later). */
APPKIT_EXTERN NSString *NSPrintPhotoJobStyleHint;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
APPKIT_EXTERN NSString *NSPrintAllPresetsJobStyleHint AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSPrintNoPresetsJobStyleHint AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The parts of the print panel (10.5 and later). */
enum {
	NSPrintPanelShowsCopies = 0x01,
	NSPrintPanelShowsPageRange = 0x02,
	NSPrintPanelShowsPaperSize = 0x04,
	NSPrintPanelShowsOrientation = 0x08,
	NSPrintPanelShowsScaling = 0x10,
	NSPrintPanelShowsPageSetupAccessory = 0x100,
	NSPrintPanelShowsPreview = 0x20000
};
typedef int NSPrintPanelOptions;

/* The keys of the summary items of a print panel accessory (10.5 and
   later). */
APPKIT_EXTERN NSString *const NSPrintPanelAccessorySummaryItemNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *const NSPrintPanelAccessorySummaryItemDescriptionKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A view controller that adds controls to the print panel (10.5 and
   later). */
@protocol NSPrintPanelAccessorizing
- (NSArray *)localizedSummaryItems;
@optional
- (NSSet *)keyPathsForValuesAffectingPreview;
@end

#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
/* The print panel. From 10.4 it is an object that runs a panel. */
@interface NSPrintPanel : NSObject {
@private
	void *_retro_NSPrintPanel_reserved[61];
}
#else
/* The print panel. */
@interface NSPrintPanel : NSPanel {
@private
	void *_retro_NSPrintPanel_reserved[12];
}
#endif
+ (NSPrintPanel *)printPanel;
- (void)setJobStyleHint:(NSString *)hint AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSString *)jobStyleHint AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)beginSheetWithPrintInfo:(NSPrintInfo *)printInfo modalForWindow:(NSWindow *)docWindow delegate:(id)delegate didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (int)runModal;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setOptions:(NSPrintPanelOptions)options AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSPrintPanelOptions)options AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)runModalWithPrintInfo:(NSPrintInfo *)printInfo AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSPrintInfo *)printInfo AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)addAccessoryController:(NSViewController *)accessoryController AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)removeAccessoryController:(NSViewController *)accessoryController AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)accessoryControllers AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#else
- (void)setAccessoryView:(NSView *)aView;
- (NSView *)accessoryView;
- (void)updateFromPrintInfo;
- (void)finalWritePrintInfo;
#endif
@end
