/*
 * AppleScriptKit.h: the umbrella header of AppleScriptKit, the
 * framework of AppleScript Studio (Mac OS X 10.2 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AppleScript Studio documentation.
 */
#import <Foundation/Foundation.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Set up AppleScriptKit. The main function of an AppleScript Studio
   application calls it before NSApplicationMain. */
extern void ASKInitialize(void);
#ifdef __cplusplus
}
#endif

#import <AppleScriptKit/ASKPluginObject.h>
