/*
 * prefpane.m: make a subclass of NSPreferencePane, so that the program
 * links against the stubs of PreferencePanes (Mac OS X 10.1 and later).
 * A real preference pane is a bundle that System Preferences loads.
 */
#import <PreferencePanes/PreferencePanes.h>

/* A pane that does nothing. */
@interface TestPane : NSPreferencePane
@end

@implementation TestPane
/* Accept each request to unselect the pane. */
- (NSPreferencePaneUnselectReply)shouldUnselect
{
	return NSUnselectNow;
}
@end

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	TestPane *pane = [[TestPane alloc] initWithBundle:[NSBundle mainBundle]];

	[[NSNotificationCenter defaultCenter] postNotificationName:NSPreferencePaneDoUnselectNotification object:pane];
	[pane release];
	[pool release];
	return 0;
}
