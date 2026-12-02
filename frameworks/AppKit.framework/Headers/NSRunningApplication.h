/*
 * NSRunningApplication.h: a running application, its state and its
 * activation (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSWorkspace.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#include <sys/types.h>

@class NSArray, NSDate, NSImage, NSString, NSURL;

/* The options of -activateWithOptions:. */
enum {
	NSApplicationActivateAllWindows = 1 << 0,
	NSApplicationActivateIgnoringOtherApps = 1 << 1
};
typedef NSUInteger NSApplicationActivationOptions;

/* The kinds of user interface that an application can have. */
enum {
	NSApplicationActivationPolicyRegular,
	NSApplicationActivationPolicyAccessory,
	NSApplicationActivationPolicyProhibited
};
typedef NSInteger NSApplicationActivationPolicy;

/* One running application. The properties obey key-value observing. */
@interface NSRunningApplication : NSObject {
@private
	void *_retro_NSRunningApplication_reserved[12];
}
/* Return YES when the application terminated. */
- (BOOL)isTerminated;
/* Return YES when the application finished its launch. */
- (BOOL)isFinishedLaunching;
/* Return YES when the application is hidden. */
- (BOOL)isHidden;
/* Return YES when the application is the frontmost application. */
- (BOOL)isActive;
/* Return the activation policy of the application. */
- (NSApplicationActivationPolicy)activationPolicy;
/* Return the localized name of the application. */
- (NSString *)localizedName;
/* Return the bundle identifier, or nil. */
- (NSString *)bundleIdentifier;
/* Return the URL of the bundle, or nil. */
- (NSURL *)bundleURL;
/* Return the URL of the executable, or nil. */
- (NSURL *)executableURL;
/* Return the process identifier. */
- (pid_t)processIdentifier;
/* Return the date of the launch, or nil. */
- (NSDate *)launchDate;
/* Return the icon of the application. */
- (NSImage *)icon;
/* Return the Mach-O architecture of the executable. */
- (NSInteger)executableArchitecture;
/* Hide or unhide the application. Return NO when the request fails. */
- (BOOL)hide;
- (BOOL)unhide;
/* Make the application active. Return NO when the request fails. */
- (BOOL)activateWithOptions:(NSApplicationActivationOptions)options;
/* Ask the application to terminate. Return NO when the request fails. */
- (BOOL)terminate;
/* Terminate the application at once. Return NO when the request fails. */
- (BOOL)forceTerminate;
/* Return the running applications with BUNDLEIDENTIFIER. */
+ (NSArray *)runningApplicationsWithBundleIdentifier:(NSString *)bundleIdentifier;
/* Return the running application with process identifier PID, or nil. */
+ (id)runningApplicationWithProcessIdentifier:(pid_t)pid;
/* Return the application of the calling process. */
+ (NSRunningApplication *)currentApplication;
@end

/* The running applications of the workspace (10.6). */
@interface NSWorkspace (NSWorkspaceRunningApplications)
/* Return the running applications of the user. */
- (NSArray *)runningApplications;
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The applications that end their processes themselves (10.7). */
@interface NSRunningApplication (NSRunningApplicationTermination)
/* Terminate the applications that set automatic termination and that
   are not in use. */
+ (void)terminateAutomaticallyTerminableApplications;
@end
#endif
