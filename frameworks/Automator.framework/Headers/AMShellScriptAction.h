/*
 * AMShellScriptAction.h: an action that runs a shell script (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Automator documentation.
 */
#import <Automator/AMBundleAction.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@interface AMShellScriptAction : AMBundleAction
{
@private
	BOOL _remapLineEndings;
	id _shellReserved;
	id _shellReserved2;
	id _shellReserved3;
	id _shellReserved4;
}
- (NSString *)scriptPath;
- (NSString *)inputFieldSeparator;
- (NSString *)outputFieldSeparator;
- (BOOL)remapLineEndings;
@end
#endif
