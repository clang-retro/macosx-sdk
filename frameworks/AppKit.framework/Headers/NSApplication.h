/*
 * NSApplication.h: the application object, its event loop and its
 * delegate.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <AppKit/NSResponder.h>
#import <Foundation/NSDate.h>

@class NSArray, NSDictionary, NSDockTile, NSError, NSException, NSEvent, NSGraphicsContext, NSImage, NSMenu,
	NSPasteboard, NSWindow, NSNotification, NSString;

/* The version of the Application Kit that the program runs with. */
APPKIT_EXTERN const double NSAppKitVersionNumber;
#define NSAppKitVersionNumber10_0 577
#define NSAppKitVersionNumber10_1 620
#define NSAppKitVersionNumber10_2 663
#define NSAppKitVersionNumber10_2_3 663.6
#define NSAppKitVersionNumber10_3 743
#define NSAppKitVersionNumber10_3_2 743.14
#define NSAppKitVersionNumber10_3_3 743.2
#define NSAppKitVersionNumber10_3_5 743.24
#define NSAppKitVersionNumber10_3_7 743.33
#define NSAppKitVersionNumber10_3_9 743.36
#define NSAppKitVersionNumber10_4 824
#define NSAppKitVersionNumber10_4_1 824.1
#define NSAppKitVersionNumber10_4_3 824.23
#define NSAppKitVersionNumber10_4_4 824.33
#define NSAppKitVersionNumber10_4_7 824.41

/* The run loop modes of modal windows and of event tracking. */
APPKIT_EXTERN NSString *NSModalPanelRunLoopMode;
APPKIT_EXTERN NSString *NSEventTrackingRunLoopMode;

/* The return codes of a modal session. */
enum {
	NSRunStoppedResponse = (-1000),
	NSRunAbortedResponse = (-1001),
	NSRunContinuesResponse = (-1002)
};

/* The state of a modal session. */
typedef struct _NSModalSession *NSModalSession;

/* The answers of -application:printFiles:withSettings:showPrintPanels:
   (10.4 and later). */
typedef enum NSApplicationPrintReply {
	NSPrintingCancelled = 0,
	NSPrintingSuccess = 1,
	NSPrintingFailure = 3,
	NSPrintingReplyLater = 2
} NSApplicationPrintReply;

/* The answers of -application:openFiles: (10.3 and later). */
typedef enum NSApplicationDelegateReply {
	NSApplicationDelegateReplySuccess = 0,
	NSApplicationDelegateReplyCancel = 1,
	NSApplicationDelegateReplyFailure = 2
} NSApplicationDelegateReply;

/* The application object, as NSApp. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
/* The shared application object. From 10.10 its type is NSApplication,
   thus the dot syntax works on it. */
@class NSApplication;
APPKIT_EXTERN NSApplication *NSApp;
#else
APPKIT_EXTERN id NSApp;
#endif

/* The answers of -applicationShouldTerminate:. */
typedef enum NSApplicationTerminateReply {
	NSTerminateCancel = 0,
	NSTerminateNow = 1,
	NSTerminateLater = 2
} NSApplicationTerminateReply;

/* The kinds of -requestUserAttention:. */
typedef enum {
	NSCriticalRequest = 0,
	NSInformationalRequest = 10
} NSRequestUserAttentionType;

