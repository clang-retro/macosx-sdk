/*
 * WebUIDelegate.h: the delegate that controls the windows, panels,
 * menus and dragging of a WebView.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>
#include <limits.h>

@class WebFrame;
@class WebFrameView;
@class WebView;

/* The tags of the items of the default context menu. */
enum {
	WebMenuItemTagOpenLinkInNewWindow = 1,
	WebMenuItemTagDownloadLinkToDisk,
	WebMenuItemTagCopyLinkToClipboard,
	WebMenuItemTagOpenImageInNewWindow,
	WebMenuItemTagDownloadImageToDisk,
	WebMenuItemTagCopyImageToClipboard,
	WebMenuItemTagOpenFrameInNewWindow,
	WebMenuItemTagCopy,
	WebMenuItemTagGoBack,
	WebMenuItemTagGoForward,
	WebMenuItemTagStop,
	WebMenuItemTagReload,
	WebMenuItemTagCut,
	WebMenuItemTagPaste,
	WebMenuItemTagSpellingGuess,
	WebMenuItemTagNoGuessesFound,
	WebMenuItemTagIgnoreSpelling,
	WebMenuItemTagLearnSpelling,
	WebMenuItemTagOther,
	WebMenuItemTagSearchInSpotlight,
	WebMenuItemTagSearchWeb,
	WebMenuItemTagLookUpInDictionary,
	WebMenuItemTagOpenWithDefaultApplication,
	WebMenuItemPDFActualSize,
	WebMenuItemPDFZoomIn,
	WebMenuItemPDFZoomOut,
	WebMenuItemPDFAutoSize,
	WebMenuItemPDFSinglePage,
	WebMenuItemPDFFacingPages,
	WebMenuItemPDFContinuous,
	WebMenuItemPDFNextPage,
	WebMenuItemPDFPreviousPage
};

/* What a WebView does with content dragged onto it (bit masks). */
typedef enum {
	WebDragDestinationActionNone = 0,
	WebDragDestinationActionDHTML = 1,
	WebDragDestinationActionEdit = 2,
	WebDragDestinationActionLoad = 4,
	WebDragDestinationActionAny = UINT_MAX
} WebDragDestinationAction;

/* What a WebView can drag out of its content (bit masks). */
typedef enum {
	WebDragSourceActionNone = 0,
	WebDragSourceActionDHTML = 1,
	WebDragSourceActionImage = 2,
	WebDragSourceActionLink = 4,
	WebDragSourceActionSelection = 8,
	WebDragSourceActionAny = UINT_MAX
} WebDragSourceAction;

/* The listener of an open panel of a file upload control. */
@protocol WebOpenPanelResultListener <NSObject>
- (void)chooseFilename:(NSString *)fileName;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)chooseFilenames:(NSArray *)fileNames;
#endif
- (void)cancel;
@end

/* The methods of a UI delegate. All of them are optional. */
@interface NSObject (WebUIDelegate)
- (WebView *)webView:(WebView *)sender createWebViewWithRequest:(NSURLRequest *)request;
- (void)webViewShow:(WebView *)sender;
- (WebView *)webView:(WebView *)sender createWebViewModalDialogWithRequest:(NSURLRequest *)request;
- (void)webViewRunModal:(WebView *)sender;
- (void)webViewClose:(WebView *)sender;
- (void)webViewFocus:(WebView *)sender;
- (void)webViewUnfocus:(WebView *)sender;
- (NSResponder *)webViewFirstResponder:(WebView *)sender;
- (void)webView:(WebView *)sender makeFirstResponder:(NSResponder *)responder;
- (void)webView:(WebView *)sender setStatusText:(NSString *)text;
- (NSString *)webViewStatusText:(WebView *)sender;
- (BOOL)webViewAreToolbarsVisible:(WebView *)sender;
- (void)webView:(WebView *)sender setToolbarsVisible:(BOOL)visible;
- (BOOL)webViewIsStatusBarVisible:(WebView *)sender;
- (void)webView:(WebView *)sender setStatusBarVisible:(BOOL)visible;
- (BOOL)webViewIsResizable:(WebView *)sender;
- (void)webView:(WebView *)sender setResizable:(BOOL)resizable;
- (void)webView:(WebView *)sender setFrame:(NSRect)frame;
- (NSRect)webViewFrame:(WebView *)sender;
- (void)webView:(WebView *)sender setContentRect:(NSRect)frame;
- (NSRect)webViewContentRect:(WebView *)sender;

/* JavaScript panels. */
- (void)webView:(WebView *)sender runJavaScriptAlertPanelWithMessage:(NSString *)message;
- (BOOL)webView:(WebView *)sender runJavaScriptConfirmPanelWithMessage:(NSString *)message;
- (NSString *)webView:(WebView *)sender runJavaScriptTextInputPanelWithPrompt:(NSString *)prompt defaultText:(NSString *)defaultText;
- (void)webView:(WebView *)sender runJavaScriptAlertPanelWithMessage:(NSString *)message initiatedByFrame:(WebFrame *)frame;
- (BOOL)webView:(WebView *)sender runJavaScriptConfirmPanelWithMessage:(NSString *)message initiatedByFrame:(WebFrame *)frame;
- (NSString *)webView:(WebView *)sender runJavaScriptTextInputPanelWithPrompt:(NSString *)prompt defaultText:(NSString *)defaultText initiatedByFrame:(WebFrame *)frame;
- (BOOL)webView:(WebView *)sender runBeforeUnloadConfirmPanelWithMessage:(NSString *)message initiatedByFrame:(WebFrame *)frame;
- (void)webView:(WebView *)sender runOpenPanelForFileButtonWithResultListener:(id <WebOpenPanelResultListener>)resultListener;

/* Mouse, menus and validation. */
- (void)webView:(WebView *)sender mouseDidMoveOverElement:(NSDictionary *)elementInformation modifierFlags:(unsigned int)modifierFlags;
- (NSArray *)webView:(WebView *)sender contextMenuItemsForElement:(NSDictionary *)element defaultMenuItems:(NSArray *)defaultMenuItems;
- (BOOL)webView:(WebView *)webView validateUserInterfaceItem:(id <NSValidatedUserInterfaceItem>)item defaultValidation:(BOOL)defaultValidation;
- (BOOL)webView:(WebView *)webView shouldPerformAction:(SEL)action fromSender:(id)sender;

/* Dragging. */
- (unsigned)webView:(WebView *)webView dragDestinationActionMaskForDraggingInfo:(id <NSDraggingInfo>)draggingInfo;
- (void)webView:(WebView *)webView willPerformDragDestinationAction:(WebDragDestinationAction)action forDraggingInfo:(id <NSDraggingInfo>)draggingInfo;
- (unsigned)webView:(WebView *)webView dragSourceActionMaskForPoint:(NSPoint)point;
- (void)webView:(WebView *)webView willPerformDragSourceAction:(WebDragSourceAction)action fromPoint:(NSPoint)point withPasteboard:(NSPasteboard *)pasteboard;

/* Printing. */
- (void)webView:(WebView *)sender printFrameView:(WebFrameView *)frameView;
- (float)webViewHeaderHeight:(WebView *)sender;
- (float)webViewFooterHeight:(WebView *)sender;
- (void)webView:(WebView *)sender drawHeaderInRect:(NSRect)rect;
- (void)webView:(WebView *)sender drawFooterInRect:(NSRect)rect;
@end
