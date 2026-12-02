/*
 * QTExportOptions.h: the presets of an export session. Mac OS X 10.7 and
 * later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class QTMovie;

/* The identifiers of the export presets. */
QTKIT_EXTERN NSString *const QTExportOptionsAppleM4A AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
QTKIT_EXTERN NSString *const QTExportOptionsAppleM4V480pSD AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
QTKIT_EXTERN NSString *const QTExportOptionsAppleM4V720pHD AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
QTKIT_EXTERN NSString *const QTExportOptionsAppleM4VAppleTV AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
QTKIT_EXTERN NSString *const QTExportOptionsAppleM4VCellular AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
QTKIT_EXTERN NSString *const QTExportOptionsAppleM4VWiFi AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
QTKIT_EXTERN NSString *const QTExportOptionsAppleM4ViPod AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
QTKIT_EXTERN NSString *const QTExportOptionsQuickTimeMovie1080p AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
QTKIT_EXTERN NSString *const QTExportOptionsQuickTimeMovie480p AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
QTKIT_EXTERN NSString *const QTExportOptionsQuickTimeMovie720p AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The settings of an export: a preset. */
@interface QTExportOptions : NSObject
{
@private
	void *_reserved;
}

/* Return the identifiers of the presets that can export MOVIE. */
+ (NSArray *)exportOptionsIdentifiersCompatibleWithMovie:(QTMovie *)movie;

/* Return the preset IDENTIFIER. */
+ (QTExportOptions *)exportOptionsWithIdentifier:(NSString *)identifier;

/* Return a summary of the settings, for the user. */
- (NSString *)localizedExportOptionsSummary;
@end

#endif
