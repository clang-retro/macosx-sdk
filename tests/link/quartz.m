/*
 * quartz.m: open a PDF document and make a Quartz Composer view, so
 * that the program links against the stubs of the Quartz framework
 * (PDF Kit and Quartz Composer, Mac OS X 10.4 and later).
 */
#import <Quartz/Quartz.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	PDFDocument *doc = [[PDFDocument alloc] initWithURL:[NSURL fileURLWithPath:@"/tmp/none.pdf"]];
	PDFView *pdfView = [[PDFView alloc] initWithFrame:NSMakeRect(0, 0, 100, 100)];
	QCView *qcView = [[QCView alloc] initWithFrame:NSMakeRect(0, 0, 100, 100)];
	PDFAnnotationText *note = [[PDFAnnotationText alloc] initWithBounds:NSMakeRect(0, 0, 10, 10)];

	[pdfView setDocument:doc];
	[pdfView setDisplayMode:kPDFDisplaySinglePageContinuous];
	if ([doc pageCount] > 0) {
		PDFPage *page = [doc pageAtIndex:0];
		[page addAnnotation:note];
		(void)[page boundsForBox:kPDFDisplayBoxMediaBox];
	}
	(void)[doc findString:@"test" withOptions:NSCaseInsensitiveSearch];
	[qcView loadCompositionFromFile:@"/tmp/none.qtz"];
	(void)[qcView setValue:[NSNumber numberWithInt:1] forInputKey:@"x"];
	(void)QCPortTypeNumber;
	(void)PDFViewPageChangedNotification;
	(void)[QCRenderer class];
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	(void)[[QCCompositionRepository sharedCompositionRepository] allCompositions];
	(void)[PDFThumbnailView class];
	(void)QCPlugInPixelFormatARGB8;
	(void)PDFDocumentTitleAttribute;
#endif
	[note release];
	[qcView release];
	[pdfView release];
	[doc release];
	[pool release];
	return 0;
}
