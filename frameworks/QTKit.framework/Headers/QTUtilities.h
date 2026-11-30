/*
 * QTUtilities.h: conversions between four-character codes and strings.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QuickTime/QuickTime.h>
#import <QTKit/QTKitDefines.h>

QTKIT_EXTERN NSString *QTStringForOSType(OSType type);
QTKIT_EXTERN OSType QTOSTypeForString(NSString *string);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#include <CoreAudio/CoreAudioTypes.h>
/* The text form of an SMPTE time code (10.5 and later). */
QTKIT_EXTERN NSString *QTStringFromSMPTETime(SMPTETime time)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
