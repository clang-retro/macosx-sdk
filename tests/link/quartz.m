/*
 * quartz.m: open a PDF document and make a Quartz Composer view, so
 * that the program links against the stubs of the Quartz framework
 * (PDF Kit and Quartz Composer, Mac OS X 10.4 and later; Image Kit and
 * Quartz Filters, 10.5 and later; the device views and Quick Look UI,
 * 10.6 and later).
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
	{
		/* Image Kit, Quartz Filters and the composition layer of 10.5. */
		IKImageBrowserView *browser = [[IKImageBrowserView alloc] initWithFrame:NSMakeRect(0, 0, 100, 100)];
		QCCompositionLayer *layer = [QCCompositionLayer compositionLayerWithFile:@"/tmp/none.qtz"];

		[browser setCellsStyleMask:IKCellsStyleTitled | IKCellsStyleShadowed];
		[browser reloadData];
		(void)[layer composition];
		(void)[[IKSlideshow sharedSlideshow] indexOfCurrentSlideshowItem];
		(void)[IKPictureTaker class];
		(void)[IKImageView class];
		(void)[IKFilterBrowserPanel class];
		(void)[[QuartzFilterManager filterManager] selectedFilter];
		(void)[QuartzFilter quartzFilterWithURL:[NSURL fileURLWithPath:@"/tmp/none.qfilter"]];
		(void)IKImageBrowserPathRepresentationType;
		(void)IKToolModeCrop;
		(void)IKSlideshowModeImages;
		(void)IKUISizeFlavor;
		(void)IKFilterBrowserShowPreview;
		(void)IKPictureTakerAllowsEditingKey;
		(void)kQuartzFilterManagerDidAddFilterNotification;
		(void)IKPictureTakerShowEmptyPictureKey;
		(void)IKPictureTakerShowAddressBookPicture;
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1070
		(void)[IKImagePicker imagePicker];
#endif
		[browser release];
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1060
	{
		/* The device views, the browser cells and Quick Look UI of 10.6. */
		(void)[IKCameraDeviceView class];
		(void)[IKDeviceBrowserView class];
		(void)[IKScannerDeviceView class];
		(void)[IKImageBrowserCell class];
		(void)IKImageBrowserCellSelectionLayer;
		(void)IKImageBrowserGroupHeaderLayer;
		(void)IKImageBrowserPDFPageRepresentationType;
		(void)IKPictureTakerRemainOpenAfterValidateKey;
		(void)IKSlideshowScreen;
		if ([QLPreviewPanel sharedPreviewPanelExists])
			[[QLPreviewPanel sharedPreviewPanel] reloadData];
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1070
	(void)[QLPreviewView class];
	(void)QCPlugInAttributeExamplesKey;
#endif
	[note release];
	[qcView release];
	[pdfView release];
	[doc release];
	[pool release];
	return 0;
}
