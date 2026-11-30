/*
 * IKFilterBrowserPanel.h: a panel with which the user selects a Core
 * Image filter.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>

@class IKFilterBrowserView;

/* Notifications. */
extern NSString * const IKFilterBrowserFilterSelectedNotification;
extern NSString * const IKFilterBrowserFilterDoubleClickNotification;
extern NSString * const IKFilterBrowserWillPreviewFilterNotification;

/* The keys of the options. */
extern NSString * const IKFilterBrowserShowCategories;
extern NSString * const IKFilterBrowserShowPreview;
extern NSString * const IKFilterBrowserExcludeCategories;
extern NSString * const IKFilterBrowserExcludeFilters;
extern NSString * const IKFilterBrowserDefaultInputImage;

@interface IKFilterBrowserPanel : NSPanel
{
	void *_retro_IKFilterBrowserPanel_reserved[1];
}
+ (id)filterBrowserPanelWithStyleMask:(unsigned int)styleMask;
- (NSString *)filterName;
- (void)beginWithOptions:(NSDictionary *)inOptions modelessDelegate:(id)modelessDelegate
    didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (void)beginSheetWithOptions:(NSDictionary *)inOptions modalForWindow:(NSWindow *)docWindow
    modalDelegate:(id)modalDelegate didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (int)runModalWithOptions:(NSDictionary *)inOptions;
- (IKFilterBrowserView *)filterBrowserViewWithOptions:(NSDictionary *)inOptions;
- (void)finish:(id)sender;
@end
