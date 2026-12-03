/*
 * IOBluetoothHandsFree.h: the base class of the Hands-Free Profile
 * objects of Mac OS X 10.7, with the feature masks, the indicator,
 * call and SMS keys.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREE_H
#define _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREE_H

#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

#import <Foundation/NSObject.h>
#import <IOBluetooth/objc/IOBluetoothDevice.h>
#import <IOBluetooth/objc/IOBluetoothSDPServiceRecord.h>

@class NSString, NSNumber, NSDictionary, NSArray;

/* The features of a hands-free device. */
enum {
	IOBluetoothHandsFreeDeviceFeatureNone                 = 0,
	IOBluetoothHandsFreeDeviceFeatureECAndOrNRFunction    = (1 << 0),
	IOBluetoothHandsFreeDeviceFeatureThreeWayCalling      = (1 << 1),
	IOBluetoothHandsFreeDeviceFeatureCLIPresentation      = (1 << 2),
	IOBluetoothHandsFreeDeviceFeatureVoiceRecognition     = (1 << 3),
	IOBluetoothHandsFreeDeviceFeatureRemoteVolumeControl  = (1 << 4),
	IOBluetoothHandsFreeDeviceFeatureEnhancedCallStatus   = (1 << 5),
	IOBluetoothHandsFreeDeviceFeatureEnhancedCallControl  = (1 << 6),
	IOBluetoothHandsFreeDeviceFeatureCodecNegotiation     = (1 << 7)
};
typedef uint32_t IOBluetoothHandsFreeDeviceFeatures;

/* The features of a hands-free audio gateway. */
enum {
	IOBluetoothHandsFreeAudioGatewayFeatureNone                     = 0,
	IOBluetoothHandsFreeAudioGatewayFeatureThreeWayCalling          = (1 << 0),
	IOBluetoothHandsFreeAudioGatewayFeatureECAndOrNRFunction        = (1 << 1),
	IOBluetoothHandsFreeAudioGatewayFeatureVoiceRecognition         = (1 << 2),
	IOBluetoothHandsFreeAudioGatewayFeatureInBandRingTone           = (1 << 3),
	IOBluetoothHandsFreeAudioGatewayFeatureAttachedNumberToVoiceTag = (1 << 4),
	IOBluetoothHandsFreeAudioGatewayFeatureRejectCallCapability     = (1 << 5),
	IOBluetoothHandsFreeAudioGatewayFeatureEnhancedCallStatus       = (1 << 6),
	IOBluetoothHandsFreeAudioGatewayFeatureEnhancedCallControl      = (1 << 7),
	IOBluetoothHandsFreeAudioGatewayFeatureExtendedErrorResultCodes = (1 << 8),
	IOBluetoothHandsFreeAudioGatewayFeatureCodecNegotiation         = (1 << 9)
};
typedef uint32_t IOBluetoothHandsFreeAudioGatewayFeatures;

/* The call hold modes of a hands-free audio gateway. */
enum {
	IOBluetoothHandsFreeCallHoldMode0    = (1 << 0),
	IOBluetoothHandsFreeCallHoldMode1    = (1 << 1),
	IOBluetoothHandsFreeCallHoldMode1idx = (1 << 2),
	IOBluetoothHandsFreeCallHoldMode2    = (1 << 3),
	IOBluetoothHandsFreeCallHoldMode2idx = (1 << 4),
	IOBluetoothHandsFreeCallHoldMode3    = (1 << 5),
	IOBluetoothHandsFreeCallHoldMode4    = (1 << 6)
};
typedef uint32_t IOBluetoothHandsFreeCallHoldModes;

/* The SMS modes of a hands-free audio gateway. */
enum {
	IOBluetoothSMSModePDU  = 0,
	IOBluetoothSMSModeText = 1
};
typedef uint8_t IOBluetoothSMSMode;

/* The keys of the indicators. */
extern NSString * const IOBluetoothHandsFreeIndicatorService;
extern NSString * const IOBluetoothHandsFreeIndicatorCall;
extern NSString * const IOBluetoothHandsFreeIndicatorCallSetup;
extern NSString * const IOBluetoothHandsFreeIndicatorCallHeld;
extern NSString * const IOBluetoothHandsFreeIndicatorSignal;
extern NSString * const IOBluetoothHandsFreeIndicatorRoam;
extern NSString * const IOBluetoothHandsFreeIndicatorBattChg;

