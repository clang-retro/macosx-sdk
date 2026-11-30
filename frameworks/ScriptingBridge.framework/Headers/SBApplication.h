/*
 * SBApplication.h: a scriptable application (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Scripting Bridge documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreServices/CoreServices.h>
#import <ScriptingBridge/SBObject.h>
#include <unistd.h>

/* The delegate of an application gets the Apple events that fail. */
@protocol SBApplicationDelegate
- (id)eventDidFail:(const AppleEvent *)event withError:(NSError *)error;
@end

@interface SBApplication : SBObject <NSCoding>
{
@private
	id _reserved1;
	id _reserved2;
}
+ (id)applicationWithBundleIdentifier:(NSString *)ident;
+ (id)applicationWithURL:(NSURL *)url;
+ (id)applicationWithProcessIdentifier:(pid_t)pid;
- (id)initWithBundleIdentifier:(NSString *)ident;
- (id)initWithURL:(NSURL *)url;
- (id)initWithProcessIdentifier:(pid_t)pid;
/* Return the class of the scripting class with the given name. */
- (Class)classForScriptingClass:(NSString *)className;
- (BOOL)isRunning;
- (void)activate;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (LSLaunchFlags)launchFlags;
- (void)setLaunchFlags:(LSLaunchFlags)flags;
- (AESendMode)sendMode;
- (void)setSendMode:(AESendMode)mode;
- (long)timeout;
- (void)setTimeout:(long)timeout;
@end
