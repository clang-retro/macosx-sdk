/*
 * WebView.h: the view that loads and shows web pages.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <AppKit/AppKit.h>

@class DOMCSSStyleDeclaration;
@class DOMDocument;
@class DOMElement;
@class DOMNode;
@class DOMRange;
@class WebArchive;
@class WebBackForwardList;
@class WebDataSource;
@class WebFrame;
@class WebFrameView;
@class WebHistoryItem;
@class WebPreferences;
@class WebScriptObject;
@class WebViewPrivate;

/* The keys of the element dictionaries (see elementAtPoint:). */
extern NSString *WebElementFrameKey;
extern NSString *WebElementImageAltStringKey;
extern NSString *WebElementImageKey;
extern NSString *WebElementImageRectKey;
extern NSString *WebElementImageURLKey;
extern NSString *WebElementIsSelectedKey;
extern NSString *WebElementLinkURLKey;
extern NSString *WebElementLinkTargetFrameKey;
extern NSString *WebElementLinkTitleKey;
extern NSString *WebElementLinkLabelKey;
extern NSString *WebElementDOMNodeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *WebElementLinkIsLiveKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The progress notifications. */
extern NSString *WebViewProgressStartedNotification;
extern NSString *WebViewProgressEstimateChangedNotification;
extern NSString *WebViewProgressFinishedNotification;

/* The editing notifications (Mac OS X 10.4 and later). */
extern NSString * const WebViewDidBeginEditingNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern NSString * const WebViewDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern NSString * const WebViewDidEndEditingNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern NSString * const WebViewDidChangeTypingStyleNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern NSString * const WebViewDidChangeSelectionNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

@interface WebView : NSView
{
@private
	WebViewPrivate *_private;
}
/* MIME types and view classes. */
+ (BOOL)canShowMIMEType:(NSString *)MIMEType;
+ (BOOL)canShowMIMETypeAsHTML:(NSString *)MIMEType;
+ (NSArray *)MIMETypesShownAsHTML AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (void)setMIMETypesShownAsHTML:(NSArray *)MIMETypes AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (NSURL *)URLFromPasteboard:(NSPasteboard *)pasteboard AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (NSString *)URLTitleFromPasteboard:(NSPasteboard *)pasteboard AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (void)registerViewClass:(Class)viewClass representationClass:(Class)representationClass forMIMEType:(NSString *)MIMEType;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (void)registerURLSchemeAsLocal:(NSString *)scheme AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

- (id)initWithFrame:(NSRect)frame frameName:(NSString *)frameName groupName:(NSString *)groupName;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)close AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setShouldCloseWithWindow:(BOOL)close AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)shouldCloseWithWindow AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Delegates. */
- (void)setUIDelegate:(id)delegate;
- (id)UIDelegate;
- (void)setResourceLoadDelegate:(id)delegate;
- (id)resourceLoadDelegate;
- (void)setDownloadDelegate:(id)delegate;
- (id)downloadDelegate;
- (void)setFrameLoadDelegate:(id)delegate;
- (id)frameLoadDelegate;
- (void)setPolicyDelegate:(id)delegate;
- (id)policyDelegate;

/* Frames and history. */
- (WebFrame *)mainFrame;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (WebFrame *)selectedFrame AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (WebBackForwardList *)backForwardList;
- (void)setMaintainsBackForwardList:(BOOL)flag;
- (BOOL)goBack;
- (BOOL)goForward;
- (BOOL)goToBackForwardItem:(WebHistoryItem *)item;

/* Text size, user agent and encoding. */
- (void)setTextSizeMultiplier:(float)multiplier;
- (float)textSizeMultiplier;
- (void)setApplicationNameForUserAgent:(NSString *)applicationName;
- (NSString *)applicationNameForUserAgent;
- (void)setCustomUserAgent:(NSString *)userAgentString;
- (NSString *)customUserAgent;
- (NSString *)userAgentForURL:(NSURL *)URL;
- (BOOL)supportsTextEncoding;
- (void)setCustomTextEncodingName:(NSString *)encodingName;
- (NSString *)customTextEncodingName;
- (void)setMediaStyle:(NSString *)mediaStyle AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)mediaStyle AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* JavaScript. */
- (NSString *)stringByEvaluatingJavaScriptFromString:(NSString *)script;
- (WebScriptObject *)windowScriptObject AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Preferences, host window and group. */
- (void)setPreferences:(WebPreferences *)prefs;
- (WebPreferences *)preferences;
- (void)setPreferencesIdentifier:(NSString *)anIdentifier;
- (NSString *)preferencesIdentifier;
- (void)setHostWindow:(NSWindow *)hostWindow;
- (NSWindow *)hostWindow;
- (BOOL)searchFor:(NSString *)string direction:(BOOL)forward caseSensitive:(BOOL)caseFlag wrap:(BOOL)wrapFlag;
- (void)setGroupName:(NSString *)groupName;
- (NSString *)groupName;

