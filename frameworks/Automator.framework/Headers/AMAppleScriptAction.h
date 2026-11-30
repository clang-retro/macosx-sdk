/*
 * AMAppleScriptAction.h: an action that runs an AppleScript (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Automator documentation.
 */
#import <Automator/AMBundleAction.h>

@class OSAScript;

@interface AMAppleScriptAction : AMBundleAction
{
@private
	OSAScript *_script;
	id _scriptReserved;
	id _scriptReserved2;
	id _scriptReserved3;
	id _scriptReserved4;
}
- (OSAScript *)script;
- (void)setScript:(OSAScript *)newScript;
@end
