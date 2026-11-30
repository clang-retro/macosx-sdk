/*
 * screensaver.m: make a subclass of ScreenSaverView and read the module
 * defaults, so that the program links against the stubs of the Screen
 * Saver and Exception Handling frameworks (Mac OS X 10.0 and later).
 */
#import <ScreenSaver/ScreenSaver.h>
#import <ExceptionHandling/ExceptionHandling.h>

/* A screen saver that draws one random point in each frame. */
@interface TestSaver : ScreenSaverView
@end

@implementation TestSaver
/* Draw a small rectangle at a random place. */
- (void)animateOneFrame
{
	NSRect r = SSCenteredRectInRect(NSMakeRect(0, 0, 4, 4), [self bounds]);
	r.origin = SSRandomPointForSizeWithinRect(r.size, [self bounds]);
	[[NSColor colorWithCalibratedWhite:SSRandomFloatBetween(0.0f, 1.0f) alpha:1.0f] set];
	NSRectFill(r);
	(void)SSRandomIntBetween(1, 6);
}
@end

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	TestSaver *saver = [[TestSaver alloc] initWithFrame:NSMakeRect(0, 0, 100, 100) isPreview:YES];
	ScreenSaverDefaults *defaults = [ScreenSaverDefaults defaultsForModuleWithName:@"org.example.test"];
	NSExceptionHandler *handler = [NSExceptionHandler defaultExceptionHandler];

	[saver setAnimationTimeInterval:1.0 / 30.0];
	(void)[defaults boolForKey:@"x"];
	[handler setExceptionHandlingMask:NSLogAndHandleEveryExceptionMask];
	if (NSUncaughtSystemExceptionException == nil)
		NSExceptionHandlerResume();
	[saver release];
	[pool release];
	return 0;
}
