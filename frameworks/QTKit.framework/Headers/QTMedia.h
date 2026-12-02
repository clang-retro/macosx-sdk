/*
 * QTMedia.h: the media of a QuickTime track: its type, its
 * characteristics and its attributes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QuickTime/QuickTime.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTTime.h>
#import <QTKit/QTTimeRange.h>

@class QTTrack;

/* The media types. */
QTKIT_EXTERN NSString *const QTMediaTypeVideo;
QTKIT_EXTERN NSString *const QTMediaTypeSound;
QTKIT_EXTERN NSString *const QTMediaTypeText;
QTKIT_EXTERN NSString *const QTMediaTypeBase;
QTKIT_EXTERN NSString *const QTMediaTypeMPEG;
QTKIT_EXTERN NSString *const QTMediaTypeMusic;
QTKIT_EXTERN NSString *const QTMediaTypeTimeCode;
QTKIT_EXTERN NSString *const QTMediaTypeSprite;
QTKIT_EXTERN NSString *const QTMediaTypeFlash;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The media types of 10.6: closed captions and subtitles. */
QTKIT_EXTERN NSString *const QTMediaTypeClosedCaption AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
QTKIT_EXTERN NSString *const QTMediaTypeSubtitle AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
QTKIT_EXTERN NSString *const QTMediaTypeMovie;
QTKIT_EXTERN NSString *const QTMediaTypeTween;
QTKIT_EXTERN NSString *const QTMediaType3D;
QTKIT_EXTERN NSString *const QTMediaTypeSkin;
QTKIT_EXTERN NSString *const QTMediaTypeQTVR;
QTKIT_EXTERN NSString *const QTMediaTypeHint;
QTKIT_EXTERN NSString *const QTMediaTypeStream;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
QTKIT_EXTERN NSString *const QTMediaTypeMuxed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTMediaTypeQuartzComposer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The media characteristics, for -hasCharacteristic:. */
QTKIT_EXTERN NSString *const QTMediaCharacteristicVisual;
QTKIT_EXTERN NSString *const QTMediaCharacteristicAudio;
QTKIT_EXTERN NSString *const QTMediaCharacteristicCanSendVideo;
QTKIT_EXTERN NSString *const QTMediaCharacteristicProvidesActions;
QTKIT_EXTERN NSString *const QTMediaCharacteristicNonLinear;
QTKIT_EXTERN NSString *const QTMediaCharacteristicCanStep;
QTKIT_EXTERN NSString *const QTMediaCharacteristicHasNoDuration;
QTKIT_EXTERN NSString *const QTMediaCharacteristicHasSkinData;
QTKIT_EXTERN NSString *const QTMediaCharacteristicProvidesKeyFocus;
QTKIT_EXTERN NSString *const QTMediaCharacteristicHasVideoFrameRate;

/* The media attributes. */
QTKIT_EXTERN NSString *const QTMediaCreationTimeAttribute;
QTKIT_EXTERN NSString *const QTMediaDurationAttribute;
QTKIT_EXTERN NSString *const QTMediaModificationTimeAttribute;
QTKIT_EXTERN NSString *const QTMediaSampleCountAttribute;
QTKIT_EXTERN NSString *const QTMediaQualityAttribute;
QTKIT_EXTERN NSString *const QTMediaTimeScaleAttribute;
QTKIT_EXTERN NSString *const QTMediaTypeAttribute;

/* The media of a track. The reserved words give the instance
 * size of the class on Mac OS X (measured). */
@interface QTMedia : NSObject {
@private
	void *_retro_QTMedia_reserved[6];
}
+ (id)mediaWithQuickTimeMedia:(Media)media error:(NSError **)errorPtr;
- (id)initWithQuickTimeMedia:(Media)media error:(NSError **)errorPtr;
- (QTTrack *)track;
- (id)attributeForKey:(NSString *)attributeKey;
- (void)setAttribute:(id)value forKey:(NSString *)attributeKey;
- (BOOL)hasCharacteristic:(NSString *)characteristic;
- (NSDictionary *)mediaAttributes;
- (void)setMediaAttributes:(NSDictionary *)attributes;
- (Media)quickTimeMedia;
@end
