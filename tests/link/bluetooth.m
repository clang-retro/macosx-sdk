/*
 * bluetooth.m: include the IOBluetooth and IOBluetoothUI umbrella
 * headers, call C functions of devices, SDP, channels and OBEX, and
 * send messages to the Objective-C classes, so that the program links
 * against the stubs of both frameworks (Mac OS X 10.2 and later). On
 * Mac OS X 10.6 and later, also use the headset and hands-free audio
 * gateway classes.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/IOBluetooth.h>
#import <IOBluetoothUI/IOBluetoothUI.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	BluetoothDeviceAddress address = {{0x00, 0x11, 0x22, 0x33, 0x44, 0x55}};
	IOBluetoothDeviceRef device;
	IOBluetoothSDPUUIDRef uuid;
	CFMutableDictionaryRef headers;
	IOBluetoothDevice *objDevice;
	IOBluetoothSDPUUID *objUUID;
	NSString *text;

	if (BluetoothGetDeviceClassMajor(BluetoothMakeClassOfDevice(0, kBluetoothDeviceClassMajorComputer, 0)) !=
	    kBluetoothDeviceClassMajorComputer)
		return 1;
	if (IOBluetoothLocalDeviceAvailable()) {
		device = IOBluetoothDeviceCreateWithAddress(&address);
		if (device != NULL) {
			(void)IOBluetoothDeviceGetName(device);
			(void)IOBluetoothDeviceIsConnected(device);
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1080
			/* 10.8 removes this function. */
			(void)IOBluetoothDeviceGetClassOfDevice(device);
#endif
			IOBluetoothObjectRelease(device);
		}
	}
	uuid = IOBluetoothSDPUUIDCreateUUID16(kBluetoothSDPUUID16ServiceClassSerialPort);
	if (uuid != NULL) {
		(void)IOBluetoothSDPUUIDGetLength(uuid);
		IOBluetoothObjectRelease(uuid);
	}
	headers = CFDictionaryCreateMutable(kCFAllocatorDefault, 0, &kCFTypeDictionaryKeyCallBacks,
	                                    &kCFTypeDictionaryValueCallBacks);
	if (OBEXAddCountHeader(1, headers) == kOBEXSuccess && CFDictionaryGetValue(headers, kOBEXHeaderIDKeyCount) == NULL)
		return 2;
	CFRelease(headers);
	(void)IOBluetoothRegisterForDeviceConnectNotifications;
	(void)IOBluetoothOBEXSessionOpenTransportConnection;
	(void)IOBluetoothGetDeviceSelectorController;
	(void)IOBluetoothServiceBrowserControllerCreate;
	(void)IOBluetoothGetObjectIDFromArguments;
	(void)OBEXCreateVCard;
	(void)OBEXCreateVEvent;

	objDevice = [IOBluetoothDevice withAddress:&address];
	(void)[objDevice getNameOrAddress];
	objUUID = [IOBluetoothSDPUUID uuid16:kBluetoothSDPUUID16ServiceClassOBEXObjectPush];
	(void)[objUUID length];
	text = IOBluetoothNSStringFromDeviceAddress(&address);
	(void)text;
	(void)[IOBluetoothL2CAPChannel class];
	(void)[IOBluetoothRFCOMMChannel class];
	(void)[IOBluetoothSDPServiceRecord class];
	(void)[IOBluetoothOBEXSession class];
	(void)[IOBluetoothDeviceSelectorController class];
	(void)[IOBluetoothPairingController class];
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	(void)[IOBluetoothDeviceInquiry class];
	(void)[OBEXFileTransferServices class];
	(void)[IOBluetoothObjectPushUIController class];
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1050
	(void)IOBluetoothCFStringFromDeviceAddress(&address);
#endif
	(void)IOBluetoothAddSCOAudioDevice;
	(void)IOBluetoothRemoveSCOAudioDevice;
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1060
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090
	/* Mac OS X 10.9 removed these classes. */
	(void)[IOBluetoothRFCOMMAudioController class];
	(void)[IOBluetoothHeadsetDevice class];
	(void)[IOBluetoothHandsFreeGateway class];
#endif
#endif
	[pool release];
	return 0;
}
