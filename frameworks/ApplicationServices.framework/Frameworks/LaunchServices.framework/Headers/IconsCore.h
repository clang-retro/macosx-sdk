/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/LaunchServices/IconsCore*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __ICONSCORE__
#define __ICONSCORE__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct IconFamilyElement IconFamilyElement;
typedef struct IconFamilyResource IconFamilyResource;

typedef struct OpaqueIconRef *IconRef;

typedef UInt32 IconServicesUsageFlags;

extern OSErr GetIconRefFromFileInfo(const FSRef *inRef, UniCharCount inFileNameLength, const UniChar *inFileName, FSCatalogInfoBitmap inWhichInfo, const FSCatalogInfo *inCatalogInfo, IconServicesUsageFlags inUsageFlags, IconRef *outIconRef, SInt16 *outLabel) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern Boolean IsDataAvailableInIconRef(OSType inIconKind, IconRef inIconRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef IconFamilyResource *IconFamilyPtr;

typedef IconFamilyPtr *IconFamilyHandle;

extern OSErr ReadIconFromFSRef(const FSRef *ref, IconFamilyHandle *iconFamily) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSErr RegisterIconRefFromFSRef(OSType creator, OSType iconType, const FSRef *iconFile, IconRef *theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetIconRefFromIconFamilyPtr(const IconFamilyResource *inIconFamilyPtr, Size inSize, IconRef *outIconRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr GetIconRefFromTypeInfo(OSType inCreator, OSType inType, CFStringRef inExtension, CFStringRef inMIMEType, IconServicesUsageFlags inUsageFlags, IconRef *outIconRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSErr GetIconRefFromComponent(Component inComponent, IconRef *outIconRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

struct IconFamilyElement {
    OSType elementType;
#if __LP64__
    SInt32 elementSize;
#else
    Size elementSize;
#endif
    UInt8 elementData[1];
};

struct IconFamilyResource {
    OSType resourceType;
#if __LP64__
    SInt32 resourceSize;
#else
    Size resourceSize;
#endif
    IconFamilyElement elements[1];
};

enum {
    kIconServicesNormalUsageFlag = 0,
    kIconFamilyType = 'icns',
    kThumbnail32BitData = 'it32',
    kThumbnail8BitMask = 't8mk',
    kHuge1BitMask = 'ich#',
    kHuge4BitData = 'ich4',
    kHuge8BitData = 'ich8',
    kHuge32BitData = 'ih32',
    kHuge8BitMask = 'h8mk',
    kLarge32BitData = 'il32',
    kLarge8BitMask = 'l8mk',
    kSmall32BitData = 'is32',
    kSmall8BitMask = 's8mk',
    kTileIconVariant = 'tile',
    kRolloverIconVariant = 'over',
    kDropIconVariant = 'drop',
    kOpenIconVariant = 'open',
    kOpenDropIconVariant = 'odrp',
    kSystemIconsCreator = 'macs',
    kClipboardIcon = 'CLIP',
    kClippingUnknownTypeIcon = 'clpu',
    kClippingPictureTypeIcon = 'clpp',
    kClippingTextTypeIcon = 'clpt',
    kClippingSoundTypeIcon = 'clps',
    kDesktopIcon = 'desk',
    kFinderIcon = 'FNDR',
    kFontSuitcaseIcon = 'FFIL',
    kFullTrashIcon = 'ftrh',
    kGenericApplicationIcon = 'APPL',
    kGenericCDROMIcon = 'cddr',
    kGenericControlPanelIcon = 'APPC',
    kGenericControlStripModuleIcon = 'sdev',
    kGenericComponentIcon = 'thng',
    kGenericDeskAccessoryIcon = 'APPD',
    kGenericDocumentIcon = 'docu',
    kGenericEditionFileIcon = 'edtf',
    kGenericExtensionIcon = 'INIT',
    kGenericFileServerIcon = 'srvr',
    kGenericFontIcon = 'ffil',
    kGenericFontScalerIcon = 'sclr',
    kGenericFloppyIcon = 'flpy',
    kGenericHardDiskIcon = 'hdsk',
    kGenericRemovableMediaIcon = 'rmov',
    kGenericMoverObjectIcon = 'movr',
    kGenericPCCardIcon = 'pcmc',
    kGenericPreferencesIcon = 'pref',
    kGenericQueryDocumentIcon = 'qery',
    kGenericRAMDiskIcon = 'ramd',
    kGenericSharedLibaryIcon = 'shlb',
    kGenericStationeryIcon = 'sdoc',
    kGenericSuitcaseIcon = 'suit',
    kGenericWORMIcon = 'worm',
    kInternationResourcesIcon = 'ifil',
    kKeyboardLayoutIcon = 'kfil',
    kSoundFileIcon = 'sfil',
    kSystemSuitcaseIcon = 'zsys',
    kTrashIcon = 'trsh',
    kTrueTypeFontIcon = 'tfil',
    kTrueTypeFlatFontIcon = 'sfnt',
    kTrueTypeMultiFlatFontIcon = 'ttcf',
    kUserIDiskIcon = 'udsk',
    kGenericFolderIcon = 'fldr',
    kDropFolderIcon = 'dbox',
    kMountedFolderIcon = 'mntd',
    kOpenFolderIcon = 'ofld',
    kOwnedFolderIcon = 'ownd',
    kPrivateFolderIcon = 'prvf',
    kSharedFolderIcon = 'shfl',
    kAppleMenuFolderIcon = 'amnu',
    kApplicationsFolderIcon = 'apps',
    kControlPanelFolderIcon = 'ctrl',
    kDocumentsFolderIcon = 'docs',
    kExtensionsFolderIcon = 'extn',
    kFontsFolderIcon = 'font',
    kPreferencesFolderIcon = 'prff',
    kShutdownItemsFolderIcon = 'shdf',
    kStartupItemsFolderIcon = 'strt',
    kSystemFolderIcon = 'macs',
    kAppleScriptBadgeIcon = 'scrp',
    kLockedBadgeIcon = 'lbdg',
    kAliasBadgeIcon = 'abdg',
    kAppleLogoIcon = 'capl',
    kAppleMenuIcon = 'sapl',
    kBackwardArrowIcon = 'baro',
    kForwardArrowIcon = 'faro',
    kHelpIcon = 'help',
    kComputerIcon = 'root',
    kAlertNoteIcon = 'note',
    kAlertCautionIcon = 'caut',
    kAlertStopIcon = 'stop',
    kUnknownFSObjectIcon = 'unfs',
    kNoFilesIcon = 'nfil',
    kGenericNetworkIcon = 'gnet',
    kAppleTalkIcon = 'atlk',
    kAppleTalkZoneIcon = 'atzn',
    kInternetLocationHTTPIcon = 'ilht',
    kInternetLocationFTPIcon = 'ilft',
    kInternetLocationGenericIcon = 'ilge',
    kInternetLocationMailIcon = 'ilma',
    kInternetLocationNewsIcon = 'ilnw',
};
#define kHelpFolderIcon 0xC4686C70U

extern OSErr GetIconRefOwners(IconRef theIconRef, UInt16 *owners) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AcquireIconRef(IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReleaseIconRef(IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconRefFromFile(const FSSpec *theFile, IconRef *theIconRef, SInt16 *theLabel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconRef(SInt16 vRefNum, OSType creator, OSType iconType, IconRef *theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconRefFromFolder(SInt16 vRefNum, SInt32 parentFolderID, SInt32 folderID, SInt8 attributes, SInt8 accessPrivileges, IconRef *theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RegisterIconRefFromIconFamily(OSType creator, OSType iconType, IconFamilyHandle iconFamily, IconRef *theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RegisterIconRefFromResource(OSType creator, OSType iconType, const FSSpec *resourceFile, SInt16 resourceID, IconRef *theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UnregisterIconRef(OSType creator, OSType iconType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UpdateIconRef(IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OverrideIconRefFromResource(IconRef theIconRef, const FSSpec *resourceFile, SInt16 resourceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OverrideIconRef(IconRef oldIconRef, IconRef newIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveIconRefOverride(IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CompositeIconRef(IconRef backgroundIconRef, IconRef foregroundIconRef, IconRef *compositeIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IsIconRefComposite(IconRef compositeIconRef, IconRef *backgroundIconRef, IconRef *foregroundIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsValidIconRef(IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlushIconRefs(OSType creator, OSType iconType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlushIconRefsByVolume(SInt16 vRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCustomIconsEnabled(SInt16 vRefNum, Boolean enableCustomIcons) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCustomIconsEnabled(SInt16 vRefNum, Boolean *customIconsEnabled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RegisterIconRefFromIconFile(OSType creator, OSType iconType, const FSSpec *iconFile, IconRef *theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReadIconFile(const FSSpec *iconFile, IconFamilyHandle *iconFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr WriteIconFile(IconFamilyHandle iconFamily, const FSSpec *iconFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ICONSCORE__ */