/* The application. A program has one: +sharedApplication. */
@interface NSApplication : NSResponder {
@private
	void *_retro_NSApplication_reserved[17];
}
+ (NSApplication *)sharedApplication;
- (void)setDelegate:(id)anObject;
- (id)delegate;
- (void)hide:(id)sender;
- (void)unhide:(id)sender;
- (void)unhideWithoutActivation;
- (NSWindow *)windowWithWindowNumber:(int)windowNum;
- (NSWindow *)mainWindow;
- (NSWindow *)keyWindow;
- (BOOL)isActive;
- (BOOL)isHidden;
- (BOOL)isRunning;
- (void)deactivate;
- (void)activateIgnoringOtherApps:(BOOL)flag;
- (void)hideOtherApplications:(id)sender;
- (void)unhideAllApplications:(id)sender;
- (void)finishLaunching;
- (void)run;
- (int)runModalForWindow:(NSWindow *)theWindow;
- (void)stop:(id)sender;
- (void)stopModal;
- (void)stopModalWithCode:(int)returnCode;
- (void)abortModal;
- (NSWindow *)modalWindow;
- (NSModalSession)beginModalSessionForWindow:(NSWindow *)theWindow;
- (int)runModalSession:(NSModalSession)session;
- (void)endModalSession:(NSModalSession)session;
- (void)beginSheet:(NSWindow *)sheet modalForWindow:(NSWindow *)docWindow modalDelegate:(id)modalDelegate didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (void)endSheet:(NSWindow *)sheet;
- (void)endSheet:(NSWindow *)sheet returnCode:(int)returnCode;
- (NSGraphicsContext *)context;
- (void)reportException:(NSException *)theException;
- (BOOL)tryToPerform:(SEL)anAction with:(id)anObject;
- (void)arrangeInFront:(id)sender;
- (void)miniaturizeAll:(id)sender;
- (void)setServicesMenu:(NSMenu *)aMenu;
- (NSMenu *)servicesMenu;
- (void)registerServicesMenuSendTypes:(NSArray *)sendTypes returnTypes:(NSArray *)returnTypes;
- (void)setServicesProvider:(id)provider;
- (id)servicesProvider;
- (void)orderFrontColorPanel:(id)sender;
- (void)orderFrontCharacterPalette:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)orderFrontStandardAboutPanelWithOptions:(NSDictionary *)optionsDictionary;
- (void)showHelp:(id)sender;
- (void)activateContextHelpMode:(id)sender;
- (void)replyToOpenOrPrint:(NSApplicationDelegateReply)reply AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)addWindowsItem:(NSWindow *)win title:(NSString *)aString filename:(BOOL)isFilename;
- (void)removeWindowsItem:(NSWindow *)win;
- (void)updateWindowsItem:(NSWindow *)win;
- (void)changeWindowsItem:(NSWindow *)win title:(NSString *)aString filename:(BOOL)isFilename;
- (NSWindow *)makeWindowsPerform:(SEL)aSelector inOrder:(BOOL)flag;
- (void)presentError:(NSError *)error modalForWindow:(NSWindow *)window delegate:(id)delegate didPresentSelector:(SEL)didPresentSelector contextInfo:(void *)contextInfo AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)presentError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSError *)willPresentError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSDockTile *)dockTile AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (int)requestUserAttention:(NSRequestUserAttentionType)requestType;
- (void)cancelUserAttentionRequest:(int)request;
- (NSEvent *)nextEventMatchingMask:(unsigned int)mask untilDate:(NSDate *)expiration inMode:(NSString *)mode
			 dequeue:(BOOL)deqFlag;
- (void)discardEventsMatchingMask:(unsigned int)mask beforeEvent:(NSEvent *)lastEvent;
- (void)postEvent:(NSEvent *)event atStart:(BOOL)flag;
- (NSEvent *)currentEvent;
- (void)sendEvent:(NSEvent *)theEvent;
- (void)preventWindowOrdering;
- (NSArray *)windows;
- (void)setWindowsNeedUpdate:(BOOL)needUpdate;
- (void)updateWindows;
- (void)setMainMenu:(NSMenu *)aMenu;
- (NSMenu *)mainMenu;
- (void)setApplicationIconImage:(NSImage *)image;
- (NSImage *)applicationIconImage;
- (BOOL)sendAction:(SEL)theAction to:(id)theTarget from:(id)sender;
- (id)targetForAction:(SEL)theAction;
- (void)terminate:(id)sender;
- (void)replyToApplicationShouldTerminate:(BOOL)shouldTerminate;
- (void)orderFrontStandardAboutPanel:(id)sender;
- (NSArray *)orderedWindows;
- (void)setWindowsMenu:(NSMenu *)aMenu;
- (NSMenu *)windowsMenu;
@end

