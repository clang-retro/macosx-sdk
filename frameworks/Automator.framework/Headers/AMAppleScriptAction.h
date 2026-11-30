/*
 * AMAppleScriptAction.h: an action that runs an AppleScript (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Automator documentation.
 */
#import <Automator/AMBundleAction.h>

@class OSAScript;

@interface AMAppleScriptAction : AMBundleAction
{
	void *_retro_AMAppleScriptAction_reserved[1];
}
- (OSAScript *)script;
- (void)setScript:(OSAScript *)newScript;
@end
