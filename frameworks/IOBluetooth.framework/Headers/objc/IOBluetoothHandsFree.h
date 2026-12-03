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
	IOBluetoothHandsFreeDeviceFeatureEnhancedCallControl  = (1 << 6)
};
typedef NSUInteger IOBluetoothHandsFreeDeviceFeatures;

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
	IOBluetoothHandsFreeAudioGatewayFeatureExtendedErrorResultCodes = (1 << 8)
};
typedef NSUInteger IOBluetoothHandsFreeAudioGatewayFeatures;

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
typedef NSUInteger IOBluetoothHandsFreeCallHoldModes;

/* The SMS modes of a hands-free audio gateway. */
enum {
	IOBluetoothSMSModePDU  = 0,
	IOBluetoothSMSModeText = 1
};
typedef NSUInteger IOBluetoothSMSMode;

/* The SMS services of a hands-free audio gateway. */
enum {
	IOBluetoothHandsFreePhase2SMSSupport              = (1 << 0),
	IOBluetoothHandsFreePhase2pSMSSupport             = (1 << 1),
	IOBluetoothHandsFreeManufactureSpecificSMSSupport = (1 << 2)
};
typedef NSUInteger IOBluetoothHandsFreeSMSSupport;

/* The status of an SMS message in PDU mode. */
enum {
	IOBluetoothHandsFreePDUStatusRecUnread = 0,
	IOBluetoothHandsFreePDUStatusRecRead   = 1,
	IOBluetoothHandsFreePDUStatusStoUnsent = 2,
	IOBluetoothHandsFreePDUStatusStoSent   = 3,
	IOBluetoothHandsFreePDUStatusAll       = 4
};
typedef NSUInteger IOBluetoothHandsFreePDUMessageStatus;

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

@class IOBluetoothSCOAudioDevice;
@protocol IOBluetoothHandsFreeDelegate;

/* The base class of the hands-free device and the hands-free audio
 * gateway. Do not make an instance of this class. */
@interface IOBluetoothHandsFree : NSObject {
@private
	void *_retro_IOBluetoothHandsFree_reserved[16];
}
/* The local supported features. */
@property(assign) uint32_t supportedFeatures;
/* The input volume (0.0 to 1.0) and its mute state. */
@property(assign) float inputVolume;
@property(assign, getter=isInputMuted) BOOL inputMuted;
/* The output volume (0.0 to 1.0) and its mute state. */
@property(assign) float outputVolume;
@property(assign, getter=isOutputMuted) BOOL outputMuted;
/* The remote device. */
@property(readonly, retain) IOBluetoothDevice *device;
/* The features, SMS services and call hold modes of the remote device. */
@property(readonly) uint32_t deviceSupportedFeatures;
@property(readonly) uint32_t deviceSupportedSMSServices;
@property(readonly) uint32_t deviceCallHoldModes;
/* The SMS mode, and whether SMS is enabled. */
@property(readonly) IOBluetoothSMSMode SMSMode;
@property(readonly, getter=isSMSEnabled) BOOL SMSEnabled;
/* The SCO audio device of the connection. */
@property(readonly, retain) IOBluetoothSCOAudioDevice *scoAudioDevice;
/* The delegate. */
@property(assign) id<IOBluetoothHandsFreeDelegate> delegate;

/* Give, and set, the value of the indicator INDICATORNAME. */
- (int)indicator:(NSString *)indicatorName;
- (void)setIndicator:(NSString *)indicatorName value:(int)indicatorValue;
/* Make an object for the remote device DEVICE. */
- (id)initWithDevice:(IOBluetoothDevice *)device delegate:(id<IOBluetoothHandsFreeDelegate>)inDelegate;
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
@protocol IOBluetoothHandsFreeDelegate <NSObject>
@optional
/* The service level connection opened or closed, with the status STATUS. */
- (void)handsFree:(IOBluetoothHandsFree *)device connected:(NSNumber *)status;
- (void)handsFree:(IOBluetoothHandsFree *)device disconnected:(NSNumber *)status;
/* The SCO audio connection opened or closed, with the status STATUS. */
- (void)handsFree:(IOBluetoothHandsFree *)device scoConnectionOpened:(NSNumber *)status;
- (void)handsFree:(IOBluetoothHandsFree *)device scoConnectionClosed:(NSNumber *)status;
@end

/* The hands-free records and drivers of a remote device. */
@interface IOBluetoothDevice (HandsFreeDeviceAdditions)
/* The audio gateway record and driver of the device. */
- (IOBluetoothSDPServiceRecord *)handsFreeAudioGatewayServiceRecord;
- (BOOL)isHandsFreeAudioGateway;
- (NSString *)handsFreeAudioGatewayDriverID;
/* The hands-free device record and driver of the device. */
- (IOBluetoothSDPServiceRecord *)handsFreeDeviceServiceRecord;
- (BOOL)isHandsFreeDevice;
- (NSString *)handsFreeDeviceDriverID;
@end

/* The hands-free features of a service record. */
@interface IOBluetoothSDPServiceRecord (HandsFreeSDPServiceRecordAdditions)
/* Give the supported features of the record. */
- (uint16_t)handsFreeSupportedFeatures;
@end

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREE_H */
