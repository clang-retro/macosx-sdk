/*
 * NSWorkspace.h: the interface to the Finder and to the other
 * applications: open files and URLs, launch applications and get the
 * icons of files.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSDictionary, NSError, NSImage, NSNotificationCenter, NSNumber,
	NSString, NSURL, NSView;

/* The options of the launch methods (10.3 and later). */
enum {
	NSWorkspaceLaunchAndPrint = 0x00000002,
	NSWorkspaceLaunchInhibitingBackgroundOnly = 0x00000080,
	NSWorkspaceLaunchWithoutAddingToRecents = 0x00000100,
	NSWorkspaceLaunchWithoutActivation = 0x00000200,
	NSWorkspaceLaunchAsync = 0x00010000,
	NSWorkspaceLaunchAllowingClassicStartup = 0x00020000,
	NSWorkspaceLaunchPreferringClassic = 0x00040000,
	NSWorkspaceLaunchNewInstance = 0x00080000,
	NSWorkspaceLaunchAndHide = 0x00100000,
	NSWorkspaceLaunchAndHideOthers = 0x00200000,
	NSWorkspaceLaunchDefault = NSWorkspaceLaunchAsync | NSWorkspaceLaunchAllowingClassicStartup
};
typedef unsigned int NSWorkspaceLaunchOptions;

/* The options of -setIcon:forFile:options: (10.4 and later). */
enum {
	NSExcludeQuickDrawElementsIconCreationOption = 1 << 1,
	NSExclude10_4ElementsIconCreationOption = 1 << 2
};
typedef unsigned int NSWorkspaceIconCreationOptions;

