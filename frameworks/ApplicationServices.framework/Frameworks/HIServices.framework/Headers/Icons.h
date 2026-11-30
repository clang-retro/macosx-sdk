/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/Icons*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __ICONS__
#define __ICONS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <QD/Quickdraw.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CIcon CIcon;
typedef struct IconFamilyElement IconFamilyElement;
typedef struct IconFamilyResource IconFamilyResource;

typedef OSErr (*IconActionProcPtr)(ResType theType, Handle *theIcon, void *yourDataPtr);
typedef IconActionProcPtr IconActionUPP;
extern IconActionUPP NewIconActionUPP(IconActionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeIconActionUPP(IconActionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeIconActionUPP(ResType theType, Handle *theIcon, void *yourDataPtr, IconActionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Handle (*IconGetterProcPtr)(ResType theType, void *yourDataPtr);
typedef IconGetterProcPtr IconGetterUPP;
extern IconGetterUPP NewIconGetterUPP(IconGetterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeIconGetterUPP(IconGetterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Handle InvokeIconGetterUPP(ResType theType, void *yourDataPtr, IconGetterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 PlotIconRefFlags;

enum {
    kPlotIconRefNormalFlags = 0,
    kPlotIconRefNoImage = 1 << 1,
    kPlotIconRefNoMask = 1 << 2,
};

typedef SInt16 IconAlignmentType;

typedef struct OpaqueIconRef *IconRef;

typedef SInt16 IconTransformType;

extern OSErr PlotIconRefInContext(CGContextRef inContext, const CGRect *inRect, IconAlignmentType inAlign, IconTransformType inTransform, const RGBColor *inLabelColor, PlotIconRefFlags inFlags, IconRef inIconRef) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

typedef UInt32 IconServicesUsageFlags;

extern OSErr GetIconRefFromFileInfo(const FSRef *inRef, UniCharCount inFileNameLength, const UniChar *inFileName, FSCatalogInfoBitmap inWhichInfo, const FSCatalogInfo *inCatalogInfo, IconServicesUsageFlags inUsageFlags, IconRef *outIconRef, SInt16 *outLabel) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern Boolean IsDataAvailableInIconRef(OSType inIconKind, IconRef inIconRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef IconFamilyResource *IconFamilyPtr;

typedef IconFamilyPtr *IconFamilyHandle;

extern OSErr ReadIconFromFSRef(const FSRef *ref, IconFamilyHandle *iconFamily) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSErr RegisterIconRefFromFSRef(OSType creator, OSType iconType, const FSRef *iconFile, IconRef *theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetIconRefFromIconFamilyPtr(const IconFamilyResource *inIconFamilyPtr, Size inSize, IconRef *outIconRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr GetIconRefFromTypeInfo(OSType inCreator, OSType inType, CFStringRef inExtension, CFStringRef inMIMEType, IconServicesUsageFlags inUsageFlags, IconRef *outIconRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean IconRefContainsCGPoint(const CGPoint *testPt, const CGRect *iconRect, IconAlignmentType align, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean IconRefIntersectsCGRect(const CGRect *testRect, const CGRect *iconRect, IconAlignmentType align, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
    large1BitMask = 'ICN#',
    large4BitData = 'icl4',
    large8BitData = 'icl8',
    small1BitMask = 'ics#',
    small4BitData = 'ics4',
    small8BitData = 'ics8',
    mini1BitMask = 'icm#',
    mini4BitData = 'icm4',
    mini8BitData = 'icm8',
};

enum {
    atNone = 0,
    atVerticalCenter = 1,
    atTop = 2,
    atBottom = 3,
    atHorizontalCenter = 4,
    atAbsoluteCenter = atVerticalCenter | atHorizontalCenter,
    atCenterTop = atTop | atHorizontalCenter,
    atCenterBottom = atBottom | atHorizontalCenter,
    atLeft = 8,
    atCenterLeft = atVerticalCenter | atLeft,
    atTopLeft = atTop | atLeft,
    atBottomLeft = atBottom | atLeft,
    atRight = 12,
    atCenterRight = atVerticalCenter | atRight,
    atTopRight = atTop | atRight,
    atBottomRight = atBottom | atRight,
};

enum {
    kAlignNode = 0,
    kAlignVerticalCenter = 1,
    kAlignTop = 2,
    kAlignBottom = 3,
    kAlignHorizontalCenter = 4,
    kAlignAbsoluteCenter = kAlignVerticalCenter | kAlignHorizontalCenter,
};

enum {
    ttNone = 0,
    ttDisabled = 1,
    ttOffline = 2,
    ttOpen = 3,
    ttLabel1 = 256,
    ttLabel2 = 512,
    ttLabel3 = 768,
    ttLabel4 = 1024,
    ttLabel5 = 1280,
    ttLabel6 = 1536,
    ttLabel7 = 1792,
    ttSelected = 16384,
    ttSelectedDisabled = ttSelected | ttDisabled,
    ttSelectedOffline = ttSelected | ttOffline,
    ttSelectedOpen = ttSelected | ttOpen,
};

enum {
    kTransformNone = 0,
};

enum {
    svLarge1Bit = 1,
    svLarge4Bit = 2,
    svLarge8Bit = 4,
    svSmall1Bit = 256,
    svSmall4Bit = 512,
    svSmall8Bit = 1024,
    svMini1Bit = 65536,
    svMini4Bit = 131072,
    svMini8Bit = 262144,
    svAllLargeData = 255,
    svAllSmallData = 65280,
    svAllMiniData = 16711680,
    svAll1BitData = 65793,
    svAll4BitData = 131586,
    svAll8BitData = 263172,
    svAllAvailableData = 16777215,
};

typedef UInt32 IconSelectorValue;

struct CIcon {
    PixMap iconPMap;
    BitMap iconMask;
    BitMap iconBMap;
    Handle iconData;
    SInt16 iconMaskData[1];
};

typedef CIcon *CIconPtr;

typedef CIconPtr *CIconHandle;

extern OSErr PlotIconID(const Rect *rect, IconAlignmentType align, IconTransformType tranform, SInt16 res_id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PlotIconMethod(const Rect *rect, IconAlignmentType align, IconTransformType transform, IconGetterUPP method, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PlotCIcon(const Rect *rect, CIconHandle icon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PlotIcon(const Rect *rect, Handle icon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PlotIconHandle(const Rect *rect, IconAlignmentType align, IconTransformType transform, Handle icon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PlotCIconHandle(const Rect *rect, IconAlignmentType align, IconTransformType transform, CIconHandle icon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PlotSICNHandle(const Rect *rect, IconAlignmentType align, IconTransformType transform, Handle icon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetIcon(SInt16 icon_id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CIconHandle GetCIcon(SInt16 icon_id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeCIcon(CIconHandle icon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconSuite(Handle *suite, SInt16 res_id, IconSelectorValue selector) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewIconSuite(Handle *suite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddIconToSuite(Handle icon_data, Handle suite, ResType type) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconFromSuite(Handle *icon_data, Handle suite, ResType type) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PlotIconSuite(const Rect *rect, IconAlignmentType align, IconTransformType transform, Handle suite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ForEachIconDo(Handle suite, IconSelectorValue selector, IconActionUPP action, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetSuiteLabel(Handle suite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSuiteLabel(Handle suite, SInt16 label) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetLabel(SInt16 label, RGBColor *label_color, Str255 label_string) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisposeIconSuite(Handle suite, Boolean dispose_data_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IconSuiteToRgn(RgnHandle rgn, const Rect *rect, IconAlignmentType align, Handle suite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IconIDToRgn(RgnHandle rgn, const Rect *rect, IconAlignmentType align, SInt16 icon_id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IconMethodToRgn(RgnHandle rgn, const Rect *rect, IconAlignmentType align, IconGetterUPP method, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PtInIconSuite(Point test_pt, const Rect *rect, IconAlignmentType align, Handle suite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PtInIconID(Point test_pt, const Rect *rect, IconAlignmentType align, SInt16 icon_id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PtInIconMethod(Point test_pt, const Rect *rect, IconAlignmentType align, IconGetterUPP method, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean RectInIconSuite(const Rect *test_rect, const Rect *rect, IconAlignmentType align, Handle suite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean RectInIconID(const Rect *test_rect, const Rect *rect, IconAlignmentType align, SInt16 icon_id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean RectInIconMethod(const Rect *test_rect, const Rect *rect, IconAlignmentType align, IconGetterUPP method, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeIconCache(Handle *cache, IconGetterUPP make_icon, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr LoadIconCache(const Rect *rect, IconAlignmentType align, IconTransformType transform, Handle cache) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconCacheData(Handle cache, void **data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetIconCacheData(Handle cache, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconCacheProc(Handle cache, IconGetterUPP *proc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetIconCacheProc(Handle cache, IconGetterUPP proc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Handle IconSuiteRef;

struct IconFamilyElement {
    OSType elementType;
    Size elementSize;
    UInt8 elementData[1];
};

struct IconFamilyResource {
    OSType resourceType;
    Size resourceSize;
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

extern OSErr IconRefToIconFamily(IconRef theIconRef, IconSelectorValue whichIcons, IconFamilyHandle *iconFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IconFamilyToIconSuite(IconFamilyHandle iconFamily, IconSelectorValue whichIcons, IconSuiteRef *iconSuite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IconSuiteToIconFamily(IconSuiteRef iconSuite, IconSelectorValue whichIcons, IconFamilyHandle *iconFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetIconFamilyData(IconFamilyHandle iconFamily, OSType iconType, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconFamilyData(IconFamilyHandle iconFamily, OSType iconType, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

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

extern OSErr PlotIconRef(const Rect *theRect, IconAlignmentType align, IconTransformType transform, IconServicesUsageFlags theIconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PtInIconRef(const Point *testPt, const Rect *iconRect, IconAlignmentType align, IconServicesUsageFlags theIconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean RectInIconRef(const Rect *testRect, const Rect *iconRect, IconAlignmentType align, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IconRefToRgn(RgnHandle theRgn, const Rect *iconRect, IconAlignmentType align, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconSizesFromIconRef(IconSelectorValue iconSelectorInput, IconSelectorValue *iconSelectorOutputPtr, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlushIconRefs(OSType creator, OSType iconType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlushIconRefsByVolume(SInt16 vRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCustomIconsEnabled(SInt16 vRefNum, Boolean enableCustomIcons) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCustomIconsEnabled(SInt16 vRefNum, Boolean *customIconsEnabled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsIconRefMaskEmpty(IconRef iconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern IconRef GetIconRefVariant(IconRef inIconRef, OSType inVariant, IconTransformType *outTransform) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RegisterIconRefFromIconFile(OSType creator, OSType iconType, const FSSpec *iconFile, IconRef *theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReadIconFile(const FSSpec *iconFile, IconFamilyHandle *iconFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr WriteIconFile(IconFamilyHandle iconFamily, const FSSpec *iconFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kAlignNone = 0,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ICONS__ */
