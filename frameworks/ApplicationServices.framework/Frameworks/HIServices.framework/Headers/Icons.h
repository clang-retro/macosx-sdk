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
#include <HIServices/HIShape.h>
#if !defined(__has_include) || __has_include(<LaunchServices/LaunchServices.h>)
#include <LaunchServices/LaunchServices.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <QD/Quickdraw.h>
#include <HIServices/HIShape.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CIcon CIcon;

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

typedef SInt16 IconTransformType;

extern OSErr PlotIconRefInContext(CGContextRef inContext, const CGRect *inRect, IconAlignmentType inAlign, IconTransformType inTransform, const RGBColor *inLabelColor, PlotIconRefFlags inFlags, IconRef inIconRef) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern Boolean IconRefContainsCGPoint(const CGPoint *testPt, const CGRect *iconRect, IconAlignmentType align, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean IconRefIntersectsCGRect(const CGRect *testRect, const CGRect *iconRect, IconAlignmentType align, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern HIShapeRef IconRefToHIShape(const CGRect *iconRect, IconAlignmentType align, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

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

#if !__LP64__
struct CIcon {
    PixMap iconPMap;
    BitMap iconMask;
    BitMap iconBMap;
    Handle iconData;
    SInt16 iconMaskData[1];
};
#endif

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

extern OSErr IconRefToIconFamily(IconRef theIconRef, IconSelectorValue whichIcons, IconFamilyHandle *iconFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IconFamilyToIconSuite(IconFamilyHandle iconFamily, IconSelectorValue whichIcons, IconSuiteRef *iconSuite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IconSuiteToIconFamily(IconSuiteRef iconSuite, IconSelectorValue whichIcons, IconFamilyHandle *iconFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetIconFamilyData(IconFamilyHandle iconFamily, OSType iconType, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconFamilyData(IconFamilyHandle iconFamily, OSType iconType, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PlotIconRef(const Rect *theRect, IconAlignmentType align, IconTransformType transform, IconServicesUsageFlags theIconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PtInIconRef(const Point *testPt, const Rect *iconRect, IconAlignmentType align, IconServicesUsageFlags theIconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean RectInIconRef(const Rect *testRect, const Rect *iconRect, IconAlignmentType align, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IconRefToRgn(RgnHandle theRgn, const Rect *iconRect, IconAlignmentType align, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIconSizesFromIconRef(IconSelectorValue iconSelectorInput, IconSelectorValue *iconSelectorOutputPtr, IconServicesUsageFlags iconServicesUsageFlags, IconRef theIconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsIconRefMaskEmpty(IconRef iconRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern IconRef GetIconRefVariant(IconRef inIconRef, OSType inVariant, IconTransformType *outTransform) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kAlignNone = 0,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ICONS__ */
