/*
 * IOBluetoothHandsFreeGateway.h: the Hands-Free Profile audio gateway
 * role of Mac OS X 10.6 and later. The computer connects to a remote
 * hands-free device.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREEGATEWAY_H
#define _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREEGATEWAY_H

#import <IOBluetooth/objc/IOBluetoothRFCOMMAudioController.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

#import <IOBluetooth/objc/IOBluetoothSDPServiceRecord.h>

/* The features of an audio gateway. */
typedef enum IOBluetoothHandsFreeFeatures {
	kBluetoothHandsFreeFeatureNone                     = 0,
	kBluetoothHandsFreeFeatureThreeWayCalling          = (1 << 0),
	kBluetoothHandsFreeFeatureECAndOrNRFunction        = (1 << 1),
	kBluetoothHandsFreeFeatureVoiceRecognition         = (1 << 2),
	kBluetoothHandsFreeFeatureInBandRingTone           = (1 << 3),
	kBluetoothHandsFreeFeatureAttachedNumberToVoiceTag = (1 << 4),
	kBluetoothHandsFreeFeatureRejectCallCapability     = (1 << 5),
	kBluetoothHandsFreeFeatureEnhancedCallStatus       = (1 << 6),
	kBluetoothHandsFreeFeatureEnhancedCallControl      = (1 << 7),
	kBluetoothHandsFreeFeatureExtendedErrorResultCodes = (1 << 8)
} IOBluetoothHandsFreeFeatures;

/* An audio gateway for a remote hands-free device. */
@interface IOBluetoothHandsFreeGateway : IOBluetoothRFCOMMAudioController {
@private
	void *_retro_IOBluetoothHandsFreeGateway_reserved[8];
}
/* Give the service record of the hands-free service of DEVICE. */
+ (IOBluetoothSDPServiceRecord *)getRequiredSDPServiceRecordForDevice:(IOBluetoothDevice *)device;
/* Give the RFCOMM channel ID of the hands-free service of DEVICE. */
+ (BluetoothRFCOMMChannelID)getRequiredSDPRFCOMMChannelIDForDevice:(IOBluetoothDevice *)device;
/* Make a gateway that connects to DEVICE, with the features SUPPORTEDFEATURES. */
- (id)initForConnectionToDevice:(IOBluetoothDevice *)device supportedFeatures:(UInt32)supportedFeatures
                       delegate:(id)delegate;
/* Make a gateway for DEVICE, which opened the RFCOMM channel
 * CHANNELID to the computer. */
- (id)initWithIncomingDevice:(IOBluetoothDevice *)device
     incomingRFCOMMChannelID:(BluetoothRFCOMMChannelID)channelID
           supportedFeatures:(UInt32)supportedFeatures delegate:(id)delegate;
/* Give, and set, the features of the gateway. */
- (UInt32)getGatewaySupportedFeatures;
- (void)setGatewaySupportedFeatures:(UInt32)gatewaySupportedFeatures;
/* Give the features of the remote hands-free device. */
- (UInt32)getDeviceSupportedFeatures;
@end

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 */

#endif /* _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREEGATEWAY_H */
