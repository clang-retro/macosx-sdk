/*
 * ASKPluginObject.h: the principal class of an AppleScript Studio
 * plug-in (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AppleScript Studio documentation.
 */
#import <Foundation/Foundation.h>

@interface ASKPluginObject : NSObject
/* AppleScript Studio calls this method after it loads the plug-in. */
+ (void)pluginDidLoad:(NSBundle *)bundle;
@end