/* The keys of the dictionary of a call. */
extern NSString * const IOBluetoothHandsFreeCallIndex;
extern NSString * const IOBluetoothHandsFreeCallDirection;
extern NSString * const IOBluetoothHandsFreeCallStatus;
extern NSString * const IOBluetoothHandsFreeCallMode;
extern NSString * const IOBluetoothHandsFreeCallMultiparty;
extern NSString * const IOBluetoothHandsFreeCallNumber;
extern NSString * const IOBluetoothHandsFreeCallType;
extern NSString * const IOBluetoothHandsFreeCallName;

/* The keys of the dictionary of an SMS message in PDU mode. The
 * spelling of IOBluetoothPDUServicCenterAddress is that of the
 * exported symbol. */
extern NSString * const IOBluetoothPDUServicCenterAddress;
extern NSString * const IOBluetoothPDUServiceCenterAddressType;
extern NSString * const IOBluetoothPDUType;
extern NSString * const IOBluetoothPDUOriginatingAddress;
extern NSString * const IOBluetoothPDUOriginatingAddressType;
extern NSString * const IOBluetoothPDUProtocolID;
extern NSString * const IOBluetoothPDUTimestamp;
extern NSString * const IOBluetoothPDUEncoding;
extern NSString * const IOBluetoothPDUUserData;

/* The base class of the hands-free device and the hands-free audio
 * gateway. Do not make an instance of this class. */
@interface IOBluetoothHandsFree : NSObject {
	void *_retro_IOBluetoothHandsFree_reserved[16];
}
/* Make an object for the remote device DEVICE. */
- (id)initWithDevice:(IOBluetoothDevice *)device delegate:(id)inDelegate;
/* The remote device. */
- (IOBluetoothDevice *)device;
/* The delegate, which gets the messages of IOBluetoothHandsFreeDelegate. */
- (id)delegate;
- (void)setDelegate:(id)delegate;
/* The local supported features. */
- (uint32_t)supportedFeatures;
- (void)setSupportedFeatures:(uint32_t)features;
/* The features, SMS services and call hold modes of the remote device. */
- (uint32_t)deviceSupportedFeatures;
- (uint32_t)deviceSupportedSMSServices;
- (uint32_t)deviceCallHoldModes;
/* The SMS mode, and whether SMS is enabled. */
- (IOBluetoothSMSMode)SMSMode;
- (BOOL)isSMSEnabled;
/* The input and output volumes (0.0 to 1.0) and their mute states. */
- (float)inputVolume;
- (void)setInputVolume:(float)volume;
- (BOOL)isInputMuted;
- (void)setInputMuted:(BOOL)muted;
- (float)outputVolume;
- (void)setOutputVolume:(float)volume;
- (BOOL)isOutputMuted;
- (void)setOutputMuted:(BOOL)muted;
/* Give, and set, the value of the indicator INDICATORNAME. */
- (int)indicator:(NSString *)indicatorName;
- (void)setIndicator:(NSString *)indicatorName value:(int)indicatorValue;
/* Open and close the service level connection. */
- (void)connect;
- (BOOL)isConnected;
- (void)disconnect;
/* Open and close the SCO audio connection. */
- (void)connectSCO;
- (void)disconnectSCO;
- (BOOL)isSCOConnected;
@end

/* The messages that the delegate of a hands-free object can get. */
@interface NSObject (IOBluetoothHandsFreeDelegate)
- (void)handsFree:(IOBluetoothHandsFree *)device connected:(NSNumber *)status;
- (void)handsFree:(IOBluetoothHandsFree *)device disconnected:(NSNumber *)status;
- (void)handsFree:(IOBluetoothHandsFree *)device scoConnectionOpened:(NSNumber *)status;
- (void)handsFree:(IOBluetoothHandsFree *)device scoConnectionClosed:(NSNumber *)status;
@end

/* The hands-free records of a remote device. */
@interface IOBluetoothDevice (HandsFreeDeviceAdditions)
- (IOBluetoothSDPServiceRecord *)handsFreeAudioGatewayServiceRecord;
- (BOOL)isHandsFreeAudioGateway;
- (IOBluetoothSDPServiceRecord *)handsFreeDeviceServiceRecord;
- (BOOL)isHandsFreeDevice;
@end

/* The hands-free features of a service record. */
@interface IOBluetoothSDPServiceRecord (HandsFreeAdditions)
- (uint32_t)handsFreeSupportedFeatures;
@end

/* Start the hands-free agent for the device with the address
 * DEVICEADDRESSSTRING. */
extern BOOL IOBluetoothLaunchHandsFreeAgent(NSString *deviceAddressString);

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREE_H */
