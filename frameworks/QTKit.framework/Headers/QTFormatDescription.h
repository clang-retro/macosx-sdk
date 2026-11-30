/*
 * QTFormatDescription.h: the format of the media of a capture connection or a sample buffer (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The reserved words of the classes here give the instance sizes of
 * the classes on Mac OS X 10.5 (measured). */
@class QTFormatDescriptionInternal;

/* The attributes of a format description. */
QTKIT_EXTERN NSString *const QTFormatDescriptionAudioStreamBasicDescriptionAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTFormatDescriptionAudioMagicCookieAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTFormatDescriptionAudioChannelLayoutAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTFormatDescriptionVideoCleanApertureDisplaySizeAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTFormatDescriptionVideoProductionApertureDisplaySizeAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTFormatDescriptionVideoEncodedPixelsSizeAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A format description. */
@interface QTFormatDescription : NSObject {
@private
	void *_retro_QTFormatDescription_reserved[4];
}
- (NSString *)mediaType;
- (UInt32)formatType;
- (NSString *)localizedFormatSummary;
- (NSData *)quickTimeSampleDescription;
- (NSDictionary *)formatDescriptionAttributes;
- (id)attributeForKey:(NSString *)key;
- (BOOL)isEqualToFormatDescription:(QTFormatDescription *)formatDescription;
@end

#endif
