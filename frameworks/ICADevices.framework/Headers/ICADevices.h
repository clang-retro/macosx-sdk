/*
 * ICADevices.h: the umbrella header of the Image Capture device module
 * framework, and the functions that camera and scanner modules share
 * (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture device module documentation.
 */
#ifndef __ICADEVICES__
#define __ICADEVICES__

#include <Carbon/Carbon.h>
#include <ICADevices/ICD_CameraCalls.h>
#include <ICADevices/ICD_ScannerCalls.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Sends the notification of PB to the programs that registered for it. */
extern ICAError ICDSendNotification(ICASendNotificationPB *pb);

/* Sends the notification of PB and waits until a program replies. PB->replyCode gets the reply. */
extern ICAError ICDSendNotificationAndWaitForReply(ICASendNotificationPB *pb);

/* Adds the image description and the image data DATABUFFER to the notification dictionary DICT. */
extern ICAError ICDAddImageInfoToNotificationDictionary(CFMutableDictionaryRef dict, UInt32 width, UInt32 height,
    UInt32 bytesPerRow, UInt32 dataStartRow, UInt32 dataNumberOfRows, UInt32 dataSize, void *dataBuffer);
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The uniform type identifier of camera raw images. */
extern const CFStringRef kICUTTypeRaw;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The logging switch and the logging levels of a device module. */
extern int ICLoggingEnabled;
extern int ICLoggingLevelMask;
extern const int ICLoggingLevelError;
extern const int ICLoggingLevelWarning;
extern const int ICLoggingLevelBasicInfo;
extern const int ICLoggingLevelVerboseInfo;
extern const int ICLoggingLevelTimingInfo;

/* Adds the description and the data DATABUFFER of a band of scanned data to the notification dictionary DICT. */
extern ICAError ICDAddBandInfoToNotificationDictionary(CFMutableDictionaryRef dict, UInt32 width, UInt32 height,
    UInt32 bitsPerPixel, UInt32 bitsPerComponent, UInt32 numComponents, UInt32 endianness, UInt32 pixelDataType,
    UInt32 bytesPerRow, UInt32 dataStartRow, UInt32 dataNumberOfRows, UInt32 dataSize, void *dataBuffer);

/* Makes the color space of scanned data. TMPPROFILEPATH gets the path of a temporary profile file. */
extern CGColorSpaceRef ICDCreateColorSpace(UInt32 bitsPerPixel, UInt32 samplesPerPixel, ICAObject icaObject,
    CFStringRef colorSyncMode, CFDataRef abstractProfile, char *tmpProfilePath);
#endif

#ifdef __cplusplus
}
#endif

#endif /* __ICADEVICES__ */
