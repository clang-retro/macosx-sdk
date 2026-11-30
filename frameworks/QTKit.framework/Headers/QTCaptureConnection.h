/*
 * QTCaptureConnection.h: the connections that carry media from a capture input to a capture output (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTFormatDescription.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The reserved words of the classes here give the instance sizes of
 * the classes on Mac OS X 10.5 (measured). */
/* The notifications and attributes of a connection. */
QTKIT_EXTERN NSString *const QTCaptureConnectionFormatDescriptionWillChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureConnectionFormatDescriptionDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureConnectionAttributeWillChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureConnectionAttributeDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureConnectionChangedAttributeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureConnectionAudioAveragePowerLevelsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureConnectionAudioPeakHoldLevelsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureConnectionAudioMasterVolumeAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureConnectionAudioVolumesAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTCaptureConnectionEnabledAudioChannelsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A connection of one media stream. */
@interface QTCaptureConnection : NSObject {
@private
	void *_retro_QTCaptureConnection_reserved[4];
}
- (id)owner;
- (NSString *)mediaType;
- (QTFormatDescription *)formatDescription;
- (BOOL)isEnabled;
- (void)setEnabled:(BOOL)enabled;
- (NSDictionary *)connectionAttributes;
- (void)setConnectionAttributes:(NSDictionary *)connectionAttributes;
- (BOOL)attributeIsReadOnly:(NSString *)attributeKey;
- (id)attributeForKey:(NSString *)attributeKey;
- (void)setAttribute:(id)attribute forKey:(NSString *)attributeKey;
@end

#endif
