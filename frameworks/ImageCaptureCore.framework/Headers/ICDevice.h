/*
 * ICDevice.h: the base class of the cameras and the scanners of Image
 * Capture Core, its delegate protocol, and the transport, button and
 * status keys.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture Core documentation.
 */
#ifndef _IMAGECAPTURECORE_ICDEVICE_H
#define _IMAGECAPTURECORE_ICDEVICE_H

#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>
#import <ImageCaptureCore/ICCommonConstants.h>

/* The types of devices. */
enum {
	ICDeviceTypeCamera  = 0x00000001,
	ICDeviceTypeScanner = 0x00000002
};
typedef NSUInteger ICDeviceType;

/* The locations of devices. */
enum {
	ICDeviceLocationTypeLocal     = 0x00000100,
	ICDeviceLocationTypeShared    = 0x00000200,
	ICDeviceLocationTypeBonjour   = 0x00000400,
	ICDeviceLocationTypeBluetooth = 0x00000800
};
typedef NSUInteger ICDeviceLocationType;

/* The masks of the device types that a device browser finds. */
enum {
	ICDeviceTypeMaskCamera  = 0x00000001,
	ICDeviceTypeMaskScanner = 0x00000002
};
typedef NSUInteger ICDeviceTypeMask;

/* The masks of the device locations that a device browser finds. */
enum {
	ICDeviceLocationTypeMaskLocal     = 0x00000100,
	ICDeviceLocationTypeMaskShared    = 0x00000200,
	ICDeviceLocationTypeMaskBonjour   = 0x00000400,
	ICDeviceLocationTypeMaskBluetooth = 0x00000800,
	ICDeviceLocationTypeMaskRemote    = 0x0000FE00
};
typedef NSUInteger ICDeviceLocationTypeMask;

/* The transport types of a device. */
extern NSString *const ICTransportTypeUSB;
extern NSString *const ICTransportTypeFireWire;
extern NSString *const ICTransportTypeBluetooth;
extern NSString *const ICTransportTypeTCPIP;
extern NSString *const ICTransportTypeMassStorage;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The location descriptions of a device. */
extern NSString *const ICDeviceLocationDescriptionUSB;
extern NSString *const ICDeviceLocationDescriptionFireWire;
extern NSString *const ICDeviceLocationDescriptionBluetooth;
extern NSString *const ICDeviceLocationDescriptionMassStorage;
#endif

/* The buttons of a device. */
extern NSString *const ICButtonTypeScan;
extern NSString *const ICButtonTypeMail;
extern NSString *const ICButtonTypeCopy;
extern NSString *const ICButtonTypeWeb;
extern NSString *const ICButtonTypePrint;
extern NSString *const ICButtonTypeTransfer;

/* The keys of the status dictionary of a device. */
extern NSString *const ICStatusNotificationKey;
extern NSString *const ICLocalizedStatusNotificationKey;

/* A capability of a device: it can eject or disconnect. */
extern NSString *const ICDeviceCanEjectOrDisconnect;

@class ICDevice;

/* The messages that the delegate of a device gets. */
@protocol ICDeviceDelegate <NSObject>
@required
/* The device was removed. */
- (void)didRemoveDevice:(ICDevice *)device;
@optional
/* A session with the device was opened or closed. */
- (void)device:(ICDevice *)device didOpenSessionWithError:(NSError *)error;
- (void)deviceDidBecomeReady:(ICDevice *)device;
- (void)device:(ICDevice *)device didCloseSessionWithError:(NSError *)error;
/* The name or the sharing state of the device changed. */
- (void)deviceDidChangeName:(ICDevice *)device;
- (void)deviceDidChangeSharingState:(ICDevice *)device;
/* The device sent a status, an error, a button press or a custom notification. */
- (void)device:(ICDevice *)device didReceiveStatusInformation:(NSDictionary *)status;
- (void)device:(ICDevice *)device didEncounterError:(NSError *)error;
- (void)device:(ICDevice *)device didReceiveButtonPress:(NSString *)buttonType;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)device:(ICDevice *)device didReceiveCustomNotification:(NSDictionary *)notification data:(NSData *)data;
#endif
@end

/* A camera or a scanner. */
@interface ICDevice : NSObject {
@private
	id _retro_ICDevice_reserved[1];
}
/* The delegate, which gets the messages of ICDeviceDelegate. */
@property(assign) id<ICDeviceDelegate> delegate;
/* The type, the name, the icon and the capabilities. */
@property(readonly) ICDeviceType type;
@property(readonly) NSString *name;
@property(readonly) CGImageRef icon;
@property(readonly) NSArray *capabilities;
/* The path and the version of the device module, and the
 * architecture of its executable. */
@property(readonly) NSString *modulePath;
@property(readonly) NSString *moduleVersion;
@property(readonly) int moduleExecutableArchitecture;
/* Tell if the device is remote or shared, if a session is open, and
 * if the device has a Wi-Fi interface that the user can configure. */
@property(readonly, getter=isRemote) BOOL remote;
@property(readonly, getter=isShared) BOOL shared;
@property(readonly) BOOL hasConfigurableWiFiInterface;
@property(readonly) BOOL hasOpenSession;
/* The transport type. */
@property(readonly) NSString *transportType;
/* The identifier of the device. */
@property(readonly) NSString *UUIDString;
/* The last button that the user pressed. */
@property(readonly) NSString *buttonPressed;
/* The application that starts when the device is connected. */
@property(copy) NSString *autolaunchApplicationPath;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* A description of the location of the device. */
@property(readonly) NSString *locationDescription;
/* The persistent identifier and the serial number. */
@property(readonly) NSString *persistentIDString;
@property(readonly) NSString *serialNumberString;
/* The USB location, product and vendor, and the FireWire GUID. */
@property(readonly) int usbLocationID;
@property(readonly) int usbProductID;
@property(readonly) int usbVendorID;
@property(readonly) long long fwGUID;
/* The custom data of the user. */
@property(readonly) NSMutableDictionary *userData;
#endif

/* Open, close and yield a session with the device. */
- (void)requestOpenSession;
- (void)requestCloseSession;
- (void)requestYield;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Send a message to the device module. */
- (void)requestSendMessage:(unsigned int)messageCode outData:(NSData *)data maxReturnedDataSize:(unsigned int)size
       sendMessageDelegate:(id)sendMessageDelegate didSendMessageSelector:(SEL)selector
               contextInfo:(void *)contextInfo;
/* Eject or disconnect the device. */
- (void)requestEjectOrDisconnect;
#endif
@end

#endif /* _IMAGECAPTURECORE_ICDEVICE_H */
