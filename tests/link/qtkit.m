/*
 * qtkit.m: include the QTKit umbrella header and use QTMovie, the time
 * functions and the attribute constants (10.4 with QuickTime 7 and
 * later) and, for 10.5, the capture classes, so that the program links
 * against the stubs of the QTKit framework.
 */
#import <Cocoa/Cocoa.h>
#import <QTKit/QTKit.h>

/* Return 0 when the time functions give the expected results. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	QTTime one = QTMakeTime(600, 600);
	QTTimeRange range = QTMakeTimeRange(QTZeroTime, one);
	NSError *error = nil;
	QTMovie *movie = [QTMovie movieWithFile:@"/tmp/none.mov" error:&error];
	QTMovieView *view = [[QTMovieView alloc] initWithFrame:NSMakeRect(0, 0, 64, 48)];
	int status = 0;

	if (QTTimeCompare(QTTimeRangeEnd(range), one) != NSOrderedSame)
		status = 1;
	if (!QTTimeInTimeRange(QTZeroTime, range) || QTTimeIsIndefinite(one))
		status = 2;
	(void)QTStringFromTime(QTTimeIncrement(one, one));
	(void)QTOSTypeForString(QTStringForOSType('moov'));
	[view setMovie:movie];
	[view setControllerVisible:YES];
	[movie setAttribute:[NSNumber numberWithBool:YES] forKey:QTMovieLoopsAttribute];
	(void)[[movie tracksOfMediaType:QTMediaTypeVideo] count];
	(void)[QTDataReference dataReferenceWithReferenceToFile:@"/tmp/none.mov"];
	(void)[QTMovie movieFileTypes:QTIncludeCommonTypes];
	[[NSNotificationCenter defaultCenter] addObserver:view selector:@selector(play:)
	                                             name:QTMovieDidEndNotification object:movie];
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		QTCaptureSession *session = [[QTCaptureSession alloc] init];
		QTCaptureDevice *device = [QTCaptureDevice defaultInputDeviceWithMediaType:QTMediaTypeVideo];
		QTCaptureMovieFileOutput *output = [[QTCaptureMovieFileOutput alloc] init];

		if (device != nil && [device open:&error])
			[session addInput:[QTCaptureDeviceInput deviceInputWithDevice:device] error:&error];
		[session addOutput:output error:&error];
		(void)[QTMovieLayer layerWithMovie:movie];
		(void)QTKitErrorDomain;
		[output release];
		[session release];
	}
#endif
	[view release];
	[pool release];
	return status;
}
