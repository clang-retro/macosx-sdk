/*
 * ColorSyncDevice.h: the devices and their profiles. Mac OS X 10.6 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * ColorSync Manager documentation.
 */
#ifndef COLORSYNC_COLORSYNCDEVICE_H_
#define COLORSYNC_COLORSYNCDEVICE_H_

#include <CoreFoundation/CoreFoundation.h>
#include <AvailabilityMacros.h>
#include <stdint.h>
#include <stdbool.h>
#include <ColorSync/ColorSyncProfile.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The device classes. */
extern CFStringRef kColorSyncDeviceID AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceClass AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncCameraDeviceClass AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDisplayDeviceClass AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncPrinterDeviceClass AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncScannerDeviceClass AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The keys of a device information dictionary. */
extern CFStringRef kColorSyncDeviceProfileURL AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceDescription AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceDescriptions AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncFactoryProfiles AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncCustomProfiles AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceModeDescription AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceModeDescriptions AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceDefaultProfileID AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceHostScope AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceUserScope AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The scopes of the profiles of a device. */
extern CFStringRef kColorSyncProfileHostScope AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncProfileUserScope AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

extern CFStringRef kColorSyncDeviceProfileIsFactory AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceProfileIsDefault AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceProfileIsCurrent AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceProfileID AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The notifications of the device changes. */
extern CFStringRef kColorSyncDeviceRegisteredNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceUnregisteredNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDeviceProfilesNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDisplayDeviceProfilesNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The function that ColorSyncIterateDeviceProfiles calls for each device profile. Return false to stop. */
typedef bool (*ColorSyncDeviceProfileIterateCallback)(CFDictionaryRef colorSyncDeviceProfileInfo, void *userInfo);

/* Register the device DEVICEID of DEVICECLASS with the information DEVICEINFO. */
bool ColorSyncRegisterDevice(CFStringRef deviceClass, CFUUIDRef deviceID, CFDictionaryRef deviceInfo) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Unregister the device DEVICEID of DEVICECLASS. */
bool ColorSyncUnregisterDevice(CFStringRef deviceClass, CFUUIDRef deviceID) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Set the custom profiles of the device DEVICEID of DEVICECLASS. */
bool ColorSyncDeviceSetCustomProfiles(CFStringRef deviceClass, CFUUIDRef deviceID, CFDictionaryRef profileInfo) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the information of the device DEVID of DEVICECLASS. */
CFDictionaryRef ColorSyncDeviceCopyDeviceInfo(CFStringRef deviceClass, CFUUIDRef devID) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Call CALLBACK for each profile of each registered device. */
void ColorSyncIterateDeviceProfiles(ColorSyncDeviceProfileIterateCallback callBack, void *userInfo) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Return the UUID of the display DISPLAYID. */
CFUUIDRef CGDisplayCreateUUIDFromDisplayID(uint32_t displayID) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Return the display identifier of the display UUID. */
uint32_t CGDisplayGetDisplayIDFromUUID(CFUUIDRef uuid) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#endif

#ifdef __cplusplus
}
#endif

#endif
