/*
 * installer.m: a pane of an Installer plug-in that reads the target and
 * the choices of the installation, so that the program links against
 * the stubs of the InstallerPlugins framework (Mac OS X 10.4 and later).
 */
#import <InstallerPlugins/InstallerPlugins.h>

/* A pane that lets the user continue when the target is known. */
@interface TestPane : InstallerPane
@end

@implementation TestPane
/* Return the title of the pane. */
- (NSString *)title
{
	return @"Test";
}

/* Enable the Continue button when the installation has a target. */
- (void)didEnterPane:(InstallerSectionDirection)dir
{
	InstallerState *state = [[self section] installerState];
	NSDictionary *choice = [state choiceDictionaryForIdentifier:@"test"];

	[self setNextEnabled:[state targetVolumePath] != nil &&
	    [choice objectForKey:InstallerState_Choice_Installed] != nil];
	(void)dir;
}
@end

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];

	(void)[TestPane class];
	(void)[InstallerSection class];
	(void)InstallerState_Choice_Identifier;
	(void)InstallerState_Choice_CustomLocation;
	[pool release];
	return 0;
}
