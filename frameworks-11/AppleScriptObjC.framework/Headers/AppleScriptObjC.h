/*
 * AppleScriptObjC.h: the umbrella header of AppleScriptObjC (Mac OS X
 * 10.6 and later). It loads the AppleScript classes of a bundle into
 * the Objective-C runtime.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AppleScriptObjC documentation.
 */
#import <Foundation/Foundation.h>

/* The method that loads the AppleScript classes of a bundle. */
@interface NSBundle (AppleScriptObjectiveCAdditions)
- (void)loadAppleScriptObjectiveCScripts;
@end
