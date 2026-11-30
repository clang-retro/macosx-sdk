/*
 * DRCoreBurn.h: a burn: it writes a layout of tracks to the media of a
 * device.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRCoreBurn
#define _H_DRCoreBurn

#include <DiscRecording/DRCoreObject.h>
#include <DiscRecording/DRCoreDevice.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __DRBurn *DRBurnRef;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern CFTypeID DRBurnGetTypeID(void);
#endif
extern DRBurnRef DRBurnCreate(DRDeviceRef device);
/* Start the burn. The layout is a track, an array of tracks (one
   session) or an array of arrays of tracks (several sessions). */
extern OSStatus DRBurnWriteLayout(DRBurnRef burn, CFTypeRef layout);
extern void DRBurnAbort(DRBurnRef burn);
extern CFDictionaryRef DRBurnCopyStatus(DRBurnRef burn);
extern CFDictionaryRef DRBurnGetProperties(DRBurnRef burn);
extern void DRBurnSetProperties(DRBurnRef burn, CFDictionaryRef properties);
extern DRDeviceRef DRBurnGetDevice(DRBurnRef burn);

/* The notification, property keys and values of a burn. */
extern const CFStringRef kDRBurnAppendableKey;
extern const CFStringRef kDRBurnCompletionActionEject;
extern const CFStringRef kDRBurnCompletionActionKey;
extern const CFStringRef kDRBurnCompletionActionMount;
extern const CFStringRef kDRBurnKey;
extern const CFStringRef kDRBurnRequestedSpeedKey;
extern const CFStringRef kDRBurnStatusChangedNotification;
extern const CFStringRef kDRBurnTestingKey;
extern const CFStringRef kDRBurnUnderrunProtectionKey;
extern const CFStringRef kDRBurnVerifyDiscKey;
extern const CFStringRef kDRSynchronousBehaviorKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern const CFStringRef kDRBurnFailureActionEject;
extern const CFStringRef kDRBurnFailureActionKey;
extern const CFStringRef kDRBurnFailureActionNone;
extern const CFStringRef kDRBurnOverwriteDiscKey;
extern const CFStringRef kDRBurnStrategyCDRaw;
extern const CFStringRef kDRBurnStrategyCDSAO;
extern const CFStringRef kDRBurnStrategyCDTAO;
extern const CFStringRef kDRBurnStrategyDVDDAO;
extern const CFStringRef kDRBurnStrategyIsRequiredKey;
extern const CFStringRef kDRBurnStrategyKey;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern const CFStringRef kDRBurnDoubleLayerL0DataZoneBlocksKey;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kDRBurnStrategyBDDAO;
#endif

#ifdef __cplusplus
}
#endif

#endif
