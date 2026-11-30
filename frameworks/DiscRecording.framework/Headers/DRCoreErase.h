/*
 * DRCoreErase.h: an erase of rewritable media.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRCoreErase
#define _H_DRCoreErase

#include <DiscRecording/DRCoreObject.h>
#include <DiscRecording/DRCoreDevice.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __DRErase *DREraseRef;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern CFTypeID DREraseGetTypeID(void);
#endif
extern DREraseRef DREraseCreate(DRDeviceRef device);
extern OSStatus DREraseStart(DREraseRef erase);
extern CFDictionaryRef DREraseCopyStatus(DREraseRef erase);
extern CFDictionaryRef DREraseGetProperties(DREraseRef erase);
extern void DREraseSetProperties(DREraseRef erase, CFDictionaryRef properties);
extern DRDeviceRef DREraseGetDevice(DREraseRef erase);

/* The notification, property keys and values of an erase. */
extern const CFStringRef kDREraseStatusChangedNotification;
extern const CFStringRef kDREraseTypeComplete;
extern const CFStringRef kDREraseTypeKey;
extern const CFStringRef kDREraseTypeQuick;

#ifdef __cplusplus
}
#endif

#endif
