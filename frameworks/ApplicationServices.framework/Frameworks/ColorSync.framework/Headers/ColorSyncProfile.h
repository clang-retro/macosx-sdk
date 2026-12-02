/*
 * ColorSyncProfile.h: ColorSync profiles. Mac OS X 10.7 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * ColorSync Manager documentation.
 */
#ifndef COLORSYNC_COLORSYNCPROFILE_H_
#define COLORSYNC_COLORSYNCPROFILE_H_

#include <CoreFoundation/CoreFoundation.h>
#include <AvailabilityMacros.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* A ColorSync profile, and a ColorSync profile that can change. */
typedef const struct ColorSyncProfile *ColorSyncProfileRef;
typedef struct ColorSyncProfile *ColorSyncMutableProfileRef;

/* The names of the system profiles, for ColorSyncProfileCreateWithName. */
extern const CFStringRef kColorSyncGenericGrayProfile AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncGenericGrayGamma22Profile AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncGenericRGBProfile AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncGenericCMYKProfile AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncSRGBProfile AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncAdobeRGB1998Profile AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncGenericLabProfile AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncGenericXYZProfile AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The keys of a profile information dictionary. */
extern const CFStringRef kColorSyncProfileHeader AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncProfileClass AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncProfileColorSpace AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncProfilePCS AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncProfileURL AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncProfileDescription AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncProfileMD5Digest AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The scopes of the installed profiles. */
extern const CFStringRef kColorSyncProfileUserScope AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncProfileHostScope AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The MD5 digest of a profile. */
typedef struct { uint8_t digest[16]; } ColorSyncMD5;

/* The function that ColorSyncIterateInstalledProfiles calls for each profile. Return false to stop. */
typedef bool (*ColorSyncProfileIterateCallback)(CFDictionaryRef profileInfo, void *userInfo);

/* Return the Core Foundation type identifier of ColorSyncProfileRef. */
CFTypeID ColorSyncProfileGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a profile from the ICC profile data DATA. */
ColorSyncProfileRef ColorSyncProfileCreate(CFDataRef data, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a profile from the ICC profile file URL. */
ColorSyncProfileRef ColorSyncProfileCreateWithURL(CFURLRef url, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make the system profile NAME (one of the profile names above). */
ColorSyncProfileRef ColorSyncProfileCreateWithName(CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make the current profile of the display DISPLAYID (0: the main display). */
ColorSyncProfileRef ColorSyncProfileCreateWithDisplayID(uint32_t displayID) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make the profile PROFILEID of the device DEVICEID of DEVICECLASS. */
ColorSyncProfileRef ColorSyncProfileCreateDeviceProfile(CFStringRef deviceClass, CFUUIDRef deviceID, CFTypeRef profileID) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make an empty profile that can change. */
ColorSyncMutableProfileRef ColorSyncProfileCreateMutable(void) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a copy of PROF that can change. */
ColorSyncMutableProfileRef ColorSyncProfileCreateMutableCopy(ColorSyncProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a device link profile from the profile sequence PROFILEINFO. */
ColorSyncProfileRef ColorSyncProfileCreateLink(CFArrayRef profileInfo, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Check PROF. ERRORS gets the errors and WARNINGS the warnings. Return true when the profile is usable. */
bool ColorSyncProfileVerify(ColorSyncProfileRef prof, CFErrorRef *errors, CFErrorRef *warnings) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return an estimate of the gamma of the display DISPLAYID. */
float ColorSyncProfileEstimateGammaWithDisplayID(const int32_t displayID, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return an estimate of the gamma of PROF. */
float ColorSyncProfileEstimateGamma(ColorSyncProfileRef prof, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the MD5 digest of PROF. */
ColorSyncMD5 ColorSyncProfileGetMD5(ColorSyncProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the ICC profile data of PROF. */
CFDataRef ColorSyncProfileCopyData(ColorSyncProfileRef prof, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the URL of the file of PROF, or NULL. */
CFURLRef ColorSyncProfileGetURL(ColorSyncProfileRef prof, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the 128-byte header of PROF. */
CFDataRef ColorSyncProfileCopyHeader(ColorSyncProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Set the header of PROF to HEADER. */
void ColorSyncProfileSetHeader(ColorSyncMutableProfileRef prof, CFDataRef header) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the description of PROF. */
CFStringRef ColorSyncProfileCopyDescriptionString(ColorSyncProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the tag signatures of PROF. */
CFArrayRef ColorSyncProfileCopyTagSignatures(ColorSyncProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return true when PROF has the tag SIGNATURE. */
bool ColorSyncProfileContainsTag(ColorSyncProfileRef prof, CFStringRef signature) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the data of the tag SIGNATURE of PROF. */
CFDataRef ColorSyncProfileCopyTag(ColorSyncProfileRef prof, CFStringRef signature) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Set the data of the tag SIGNATURE of PROF to DATA. */
void ColorSyncProfileSetTag(ColorSyncMutableProfileRef prof, CFStringRef signature, CFDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Remove the tag SIGNATURE from PROF. */
void ColorSyncProfileRemoveTag(ColorSyncMutableProfileRef prof, CFStringRef signature) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Get the display transfer formula of the vcgt tag of PROFILE. Return false when it has none. */
bool ColorSyncProfileGetDisplayTransferFormulaFromVCGT(ColorSyncProfileRef profile, float *redMin, float *redMax, float *redGamma, float *greenMin, float *greenMax, float *greenGamma, float *blueMin, float *blueMax, float *blueGamma) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the display transfer tables of the vcgt tag of PROFILE. NSAMPLESPERCHANNEL gets the size of each table. */
CFDataRef ColorSyncProfileCreateDisplayTransferTablesFromVCGT(ColorSyncProfileRef profile, size_t *nSamplesPerChannel) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Call CALLBACK for each installed profile. SEED can be NULL. */
void ColorSyncIterateInstalledProfiles(ColorSyncProfileIterateCallback callBack, uint32_t *seed, void *userInfo, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#endif

#ifdef __cplusplus
}
#endif

#endif
