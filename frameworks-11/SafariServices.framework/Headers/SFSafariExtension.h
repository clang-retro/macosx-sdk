/*
 * SFSafariExtension.h: the Safari app extension classes: the
 * application, windows, tabs, pages, the toolbar item and the handler
 * protocol (macOS 10.12 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Safari Services documentation.
 */
#import <SafariServices/SFFoundation.h>

@class SFSafariWindow, SFSafariTab, SFSafariPage, SFSafariToolbarItem;

/* The properties of a web page. */
@interface SFSafariPageProperties : NSObject
@property (readonly) NSURL *url;
@property (readonly) NSString *title;
@property (readonly, getter=isUsingPrivateBrowsing) BOOL usingPrivateBrowsing;
@property (readonly, getter=isActive) BOOL active;
@end

/* A web page in a tab. */
@interface SFSafariPage : NSObject <NSSecureCoding, NSCopying>
- (void)dispatchMessageToScriptWithName:(NSString *)messageName userInfo:(NSDictionary *)userInfo;
- (void)reload;
- (void)getPagePropertiesWithCompletionHandler:(void (^)(SFSafariPageProperties *properties))completionHandler;
- (void)getContainingTabWithCompletionHandler:(void (^)(SFSafariTab *tab))completionHandler;
- (void)getScreenshotOfVisibleAreaWithCompletionHandler:(void (^)(NSImage *image))completionHandler;
@end

/* A tab in a Safari window. */
@interface SFSafariTab : NSObject <NSSecureCoding, NSCopying>
- (void)getActivePageWithCompletionHandler:(void (^)(SFSafariPage *activePage))completionHandler;
- (void)getPagesWithCompletionHandler:(void (^)(NSArray *pages))completionHandler;
- (void)getContainingWindowWithCompletionHandler:(void (^)(SFSafariWindow *window))completionHandler;
- (void)activateWithCompletionHandler:(void (^)(void))completionHandler;
- (void)navigateToURL:(NSURL *)url;
- (void)close;
@end

/* A Safari window. */
@interface SFSafariWindow : NSObject <NSSecureCoding, NSCopying>
- (void)getActiveTabWithCompletionHandler:(void (^)(SFSafariTab *activeTab))completionHandler;
- (void)getAllTabsWithCompletionHandler:(void (^)(NSArray *tabs))completionHandler;
- (void)openTabWithURL:(NSURL *)url makeActiveIfPossible:(BOOL)activateTab
		completionHandler:(void (^)(SFSafariTab *tab))completionHandler;
- (void)getToolbarItemWithCompletionHandler:(void (^)(SFSafariToolbarItem *toolbarItem))completionHandler;
- (void)close;
@end

/* The toolbar item of an extension in one window. */
@interface SFSafariToolbarItem : NSObject <NSSecureCoding, NSCopying>
- (void)setEnabled:(BOOL)enabled withBadgeText:(NSString *)badgeText;
- (void)setEnabled:(BOOL)enabled;
- (void)setBadgeText:(NSString *)badgeText;
- (void)setImage:(NSImage *)image;
- (void)setLabel:(NSString *)label;
- (void)showPopover;
@end

/* The Safari application. */
@interface SFSafariApplication : NSObject
+ (void)getActiveWindowWithCompletionHandler:(void (^)(SFSafariWindow *activeWindow))completionHandler;
+ (void)getAllWindowsWithCompletionHandler:(void (^)(NSArray *windows))completionHandler;
+ (void)openWindowWithURL:(NSURL *)url completionHandler:(void (^)(SFSafariWindow *window))completionHandler;
+ (void)setToolbarItemsNeedUpdate;
+ (void)showPreferencesForExtensionWithIdentifier:(NSString *)identifier
		completionHandler:(void (^)(NSError *error))completionHandler;
+ (void)dispatchMessageWithName:(NSString *)messageName
		toExtensionWithIdentifier:(NSString *)identifier userInfo:(NSDictionary *)userInfo
		completionHandler:(void (^)(NSError *error))completionHandler;
@end

/* The view controller of the popover of an extension. */
@interface SFSafariExtensionViewController : NSViewController
- (void)dismissPopover;
@end

/* The methods that Safari calls on the principal class of an extension. */
@protocol SFSafariExtensionHandling <NSObject>
@optional
- (void)messageReceivedWithName:(NSString *)messageName fromPage:(SFSafariPage *)page
		userInfo:(NSDictionary *)userInfo;
- (void)messageReceivedFromContainingAppWithName:(NSString *)messageName userInfo:(NSDictionary *)userInfo;
- (void)toolbarItemClickedInWindow:(SFSafariWindow *)window;
- (void)validateToolbarItemInWindow:(SFSafariWindow *)window
		validationHandler:(void (^)(BOOL enabled, NSString *badgeText))validationHandler;
- (void)contextMenuItemSelectedWithCommand:(NSString *)command inPage:(SFSafariPage *)page
		userInfo:(NSDictionary *)userInfo;
- (void)validateContextMenuItemWithCommand:(NSString *)command inPage:(SFSafariPage *)page
		userInfo:(NSDictionary *)userInfo
		validationHandler:(void (^)(BOOL shouldHide, NSString *text))validationHandler;
- (void)popoverWillShowInWindow:(SFSafariWindow *)window;
- (void)popoverDidCloseInWindow:(SFSafariWindow *)window;
- (SFSafariExtensionViewController *)popoverViewController;
- (void)page:(SFSafariPage *)page willNavigateToURL:(NSURL *)url;
@end

/* The default principal class of a Safari app extension. */
@interface SFSafariExtensionHandler : NSObject <NSExtensionRequestHandling, SFSafariExtensionHandling>
@end

/* The state of a Safari app extension. */
@interface SFSafariExtensionState : NSObject
@property (readonly, getter=isEnabled) BOOL enabled;
@end

/* The object that gets the state of a Safari app extension. */
@interface SFSafariExtensionManager : NSObject
+ (void)getStateOfSafariExtensionWithIdentifier:(NSString *)identifier
		completionHandler:(void (^)(SFSafariExtensionState *state, NSError *error))completionHandler;
@end
