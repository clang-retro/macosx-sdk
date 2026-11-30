/*
 * DRCoreDevice.h: the CD and DVD burners: the list of devices, the tray
 * and the media, exclusive access, and the keys of the device
 * information and status dictionaries.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRCoreDevice
#define _H_DRCoreDevice

#include <DiscRecording/DRCoreObject.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A device that can write discs. */
typedef struct __DRDevice *DRDeviceRef;

extern CFTypeID DRDeviceGetTypeID(void);
/* An array of all the devices that can write discs. */
extern CFArrayRef DRCopyDeviceArray(void);
extern DRDeviceRef DRDeviceCopyDeviceForBSDName(CFStringRef name);
extern DRDeviceRef DRDeviceCopyDeviceForIORegistryEntryPath(CFStringRef path);
extern Boolean DRDeviceIsValid(DRDeviceRef device);
extern OSStatus DRDeviceOpenTray(DRDeviceRef device);
extern OSStatus DRDeviceCloseTray(DRDeviceRef device);
extern OSStatus DRDeviceEjectMedia(DRDeviceRef device);
extern void DRDeviceAcquireMediaReservation(DRDeviceRef device);
extern void DRDeviceReleaseMediaReservation(DRDeviceRef device);
extern OSStatus DRDeviceAcquireExclusiveAccess(DRDeviceRef device);
extern void DRDeviceReleaseExclusiveAccess(DRDeviceRef device);
extern CFDictionaryRef DRDeviceCopyInfo(DRDeviceRef device);
extern CFDictionaryRef DRDeviceCopyStatus(DRDeviceRef device);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
/* Convert between a speed in kilobytes per second and an "x" factor
   (1x of a CD is 176.4 KB/s, of a DVD 1385 KB/s). */
extern float DRDeviceKPSForXFactor(CFTypeRef deviceOrMediaType, float xfactor);
extern float DRDeviceXFactorForKPS(CFTypeRef deviceOrMediaType, float kps);
#endif

