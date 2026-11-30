/*
 * applescriptkit.m: make an AppleScript Studio plug-in class and call
 * ASKInitialize, so that the program links against the stubs of
 * AppleScriptKit (Mac OS X 10.3 and later).
 */
#import <AppleScriptKit/AppleScriptKit.h>

/* A plug-in that does nothing when it loads. */
@interface TestPlugin : ASKPluginObject
@end

@implementation TestPlugin
/* Do nothing. */
+ (void)pluginDidLoad:(NSBundle *)bundle
{
}
@end

/* Return 0 when the calls succeed or fail cleanly. */
int main(int argc, char **argv)
{
	(void)argv;
	if (argc > 99)
		ASKInitialize();
	return 0;
}