/* The messages that the application sends to its delegate. */
@interface NSObject (NSApplicationDelegate)
- (NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication *)sender;
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender;
- (BOOL)application:(NSApplication *)sender openFile:(NSString *)filename;
- (void)applicationWillFinishLaunching:(NSNotification *)notification;
- (void)applicationDidFinishLaunching:(NSNotification *)notification;
- (void)applicationDidBecomeActive:(NSNotification *)notification;
- (void)applicationDidResignActive:(NSNotification *)notification;
- (void)applicationWillTerminate:(NSNotification *)notification;
- (void)application:(NSApplication *)sender openFiles:(NSArray *)filenames AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)application:(NSApplication *)sender openTempFile:(NSString *)filename;
- (BOOL)applicationShouldOpenUntitledFile:(NSApplication *)sender;
- (BOOL)applicationOpenUntitledFile:(NSApplication *)sender;
- (BOOL)application:(id)sender openFileWithoutUI:(NSString *)filename;
- (BOOL)application:(NSApplication *)sender printFile:(NSString *)filename;
- (NSApplicationPrintReply)application:(NSApplication *)application printFiles:(NSArray *)fileNames withSettings:(NSDictionary *)printSettings showPrintPanels:(BOOL)showPrintPanels AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)applicationShouldHandleReopen:(NSApplication *)sender hasVisibleWindows:(BOOL)flag;
- (NSMenu *)applicationDockMenu:(NSApplication *)sender;
- (NSError *)application:(NSApplication *)application willPresentError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)applicationWillHide:(NSNotification *)notification;
- (void)applicationDidHide:(NSNotification *)notification;
- (void)applicationWillUnhide:(NSNotification *)notification;
- (void)applicationDidUnhide:(NSNotification *)notification;
- (void)applicationWillBecomeActive:(NSNotification *)notification;
- (void)applicationWillResignActive:(NSNotification *)notification;
- (void)applicationWillUpdate:(NSNotification *)notification;
- (void)applicationDidUpdate:(NSNotification *)notification;
- (void)applicationDidChangeScreenParameters:(NSNotification *)notification;
@end

/* The methods of a services provider and of a responder that gives
   data to a service. */
@interface NSObject (NSServicesRequests)
- (BOOL)writeSelectionToPasteboard:(NSPasteboard *)pboard types:(NSArray *)types;
- (BOOL)readSelectionFromPasteboard:(NSPasteboard *)pboard;
@end

APPKIT_EXTERN NSString *NSApplicationDidBecomeActiveNotification;
APPKIT_EXTERN NSString *NSApplicationDidResignActiveNotification;
APPKIT_EXTERN NSString *NSApplicationDidFinishLaunchingNotification;
APPKIT_EXTERN NSString *NSApplicationWillTerminateNotification;
APPKIT_EXTERN NSString *NSApplicationDidHideNotification;
APPKIT_EXTERN NSString *NSApplicationDidUnhideNotification;
APPKIT_EXTERN NSString *NSApplicationDidUpdateNotification;
APPKIT_EXTERN NSString *NSApplicationWillBecomeActiveNotification;
APPKIT_EXTERN NSString *NSApplicationWillHideNotification;
APPKIT_EXTERN NSString *NSApplicationWillFinishLaunchingNotification;
APPKIT_EXTERN NSString *NSApplicationWillResignActiveNotification;
APPKIT_EXTERN NSString *NSApplicationWillUnhideNotification;
APPKIT_EXTERN NSString *NSApplicationWillUpdateNotification;
APPKIT_EXTERN NSString *NSApplicationDidChangeScreenParametersNotification;

APPKIT_EXTERN int NSApplicationMain(int argc, const char *argv[]);

/* The service functions. */
APPKIT_EXTERN BOOL NSPerformService(NSString *itemName, NSPasteboard *pboard);
APPKIT_EXTERN void NSUpdateDynamicServices(void);
APPKIT_EXTERN void NSRegisterServicesProvider(id provider, NSString *name);
APPKIT_EXTERN void NSUnregisterServicesProvider(NSString *name);
APPKIT_EXTERN BOOL NSShowsServicesMenuItem(NSString *itemName);
APPKIT_EXTERN int NSSetShowsServicesMenuItem(NSString *itemName, BOOL enabled);

/* Start Cocoa in a Carbon application (10.2). Return YES on success. */
APPKIT_EXTERN BOOL NSApplicationLoad(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Posted when the application finished restoring its windows (10.7). */
APPKIT_EXTERN NSString *const NSApplicationDidFinishRestoringWindowsNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The keys of the userInfo of NSApplicationDidFinishLaunchingNotification (10.7). */
APPKIT_EXTERN NSString *const NSApplicationLaunchIsDefaultLaunchKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSApplicationLaunchRemoteNotificationKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* The user notification that launched the application (10.8 and later). */
APPKIT_EXTERN NSString *const NSApplicationLaunchUserNotificationKey AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101400
#import <AppKit/NSAppearance.h>

/* The application has an appearance (10.14 and later). Set it to
   NSAppearanceNameAqua or NSAppearanceNameDarkAqua, or to nil for the
   setting of the user. */
@interface NSApplication (NSAppearanceCustomization) <NSAppearanceCustomization>
@end
#endif