/* The notifications, keys and values of the devices. */
extern const CFStringRef kDRDeviceAppearedNotification;
extern const float kDRDeviceBurnSpeedCD1x;
extern const float kDRDeviceBurnSpeedDVD1x;
extern const float kDRDeviceBurnSpeedMax;
extern const CFStringRef kDRDeviceCanTestWriteCDKey;
extern const CFStringRef kDRDeviceCanTestWriteDVDKey;
extern const CFStringRef kDRDeviceCanUnderrunProtectCDKey;
extern const CFStringRef kDRDeviceCanUnderrunProtectDVDKey;
extern const CFStringRef kDRDeviceCanWriteCDKey;
extern const CFStringRef kDRDeviceCanWriteCDRKey;
extern const CFStringRef kDRDeviceCanWriteCDRWKey;
extern const CFStringRef kDRDeviceCanWriteCDTextKey;
extern const CFStringRef kDRDeviceCanWriteDVDKey;
extern const CFStringRef kDRDeviceCanWriteDVDRAMKey;
extern const CFStringRef kDRDeviceCanWriteDVDRKey;
extern const CFStringRef kDRDeviceCanWriteDVDRWKey;
extern const CFStringRef kDRDeviceCanWriteKey;
extern const CFStringRef kDRDeviceCurrentWriteSpeedKey;
extern const CFStringRef kDRDeviceDisappearedNotification;
extern const CFStringRef kDRDeviceFirmwareRevisionKey;
extern const CFStringRef kDRDeviceIORegistryEntryPathKey;
extern const CFStringRef kDRDeviceIsBusyKey;
extern const CFStringRef kDRDeviceIsTrayOpenKey;
extern const CFStringRef kDRDeviceMaximumWriteSpeedKey;
extern const CFStringRef kDRDeviceMediaBSDNameKey;
extern const CFStringRef kDRDeviceMediaBlocksFreeKey;
extern const CFStringRef kDRDeviceMediaBlocksUsedKey;
extern const CFStringRef kDRDeviceMediaClassCD;
extern const CFStringRef kDRDeviceMediaClassDVD;
extern const CFStringRef kDRDeviceMediaClassKey;
extern const CFStringRef kDRDeviceMediaClassUnknown;
extern const CFStringRef kDRDeviceMediaInfoKey;
extern const CFStringRef kDRDeviceMediaIsAppendableKey;
extern const CFStringRef kDRDeviceMediaIsBlankKey;
extern const CFStringRef kDRDeviceMediaIsErasableKey;
extern const CFStringRef kDRDeviceMediaIsReservedKey;
extern const CFStringRef kDRDeviceMediaSessionCountKey;
extern const CFStringRef kDRDeviceMediaStateInTransition;
extern const CFStringRef kDRDeviceMediaStateKey;
extern const CFStringRef kDRDeviceMediaStateMediaPresent;
extern const CFStringRef kDRDeviceMediaStateNone;
extern const CFStringRef kDRDeviceMediaTrackCountKey;
extern const CFStringRef kDRDeviceMediaTypeCDR;
extern const CFStringRef kDRDeviceMediaTypeCDROM;
extern const CFStringRef kDRDeviceMediaTypeCDRW;
extern const CFStringRef kDRDeviceMediaTypeDVDPlusRW;
extern const CFStringRef kDRDeviceMediaTypeDVDR;
extern const CFStringRef kDRDeviceMediaTypeDVDRAM;
extern const CFStringRef kDRDeviceMediaTypeDVDROM;
extern const CFStringRef kDRDeviceMediaTypeDVDRW;
extern const CFStringRef kDRDeviceMediaTypeKey;
extern const CFStringRef kDRDeviceMediaTypeUnknown;
extern const CFStringRef kDRDevicePhysicalInterconnectATAPI;
extern const CFStringRef kDRDevicePhysicalInterconnectFireWire;
extern const CFStringRef kDRDevicePhysicalInterconnectKey;
extern const CFStringRef kDRDevicePhysicalInterconnectLocationExternal;
extern const CFStringRef kDRDevicePhysicalInterconnectLocationInternal;
extern const CFStringRef kDRDevicePhysicalInterconnectLocationKey;
extern const CFStringRef kDRDevicePhysicalInterconnectLocationUnknown;
extern const CFStringRef kDRDevicePhysicalInterconnectSCSI;
extern const CFStringRef kDRDevicePhysicalInterconnectUSB;
extern const CFStringRef kDRDeviceProductNameKey;
extern const CFStringRef kDRDeviceStatusChangedNotification;
extern const CFStringRef kDRDeviceSupportLevelAppleShipping;
extern const CFStringRef kDRDeviceSupportLevelAppleSupported;
extern const CFStringRef kDRDeviceSupportLevelKey;
extern const CFStringRef kDRDeviceSupportLevelNone;
extern const CFStringRef kDRDeviceSupportLevelVendorSupported;
extern const CFStringRef kDRDeviceVendorNameKey;
extern const CFStringRef kDRDeviceWriteCapabilitiesKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern const CFStringRef kDRDeviceBurnSpeedsKey;
extern const CFStringRef kDRDeviceCanWriteCDRawKey;
extern const CFStringRef kDRDeviceCanWriteCDSAOKey;
extern const CFStringRef kDRDeviceCanWriteCDTAOKey;
extern const CFStringRef kDRDeviceCanWriteDVDDAOKey;
extern const CFStringRef kDRDeviceCanWriteDVDPlusRKey;
extern const CFStringRef kDRDeviceCanWriteDVDPlusRWKey;
extern const CFStringRef kDRDeviceCanWriteISRCKey;
extern const CFStringRef kDRDeviceCanWriteIndexPointsKey;
extern const CFStringRef kDRDeviceCanWriteSCMSKey;
extern const CFStringRef kDRDeviceLoadingMechanismCanEjectKey;
extern const CFStringRef kDRDeviceLoadingMechanismCanInjectKey;
extern const CFStringRef kDRDeviceLoadingMechanismCanOpenKey;
extern const CFStringRef kDRDeviceMediaBlocksOverwritableKey;
extern const CFStringRef kDRDeviceMediaIsOverwritableKey;
extern const CFStringRef kDRDeviceMediaTypeDVDPlusR;
extern const CFStringRef kDRDevicePhysicalInterconnectFibreChannel;
extern const CFStringRef kDRDeviceSupportLevelUnsupported;
extern const CFStringRef kDRDeviceTrackInfoKey;
extern const CFStringRef kDRDeviceTrackRefsKey;
extern const CFStringRef kDRDeviceWriteBufferSizeKey;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern const CFStringRef kDRDeviceCanWriteDVDPlusRDoubleLayerKey;
extern const CFStringRef kDRDeviceMediaDoubleLayerL0DataZoneBlocksKey;
extern const CFStringRef kDRDeviceMediaTypeDVDPlusRDoubleLayer;
extern const CFStringRef kDRDeviceSerialNumberKey;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const float kDRDeviceBurnSpeedBD1x;
extern const float kDRDeviceBurnSpeedHDDVD1x;
extern const CFStringRef kDRDeviceCanWriteBDKey;
extern const CFStringRef kDRDeviceCanWriteBDREKey;
extern const CFStringRef kDRDeviceCanWriteBDRKey;
extern const CFStringRef kDRDeviceCanWriteBDRPOWKey;
extern const CFStringRef kDRDeviceCanWriteBDRRRMKey;
extern const CFStringRef kDRDeviceCanWriteBDRSRMKey;
extern const CFStringRef kDRDeviceCanWriteDVDPlusRWDoubleLayerKey;
extern const CFStringRef kDRDeviceCanWriteDVDRDualLayerKey;
extern const CFStringRef kDRDeviceCanWriteDVDRWDualLayerKey;
extern const CFStringRef kDRDeviceCanWriteHDDVDKey;
extern const CFStringRef kDRDeviceCanWriteHDDVDRAMKey;
extern const CFStringRef kDRDeviceCanWriteHDDVDRDualLayerKey;
extern const CFStringRef kDRDeviceCanWriteHDDVDRKey;
extern const CFStringRef kDRDeviceCanWriteHDDVDRWDualLayerKey;
extern const CFStringRef kDRDeviceCanWriteHDDVDRWKey;
extern const CFStringRef kDRDeviceMediaClassBD;
extern const CFStringRef kDRDeviceMediaClassHDDVD;
extern const CFStringRef kDRDeviceMediaTypeBDR;
extern const CFStringRef kDRDeviceMediaTypeBDRE;
extern const CFStringRef kDRDeviceMediaTypeBDROM;
extern const CFStringRef kDRDeviceMediaTypeDVDPlusRWDoubleLayer;
extern const CFStringRef kDRDeviceMediaTypeDVDRDualLayer;
extern const CFStringRef kDRDeviceMediaTypeDVDRWDualLayer;
extern const CFStringRef kDRDeviceMediaTypeHDDVDR;
extern const CFStringRef kDRDeviceMediaTypeHDDVDRAM;
extern const CFStringRef kDRDeviceMediaTypeHDDVDRDualLayer;
extern const CFStringRef kDRDeviceMediaTypeHDDVDROM;
extern const CFStringRef kDRDeviceMediaTypeHDDVDRW;
extern const CFStringRef kDRDeviceMediaTypeHDDVDRWDualLayer;
#endif

#ifdef __cplusplus
}
#endif

#endif
