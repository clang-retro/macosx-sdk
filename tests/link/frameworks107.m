/*
 * frameworks107.m: include the headers of the frameworks that came with
 * Mac OS X 10.7 (AV Foundation, Store Kit, IM Service Plug-In, GSS, Video
 * Decode Acceleration and Core Media IO) and use their classes, functions
 * and constants, so that the program links against their stubs.
 */
#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
#import <StoreKit/StoreKit.h>
#import <IMServicePlugIn/IMServicePlugIn.h>
#import <GSS/GSS.h>
#import <VideoDecodeAcceleration/VDADecoder.h>
#import <CoreMediaIO/CMIOHardware.h>

/* Return 0 when the frameworks give the expected results. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	int status = 0;
	OM_uint32 minor = 0;
	gss_name_t name = GSS_C_NO_NAME;
	gss_buffer_desc buf = { 4, (void *)"host" };
	UInt32 size = 0;
	CMIOObjectPropertyAddress addr = { kCMIOHardwarePropertyDevices, kCMIOObjectPropertyScopeGlobal,
	                                   kCMIOObjectPropertyElementMaster };
	AVPlayer *player = [AVPlayer playerWithURL:[NSURL URLWithString:@"file:///tmp/a.mov"]];
	NSArray *devices = [AVCaptureDevice devicesWithMediaType:AVMediaTypeVideo];
	CMTime t = CMTimeMake(1, 2);
	void *volatile vda;

	[player seekToTime:t];
	if ([devices count] > 64 || AVErrorUnknown != -11800)
		status = 1;
	if ([SKPaymentQueue canMakePayments] && [SKPaymentQueue defaultQueue] == nil)
		status = 2;
	(void)[SKProductsRequest class];
	if (gss_import_name(&minor, &buf, GSS_C_NT_HOSTBASED_SERVICE, &name) == GSS_S_COMPLETE)
		gss_release_name(&minor, &name);
	vda = (void *)&VDADecoderCreate;
	if (vda == NULL || kVDADecoderConfiguration_Height == NULL)
		status = 3;
	(void)CMIOObjectGetPropertyDataSize(kCMIOObjectSystemObject, &addr, 0, NULL, &size);
#if __LP64__ || MAC_OS_X_VERSION_MIN_REQUIRED < 101100
	/* From 10.11, IMServicePlugIn has no i386 library. */
	if (IMAccountSettingServerHost == nil)
		status = 4;
#endif
	(void)@protocol(IMServicePlugIn);
	[pool release];
	return status;
}
