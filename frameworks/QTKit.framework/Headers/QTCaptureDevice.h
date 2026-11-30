/*
 * QTCaptureDevice.h: the capture devices: cameras, microphones and DV devices (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTFormatDescription.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The size of the instance variables of the classes here was not
 * measured on a real system: do not make subclasses. */
/* The notifications and attributes of a device. */
QTKIT_EXTERN NSString *const QTCaptureDeviceWasConnectedNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceWasDisconnectedNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceFormatDescriptionsWillChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceFormatDescriptionsDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceAttributeWillChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceAttributeDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceChangedAttributeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceLinkedDevicesAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceAvailableInputSourcesAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceInputSourceIdentifierAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceInputSourceIdentifierKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceInputSourceLocalizedDisplayNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceLegacySequenceGrabberAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceAVCTransportControlsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceAVCTransportControlsSpeedKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceAVCTransportControlsPlaybackModeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureDeviceSuspendedAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A capture device. */
@interface QTCaptureDevice : NSObject <NSCoding> {
@private
	void *_retro_QTCaptureDevice_reserved[1];
}
+ (NSArray *)inputDevices;
+ (NSArray *)inputDevicesWithMediaType:(NSString *)mediaType;
+ (QTCaptureDevice *)defaultInputDeviceWithMediaType:(NSString *)mediaType;
+ (QTCaptureDevice *)deviceWithUniqueID:(NSString *)deviceUniqueID;
- (NSString *)uniqueID;
- (NSString *)modelUniqueID;
- (NSString *)localizedDisplayName;
- (NSArray *)formatDescriptions;
- (BOOL)hasMediaType:(NSString *)mediaType;
- (NSDictionary *)deviceAttributes;
- (void)setDeviceAttributes:(NSDictionary *)deviceAttributes;
- (BOOL)attributeIsReadOnly:(NSString *)attributeKey;
- (id)attributeForKey:(NSString *)attributeKey;
- (void)setAttribute:(id)attribute forKey:(NSString *)attributeKey;
- (BOOL)isConnected;
- (BOOL)isInUseByAnotherApplication;
- (BOOL)isOpen;
- (BOOL)open:(NSError **)errorPtr;
- (void)close;
@end

#endif
