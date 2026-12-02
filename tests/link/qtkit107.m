/*
 * qtkit107.m: use the QTKit interfaces of Mac OS X 10.6 and 10.7 (the
 * new media types and movie attributes, and on 10.7 the metadata items
 * and the export sessions), so that the program links against the stubs
 * of QTKit.
 */
#import <QTKit/QTKit.h>

/* Read the new constants and, on 10.7, look up the export presets. */
int main(void)
{
	NSString *type = QTMediaTypeSubtitle;
	NSString *attribute = QTMovieOpenForPlaybackAttribute;

	(void)type;
	(void)attribute;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		QTExportOptions *options = [QTExportOptions exportOptionsWithIdentifier:QTExportOptionsAppleM4V720pHD];
		NSArray *items = [QTMetadataItem metadataItemsFromArray:[NSArray array]
		                                                withKey:QTMetadataCommonKeyTitle
		                                               keySpace:QTMetadataKeySpaceCommon];

		(void)options;
		(void)items;
	}
#endif
	return 0;
}
