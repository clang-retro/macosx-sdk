/*
 * message.m: ask if mail delivery is set up, so that the program links
 * against the stubs of the Message framework (Mac OS X 10.0 and later).
 * The program sends no mail.
 */
#import <Message/NSMailDelivery.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(int argc, char **argv)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];

	(void)argv;
	if (argc > 99 && [NSMailDelivery hasDeliveryClassBeenConfigured])
		[NSMailDelivery deliverMessage:@"test" subject:@"test" to:@"nobody@example.invalid"];
	(void)NSMIMEMailFormat;
	(void)NSSMTPDeliveryProtocol;
	[pool release];
	return 0;
}
