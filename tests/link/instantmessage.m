/*
 * instantmessage.m: use IMService and IMAVManager of InstantMessage, so
 * that the program links against the stubs of Mac OS X 10.6 and later.
 * From 10.6, IMService and the IMPerson keys are in IMCore, which
 * InstantMessage re-exports. In 10.7, IMCore is a private framework.
 */
#import <InstantMessage/InstantMessage.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	IMService *service = [IMService serviceWithName:@"AIM"];

	(void)[service status];
	(void)[IMService myStatus];
	(void)IMPersonStatusChangedNotification;
	(void)IMServiceStatusChangedNotification;
	(void)[[IMAVManager sharedAVManager] state];
	[pool release];
	return 0;
}