/* Load state. */
- (double)estimatedProgress;
- (BOOL)isLoading AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Elements, the pasteboard and dragging. */
- (NSDictionary *)elementAtPoint:(NSPoint)point;
- (NSArray *)pasteboardTypesForSelection;
- (void)writeSelectionWithPasteboardTypes:(NSArray *)types toPasteboard:(NSPasteboard *)pasteboard;
- (NSArray *)pasteboardTypesForElement:(NSDictionary *)element;
- (void)writeElement:(NSDictionary *)element withPasteboardTypes:(NSArray *)types toPasteboard:(NSPasteboard *)pasteboard;
- (void)moveDragCaretToPoint:(NSPoint)point AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)removeDragCaret AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The background and the main frame properties for bindings. */
- (void)setDrawsBackground:(BOOL)drawsBackground AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)drawsBackground AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setMainFrameURL:(NSString *)URLString AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)mainFrameURL AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (DOMDocument *)mainFrameDocument AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)mainFrameTitle AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSImage *)mainFrameIcon AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end

/* The actions for buttons and menu items. */
@interface WebView (WebIBActions) <NSUserInterfaceValidations>
- (IBAction)takeStringURLFrom:(id)sender;
- (IBAction)stopLoading:(id)sender;
- (IBAction)reload:(id)sender;
- (BOOL)canGoBack;
- (IBAction)goBack:(id)sender;
- (BOOL)canGoForward;
- (IBAction)goForward:(id)sender;
- (BOOL)canMakeTextLarger;
- (IBAction)makeTextLarger:(id)sender;
- (BOOL)canMakeTextSmaller;
- (IBAction)makeTextSmaller:(id)sender;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)canMakeTextStandardSize AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (IBAction)makeTextStandardSize:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (IBAction)toggleContinuousSpellChecking:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (IBAction)toggleSmartInsertDelete:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end

/* Editing (Mac OS X 10.4 and later). */
@interface WebView (WebViewCSS)
- (DOMCSSStyleDeclaration *)computedStyleForElement:(DOMElement *)element pseudoElement:(NSString *)pseudoElement;
@end

@interface WebView (WebViewEditing)
- (DOMRange *)editableDOMRangeForPoint:(NSPoint)point;
- (void)setSelectedDOMRange:(DOMRange *)range affinity:(NSSelectionAffinity)selectionAffinity;
- (DOMRange *)selectedDOMRange;
- (NSSelectionAffinity)selectionAffinity;
- (BOOL)maintainsInactiveSelection;
- (void)setEditable:(BOOL)flag;
- (BOOL)isEditable;
- (void)setTypingStyle:(DOMCSSStyleDeclaration *)style;
- (DOMCSSStyleDeclaration *)typingStyle;
- (void)setSmartInsertDeleteEnabled:(BOOL)flag;
- (BOOL)smartInsertDeleteEnabled;
- (void)setContinuousSpellCheckingEnabled:(BOOL)flag;
- (BOOL)isContinuousSpellCheckingEnabled;
- (int)spellCheckerDocumentTag;
- (NSUndoManager *)undoManager;
- (void)setEditingDelegate:(id)delegate;
- (id)editingDelegate;
- (DOMCSSStyleDeclaration *)styleDeclarationWithText:(NSString *)text;
@end

@interface WebView (WebViewUndoableEditing)
- (void)replaceSelectionWithNode:(DOMNode *)node;
- (void)replaceSelectionWithText:(NSString *)text;
- (void)replaceSelectionWithMarkupString:(NSString *)markupString;
- (void)replaceSelectionWithArchive:(WebArchive *)archive;
- (void)deleteSelection;
- (void)applyStyle:(DOMCSSStyleDeclaration *)style;
@end

@interface WebView (WebViewEditingActions)
- (void)copy:(id)sender;
- (void)cut:(id)sender;
- (void)paste:(id)sender;
- (void)copyFont:(id)sender;
- (void)pasteFont:(id)sender;
- (void)delete:(id)sender;
- (void)pasteAsPlainText:(id)sender;
- (void)pasteAsRichText:(id)sender;
- (void)changeFont:(id)sender;
- (void)changeAttributes:(id)sender;
- (void)changeDocumentBackgroundColor:(id)sender;
- (void)changeColor:(id)sender;
- (void)alignCenter:(id)sender;
- (void)alignJustified:(id)sender;
- (void)alignLeft:(id)sender;
- (void)alignRight:(id)sender;
- (void)checkSpelling:(id)sender;
- (void)showGuessPanel:(id)sender;
- (void)performFindPanelAction:(id)sender;
- (void)startSpeaking:(id)sender;
- (void)stopSpeaking:(id)sender;
- (void)moveToBeginningOfSentence:(id)sender;
- (void)moveToBeginningOfSentenceAndModifySelection:(id)sender;
- (void)moveToEndOfSentence:(id)sender;
- (void)moveToEndOfSentenceAndModifySelection:(id)sender;
- (void)selectSentence:(id)sender;
@end
