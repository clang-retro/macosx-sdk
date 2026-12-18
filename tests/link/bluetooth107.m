/*
 * bluetooth107.m: use the IOBluetooth interfaces of Mac OS X 10.6 and
 * 10.7 (the host controller notifications, the ignored HID devices, the
 * hands-free objects and their keys), so that the program links against
 * the stubs of IOBluetooth.
 */
#import <IOBluetooth/IOBluetooth.h>

/* Read the new constants and call the new functions and classes. */
int main(void)
{
	NSString *keys[] = {
		IOBluetoothHostControllerPoweredOnNotification,
		IOBluetoothHostControllerPoweredOffNotification
	};

	(void)keys;
	IOBluetoothIgnoreHIDDevice(NULL);
	IOBluetoothRemoveIgnoredHIDDevice(NULL);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		NSString *keys107[] = {
			IOBluetoothL2CAPChannelPublishedNotification,
			IOBluetoothHandsFreeIndicatorSignal, IOBluetoothHandsFreeCallNumber,
			IOBluetoothPDUUserData, IOBluetoothPDUServicCenterAddress
		};
		IOBluetoothHandsFreeDevice *device =
			[[IOBluetoothHandsFreeDevice alloc] initWithDevice:nil delegate:nil];
		IOBluetoothHandsFreeAudioGateway *gateway =
			[[IOBluetoothHandsFreeAudioGateway alloc] initWithDevice:nil delegate:nil];

		(void)keys107;
		[device dialNumber:IOBluetoothHandsFreeCallNumber];
		[gateway sendOKResponse];
#if MAC_OS_X_VERSION_MIN_REQUIRED < 101100
		/* 10.11 removed this function. */
		(void)IOBluetoothLaunchHandsFreeAgent(nil);
#endif
		(void)[IOBluetoothHandsFree class];
	}
#endif
	return 0;
}
