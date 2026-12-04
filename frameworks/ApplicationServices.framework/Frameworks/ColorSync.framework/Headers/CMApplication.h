/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ColorSync/CMApplication*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CMAPPLICATION__
#define __CMAPPLICATION__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ColorSync/CMICCProfile.h>
#include <ColorSync/CMTypes.h>
#include <QD/Quickdraw.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef union CMAppleProfileHeader CMAppleProfileHeader;
typedef struct CMConcatProfileSet CMConcatProfileSet;
typedef struct NCMConcatProfileSpec NCMConcatProfileSpec;
typedef struct NCMConcatProfileSet NCMConcatProfileSet;
typedef struct CMMInfoRecord CMMInfoRecord;
typedef struct CMCWInfoRecord CMCWInfoRecord;
typedef struct CMMakeAndModel CMMakeAndModel;
typedef struct CMProfileIterateData CMProfileIterateData;
typedef struct CMMInfo CMMInfo;
typedef struct CMSearchRecord CMSearchRecord;
typedef struct CMProfileIdentifier CMProfileIdentifier;

enum {
    cmProfileIterateDataVersion1 = 65536,
    cmProfileIterateDataVersion2 = 131072,
    cmProfileIterateDataVersion3 = 196608,
};

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
union CMAppleProfileHeader {
    CM2Header cm2;
    CM4Header cm4;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMConcatProfileSet {
    UInt16 keyIndex;
    UInt16 count;
    CMProfileRef profileSet[1];
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct NCMConcatProfileSpec {
    UInt32 renderingIntent;
    UInt32 transformTag;
    CMProfileRef profile;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct NCMConcatProfileSet {
    OSType cmm;
    UInt32 flags;
    UInt32 flagsMask;
    UInt32 profileCount;
    NCMConcatProfileSpec profileSpecs[1];
};
#if __LP64__
#pragma pack(pop)
#endif

#if !__LP64__
#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMMInfoRecord {
    OSType CMMType;
    long CMMVersion;
};
#if __LP64__
#pragma pack(pop)
#endif
#endif

#if !__LP64__
#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMCWInfoRecord {
    UInt32 cmmCount;
    CMMInfoRecord cmmInfo[2];
};
#if __LP64__
#pragma pack(pop)
#endif
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMMakeAndModel {
    OSType manufacturer;
    UInt32 model;
    UInt32 serialNumber;
    UInt32 manufactureDate;
    UInt32 reserved1;
    UInt32 reserved2;
    UInt32 reserved3;
    UInt32 reserved4;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMProfileIterateData {
    UInt32 dataVersion;
    CM2Header header;
    ScriptCode code;
    Str255 name;
    CMProfileLocation location;
    UniCharCount uniCodeNameCount;
    UniChar *uniCodeName;
    unsigned char *asciiName;
    CMMakeAndModel *makeAndModel;
    CMProfileMD5Ptr digest;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMMInfo {
#if __LP64__
    unsigned long dataSize;
#else
    UInt32 dataSize;
#endif
    OSType CMMType;
    OSType CMMMfr;
    UInt32 CMMVersion;
    unsigned char ASCIIName[32];
    unsigned char ASCIIDesc[256];
    UniCharCount UniCodeNameCount;
    UniChar UniCodeName[32];
    UniCharCount UniCodeDescCount;
    UniChar UniCodeDesc[256];
};
#if __LP64__
#pragma pack(pop)
#endif

typedef OSErr (*CMProfileIterateProcPtr)(CMProfileIterateData *iterateData, void *refCon);
typedef CMProfileIterateProcPtr CMProfileIterateUPP;
extern CMProfileIterateUPP NewCMProfileIterateUPP(CMProfileIterateProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCMProfileIterateUPP(CMProfileIterateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeCMProfileIterateUPP(CMProfileIterateData *iterateData, void *refCon, CMProfileIterateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*CMMIterateProcPtr)(CMMInfo *iterateData, void *refCon);
typedef CMMIterateProcPtr CMMIterateUPP;
extern CMMIterateUPP NewCMMIterateUPP(CMMIterateProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCMMIterateUPP(CMMIterateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeCMMIterateUPP(CMMInfo *iterateData, void *refCon, CMMIterateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMNewProfile(CMProfileRef *prof, const CMProfileLocation *theProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMOpenProfile(CMProfileRef *prof, const CMProfileLocation *theProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMCloseProfile(CMProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMUpdateProfile(CMProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMCopyProfile(CMProfileRef *targetProf, const CMProfileLocation *targetLocation, CMProfileRef srcProf) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMValidateProfile(CMProfileRef prof, Boolean *valid, Boolean *preferredCMMnotfound) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetProfileLocation(CMProfileRef prof, CMProfileLocation *theProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError NCMGetProfileLocation(CMProfileRef prof, CMProfileLocation *theProfile, UInt32 *locationSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMProfileCopyICCData(CFAllocatorRef allocator, CMProfileRef prof, CFDataRef *data) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CMError CMFlattenProfile(CMProfileRef prof, UInt32 flags, CMFlattenUPP proc, void *refCon, Boolean *preferredCMMnotfound) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError NCMUnflattenProfile(CMProfileLocation *targetLocation, CMFlattenUPP proc, void *refCon, Boolean *preferredCMMnotfound) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetProfileHeader(CMProfileRef prof, CMAppleProfileHeader *header) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetProfileHeader(CMProfileRef prof, const CMAppleProfileHeader *header) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMCloneProfileRef(CMProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetProfileRefCount(CMProfileRef prof, long *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMProfileModified(CMProfileRef prof, Boolean *modified) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetProfileMD5(CMProfileRef prof, CMProfileMD5 digest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMCountProfileElements(CMProfileRef prof, UInt32 *elementCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMProfileElementExists(CMProfileRef prof, OSType tag, Boolean *found) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetProfileElement(CMProfileRef prof, OSType tag, UInt32 *elementSize, void *elementData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetProfileElement(CMProfileRef prof, OSType tag, UInt32 elementSize, const void *elementData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetProfileElementSize(CMProfileRef prof, OSType tag, UInt32 elementSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetProfileElementReference(CMProfileRef prof, OSType elementTag, OSType referenceTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetPartialProfileElement(CMProfileRef prof, OSType tag, UInt32 offset, UInt32 *byteCount, void *elementData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetPartialProfileElement(CMProfileRef prof, OSType tag, UInt32 offset, UInt32 byteCount, const void *elementData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetIndProfileElementInfo(CMProfileRef prof, UInt32 index, OSType *tag, UInt32 *elementSize, Boolean *refs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetIndProfileElement(CMProfileRef prof, UInt32 index, UInt32 *elementSize, void *elementData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMRemoveProfileElement(CMProfileRef prof, OSType tag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetScriptProfileDescription(CMProfileRef prof, Str255 name, ScriptCode *code) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetProfileDescriptions(CMProfileRef prof, char *aName, UInt32 *aCount, Str255 mName, ScriptCode *mCode, UniChar *uName, UniCharCount *uCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetProfileDescriptions(CMProfileRef prof, const char *aName, UInt32 aCount, ConstStr255Param mName, ScriptCode mCode, const UniChar *uName, UniCharCount uCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMCopyProfileLocalizedStringDictionary(CMProfileRef prof, OSType tag, CFDictionaryRef *theDict) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetProfileLocalizedStringDictionary(CMProfileRef prof, OSType tag, CFDictionaryRef theDict) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMCopyProfileLocalizedString(CMProfileRef prof, OSType tag, CFStringRef reqLocale, CFStringRef *locale, CFStringRef *str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMCopyProfileDescriptionString(CMProfileRef prof, CFStringRef *str) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CMError CMGetNamedColorInfo(CMProfileRef prof, UInt32 *deviceChannels, OSType *deviceColorSpace, OSType *PCSColorSpace, UInt32 *count, StringPtr prefix, StringPtr suffix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetNamedColorValue(CMProfileRef prof, StringPtr name, CMColor *deviceColor, CMColor *PCSColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetIndNamedColorValue(CMProfileRef prof, UInt32 index, CMColor *deviceColor, CMColor *PCSColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetNamedColorIndex(CMProfileRef prof, StringPtr name, UInt32 *index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetNamedColorName(CMProfileRef prof, UInt32 index, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError NCWNewColorWorld(CMWorldRef *cw, CMProfileRef src, CMProfileRef dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CWConcatColorWorld(CMWorldRef *cw, CMConcatProfileSet *profileSet) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError NCWConcatColorWorld(CMWorldRef *cw, NCMConcatProfileSet *profileSet, CMConcatCallBackUPP proc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetCWInfo(CMWorldRef cw, CMCWInfoRecord *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CWDisposeColorWorld(CMWorldRef cw) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CWMatchColors(CMWorldRef cw, CMColor *myColors, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CWCheckColors(CMWorldRef cw, CMColor *myColors, UInt32 count, UInt32 *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CWMatchBitmap(CMWorldRef cw, CMBitmap *bitmap, CMBitmapCallBackUPP progressProc, void *refCon, CMBitmap *matchedBitmap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CWCheckBitmap(CMWorldRef cw, const CMBitmap *bitmap, CMBitmapCallBackUPP progressProc, void *refCon, CMBitmap *resultBitmap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CWNewLinkProfile(CMProfileRef *prof, const CMProfileLocation *targetLocation, CMConcatProfileSet *profileSet) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError NCWNewLinkProfile(CMProfileRef *prof, const CMProfileLocation *targetLocation, NCMConcatProfileSet *profileSet, CMConcatCallBackUPP proc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetSystemProfile(CMProfileRef *prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetSystemProfile(const FSSpec *profileFileSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError NCMSetSystemProfile(const CMProfileLocation *profLoc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetDefaultProfileBySpace(OSType dataColorSpace, CMProfileRef *prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetDefaultProfileBySpace(OSType dataColorSpace, CMProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetDefaultProfileByUse(OSType use, CMProfileRef *prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetDefaultProfileByUse(OSType use, CMProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetProfileByAVID(CMDisplayIDType theID, CMProfileRef *prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetProfileByAVID(CMDisplayIDType theID, CMProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetColorSyncFolderSpec(short vRefNum, Boolean createFolder, short *foundVRefNum, long *foundDirID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMIterateColorSyncFolder(CMProfileIterateUPP proc, UInt32 *seed, UInt32 *count, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMLaunchControlPanel(UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMIterateCMMInfo(CMMIterateUPP proc, UInt32 *count, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetPreferredCMM(OSType *cmmType, Boolean *prefCMMnotfound) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMMakeProfile(CMProfileRef prof, CFDictionaryRef spec) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CMError CMGetPS2ColorSpace(CMProfileRef srcProf, UInt32 flags, CMFlattenUPP proc, void *refCon, Boolean *preferredCMMnotfound) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetPS2ColorRenderingIntent(CMProfileRef srcProf, UInt32 flags, CMFlattenUPP proc, void *refCon, Boolean *preferredCMMnotfound) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetPS2ColorRendering(CMProfileRef srcProf, CMProfileRef dstProf, UInt32 flags, CMFlattenUPP proc, void *refCon, Boolean *preferredCMMnotfound) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetPS2ColorRenderingVMSize(CMProfileRef srcProf, CMProfileRef dstProf, UInt32 *vmSize, Boolean *preferredCMMnotfound) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertXYZToLab(const CMColor *src, const CMXYZColor *white, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertLabToXYZ(const CMColor *src, const CMXYZColor *white, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertXYZToLuv(const CMColor *src, const CMXYZColor *white, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertLuvToXYZ(const CMColor *src, const CMXYZColor *white, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertXYZToYxy(const CMColor *src, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertYxyToXYZ(const CMColor *src, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertRGBToHLS(const CMColor *src, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertHLSToRGB(const CMColor *src, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertRGBToHSV(const CMColor *src, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertHSVToRGB(const CMColor *src, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertRGBToGray(const CMColor *src, CMColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertXYZToFixedXYZ(const CMXYZColor *src, CMFixedXYZColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertFixedXYZToXYZ(const CMFixedXYZColor *src, CMXYZColor *dst, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMConvertXYZToXYZ(const CMColor *src, const CMXYZColor *srcIlluminant, CMColor *dst, const CMXYZColor *dstIlluminant, CMChromaticAdaptation method, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    cmMatchAnyProfile = 0,
    cmMatchProfileCMMType = 1,
    cmMatchProfileClass = 2,
    cmMatchDataColorSpace = 4,
    cmMatchProfileConnectionSpace = 8,
    cmMatchManufacturer = 16,
    cmMatchModel = 32,
    cmMatchAttributes = 64,
    cmMatchProfileFlags = 128,
};

#if !__LP64__
#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMSearchRecord {
    OSType CMMType;
    OSType profileClass;
    OSType dataColorSpace;
    OSType profileConnectionSpace;
    UInt32 deviceManufacturer;
    UInt32 deviceModel;
    UInt32 deviceAttributes[2];
    UInt32 profileFlags;
    UInt32 searchMask;
    CMProfileFilterUPP filter;
};
#if __LP64__
#pragma pack(pop)
#endif
#endif

#if !__LP64__
#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMProfileIdentifier {
    CM2Header profileHeader;
    CMDateTime calibrationDate;
    UInt32 ASCIIProfileDescriptionLen;
    char ASCIIProfileDescription[1];
};
#if __LP64__
#pragma pack(pop)
#endif
#endif

typedef CMProfileIdentifier *CMProfileIdentifierPtr;

extern CMError CMNewProfileSearch(CMSearchRecord *searchSpec, void *refCon, UInt32 *count, CMProfileSearchRef *searchResult) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMUpdateProfileSearch(CMProfileSearchRef search, void *refCon, UInt32 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CMDisposeProfileSearch(CMProfileSearchRef search) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSearchGetIndProfile(CMProfileSearchRef search, UInt32 index, CMProfileRef *prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSearchGetIndProfileFileSpec(CMProfileSearchRef search, UInt32 index, FSSpec *spec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMCreateProfileIdentifier(CMProfileRef prof, CMProfileIdentifierPtr ident, UInt32 *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMProfileIdentifierFolderSearch(CMProfileIdentifierPtr ident, UInt32 *matchedCount, CMProfileSearchRef *searchResult) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMProfileIdentifierListSearch(CMProfileIdentifierPtr ident, CMProfileRef *profileList, UInt32 listSize, UInt32 *matchedCount, CMProfileRef *matchedList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError NCMBeginMatching(CMProfileRef src, CMProfileRef dst, CMMatchRef *myRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CMEndMatching(CMMatchRef myRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void NCMDrawMatchedPicture(PicHandle myPicture, CMProfileRef dst, Rect *myRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CMEnableMatchingComment(Boolean enableIt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError NCMUseProfileComment(CMProfileRef prof, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CWMatchPixMap(CMWorldRef cw, PixMap *myPixMap, CMBitmapCallBackUPP progressProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CWCheckPixMap(CMWorldRef cw, PixMap *myPixMap, CMBitmapCallBackUPP progressProc, void *refCon, BitMap *resultBitMap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetColorSyncVersion(UInt32 *version) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CWFillLookupTexture(CMWorldRef cw, UInt32 gridPoints, UInt32 format, UInt32 dataSize, void *data) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CMError CMGetGammaByAVID(CMDisplayIDType theID, CMVideoCardGamma *gamma, UInt32 *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetGammaByAVID(CMDisplayIDType theID, CMVideoCardGamma *gamma) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CMAPPLICATION__ */
