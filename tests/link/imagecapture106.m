/*
 * imagecapture106.m: use Image Capture Core (Mac OS X 10.6 and 10.7),
 * so that the program links against its stub.
 */
#import <ImageCaptureCore/ImageCaptureCore.h>

/* Make a device browser and read the new constants and classes. */
int main(void)
{
	ICDeviceBrowser *browser = [[ICDeviceBrowser alloc] init];
	NSString *keys[] = {
		ICTransportTypeUSB, ICButtonTypeScan, ICStatusNotificationKey,
		ICCameraDeviceCanTakePicture, ICDownloadsDirectoryURL, ICScannerStatusWarmingUp
	};
	Class classes[] = {
		[ICCameraDevice class], [ICCameraFile class], [ICCameraFolder class],
		[ICScannerDevice class], [ICScannerFunctionalUnitFlatbed class],
		[ICScannerFunctionalUnitDocumentFeeder class], [ICScannerFeatureRange class]
	};

	(void)keys;
	(void)classes;
	[browser setBrowsedDeviceTypeMask:ICDeviceTypeMaskCamera | ICDeviceLocationTypeMaskLocal];
	[browser start];
	[browser stop];
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	(void)ICDeviceLocationDescriptionUSB;
	(void)ICDownloadSidecarFiles;
	(void)[ICScannerBandData class];
#endif
	[browser release];
	return 0;
}