/* The workspace of the user. */
@interface NSWorkspace : NSObject {
@private
	void *_retro_NSWorkspace_reserved[4];
}
+ (NSWorkspace *)sharedWorkspace;
- (NSNotificationCenter *)notificationCenter;
- (BOOL)openFile:(NSString *)fullPath;
- (BOOL)openFile:(NSString *)fullPath withApplication:(NSString *)appName;
- (BOOL)openFile:(NSString *)fullPath withApplication:(NSString *)appName andDeactivate:(BOOL)flag;
- (BOOL)openTempFile:(NSString *)fullPath;
- (BOOL)openFile:(NSString *)fullPath fromImage:(NSImage *)anImage at:(NSPoint)point inView:(NSView *)aView;
- (BOOL)openURL:(NSURL *)url;
- (BOOL)launchApplication:(NSString *)appName;
- (BOOL)launchApplication:(NSString *)appName showIcon:(BOOL)showIcon autolaunch:(BOOL)autolaunch;
- (NSString *)fullPathForApplication:(NSString *)appName;
- (BOOL)selectFile:(NSString *)fullPath inFileViewerRootedAtPath:(NSString *)rootFullPath;
- (void)findApplications;
- (void)noteFileSystemChanged;
- (void)noteFileSystemChanged:(NSString *)path;
- (BOOL)fileSystemChanged;
- (void)noteUserDefaultsChanged;
- (BOOL)userDefaultsChanged;
- (BOOL)getInfoForFile:(NSString *)fullPath application:(NSString **)appName type:(NSString **)type;
- (BOOL)isFilePackageAtPath:(NSString *)fullPath;
- (NSImage *)iconForFile:(NSString *)fullPath;
- (NSImage *)iconForFiles:(NSArray *)fullPaths;
- (NSImage *)iconForFileType:(NSString *)fileType;
- (BOOL)setIcon:(NSImage *)image forFile:(NSString *)fullPath options:(NSWorkspaceIconCreationOptions)options AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)getFileSystemInfoForPath:(NSString *)fullPath isRemovable:(BOOL *)removableFlag isWritable:(BOOL *)writableFlag isUnmountable:(BOOL *)unmountableFlag description:(NSString **)description type:(NSString **)fileSystemType;
- (BOOL)performFileOperation:(NSString *)operation source:(NSString *)source destination:(NSString *)destination files:(NSArray *)files tag:(int *)tag;
- (BOOL)unmountAndEjectDeviceAtPath:(NSString *)path;
- (int)extendPowerOffBy:(int)requested;
- (void)slideImage:(NSImage *)image from:(NSPoint)fromPoint to:(NSPoint)toPoint;
- (void)hideOtherApplications;
- (NSArray *)mountedLocalVolumePaths;
- (NSArray *)mountedRemovableMedia;
- (NSArray *)mountNewRemovableMedia;
- (void)checkForRemovableMedia;
- (NSArray *)launchedApplications;
- (NSDictionary *)activeApplication;
- (NSString *)absolutePathForAppBundleWithIdentifier:(NSString *)bundleIdentifier AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)launchAppWithBundleIdentifier:(NSString *)bundleIdentifier options:(NSWorkspaceLaunchOptions)options additionalEventParamDescriptor:(id)descriptor launchIdentifier:(NSNumber **)identifier AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)openURLs:(NSArray *)urls withAppBundleIdentifier:(NSString *)bundleIdentifier options:(NSWorkspaceLaunchOptions)options additionalEventParamDescriptor:(id)descriptor launchIdentifiers:(NSArray **)identifiers AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)typeOfFile:(NSString *)absoluteFilePath error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)localizedDescriptionForType:(NSString *)typeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)preferredFilenameExtensionForType:(NSString *)typeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)filenameExtension:(NSString *)filenameExtension isValidForType:(NSString *)typeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)type:(NSString *)firstTypeName conformsToType:(NSString *)secondTypeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* The notifications of the workspace notification center. */
APPKIT_EXTERN NSString *NSWorkspaceDidLaunchApplicationNotification;
APPKIT_EXTERN NSString *NSWorkspaceDidMountNotification;
APPKIT_EXTERN NSString *NSWorkspaceDidPerformFileOperationNotification;
APPKIT_EXTERN NSString *NSWorkspaceDidTerminateApplicationNotification;
APPKIT_EXTERN NSString *NSWorkspaceDidUnmountNotification;
APPKIT_EXTERN NSString *NSWorkspaceWillLaunchApplicationNotification;
APPKIT_EXTERN NSString *NSWorkspaceWillPowerOffNotification;
APPKIT_EXTERN NSString *NSWorkspaceWillUnmountNotification;
APPKIT_EXTERN NSString *NSWorkspaceDidWakeNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSWorkspaceWillSleepNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSWorkspaceSessionDidBecomeActiveNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSWorkspaceSessionDidResignActiveNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The file operations of -performFileOperation:. */
APPKIT_EXTERN NSString *NSWorkspaceMoveOperation;
APPKIT_EXTERN NSString *NSWorkspaceCopyOperation;
APPKIT_EXTERN NSString *NSWorkspaceLinkOperation;
APPKIT_EXTERN NSString *NSWorkspaceCompressOperation;
APPKIT_EXTERN NSString *NSWorkspaceDecompressOperation;
APPKIT_EXTERN NSString *NSWorkspaceEncryptOperation;
APPKIT_EXTERN NSString *NSWorkspaceDecryptOperation;
APPKIT_EXTERN NSString *NSWorkspaceDestroyOperation;
APPKIT_EXTERN NSString *NSWorkspaceRecycleOperation;
APPKIT_EXTERN NSString *NSWorkspaceDuplicateOperation;

/* The file types of -getInfoForFile:application:type:. */
APPKIT_EXTERN NSString *NSPlainFileType;
APPKIT_EXTERN NSString *NSDirectoryFileType;
APPKIT_EXTERN NSString *NSApplicationFileType;
APPKIT_EXTERN NSString *NSFilesystemFileType;
APPKIT_EXTERN NSString *NSShellCommandFileType;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The notifications of the workspace notification center (10.6). */
APPKIT_EXTERN NSString *const NSWorkspaceDidActivateApplicationNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceDidDeactivateApplicationNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceDidHideApplicationNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceDidUnhideApplicationNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceDidRenameVolumeNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceDidChangeFileLabelsNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceActiveSpaceDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceScreensDidSleepNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceScreensDidWakeNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The keys of the userInfo of the workspace notifications (10.6). */
APPKIT_EXTERN NSString *const NSWorkspaceApplicationKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceVolumeLocalizedNameKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceVolumeURLKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceVolumeOldLocalizedNameKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceVolumeOldURLKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The keys of the options of the desktop image methods (10.6). */
APPKIT_EXTERN NSString *const NSWorkspaceDesktopImageScalingKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceDesktopImageAllowClippingKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceDesktopImageFillColorKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The keys of the configuration of the launch methods (10.6). */
APPKIT_EXTERN NSString *const NSWorkspaceLaunchConfigurationAppleEvent AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceLaunchConfigurationArguments AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceLaunchConfigurationEnvironment AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWorkspaceLaunchConfigurationArchitecture AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
