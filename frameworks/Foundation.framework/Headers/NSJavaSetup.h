/*
 * NSJavaSetup.h: the Java bridge of Cocoa (deprecated).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSArray, NSBundle, NSDictionary, NSString;

/* The keys of the dictionary that NSJavaSetup takes. */
FOUNDATION_EXPORT NSString * const NSJavaClasses;
FOUNDATION_EXPORT NSString * const NSJavaRoot;
FOUNDATION_EXPORT NSString * const NSJavaPath;
FOUNDATION_EXPORT NSString * const NSJavaUserPath;
FOUNDATION_EXPORT NSString * const NSJavaLibraryPath;
FOUNDATION_EXPORT NSString * const NSJavaOwnVirtualMachine;
FOUNDATION_EXPORT NSString * const NSJavaPathSeparator;

/* The notifications of the start of the Java virtual machine. */
FOUNDATION_EXPORT NSString * const NSJavaWillSetupVirtualMachineNotification;
FOUNDATION_EXPORT NSString * const NSJavaDidSetupVirtualMachineNotification;
FOUNDATION_EXPORT NSString * const NSJavaWillCreateVirtualMachineNotification;
FOUNDATION_EXPORT NSString * const NSJavaDidCreateVirtualMachineNotification;

/* Start and find the Java virtual machine, and load Java classes. */
FOUNDATION_EXPORT BOOL NSJavaNeedsVirtualMachine(NSDictionary *plist);
FOUNDATION_EXPORT BOOL NSJavaProvidesClasses(NSDictionary *plist);
FOUNDATION_EXPORT BOOL NSJavaNeedsToLoadClasses(NSDictionary *plist);
FOUNDATION_EXPORT id NSJavaSetup(NSDictionary *plist);
FOUNDATION_EXPORT id NSJavaSetupVirtualMachine(void);
FOUNDATION_EXPORT id NSJavaObjectNamedInPath(NSString *name, NSArray *path);
FOUNDATION_EXPORT NSArray *NSJavaClassesFromPath(NSArray *path, NSArray *wanted, BOOL usesyscl, id *vm);
FOUNDATION_EXPORT NSArray *NSJavaClassesForBundle(NSBundle *bundle, BOOL usesyscl, id *vm);
FOUNDATION_EXPORT id NSJavaBundleSetup(NSBundle *bundle, NSDictionary *plist);
FOUNDATION_EXPORT void NSJavaBundleCleanup(NSBundle *bundle, NSDictionary *plist);
