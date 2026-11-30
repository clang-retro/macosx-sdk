/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/FontSync*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __FONTSYNC__
#define __FONTSYNC__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ATS/ATSTypes.h>
#include <ATS/SFNTTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct FNSSysInfo FNSSysInfo;

typedef struct OpaqueFNSFontReference *FNSFontReference;

typedef struct OpaqueFNSFontProfile *FNSFontProfile;

typedef UInt32 FNSMatchOptions;

enum {
    kFNSMatchNames = 1,
    kFNSMatchTechnology = 2,
    kFNSMatchGlyphs = 4,
    kFNSMatchEncodings = 8,
    kFNSMatchQDMetrics = 16,
    kFNSMatchATSUMetrics = 32,
    kFNSMatchKerning = 64,
    kFNSMatchWSLayout = 128,
    kFNSMatchAATLayout = 256,
    kFNSMatchPrintEncoding = 512,
    kFNSMatchDefaults = 0,
};
#define kFNSMissingDataNoMatch 0x80000000U
#define kFNSMatchAll 0xFFFFFFFFU

extern FNSMatchOptions FNSMatchDefaultsGet(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 FNSObjectVersion;

enum {
    kFNSVersionDontCare = 0,
    kFNSCurSysInfoVersion = 1,
};

typedef UInt32 FNSFeatureFlags;

#pragma options align=power
struct FNSSysInfo {
    FNSObjectVersion iSysInfoVersion;
    FNSFeatureFlags oFeatures;
    FNSObjectVersion oCurRefVersion;
    FNSObjectVersion oMinRefVersion;
    FNSObjectVersion oCurProfileVersion;
    FNSObjectVersion oMinProfileVersion;
    UInt16 oFontSyncVersion;
};
#pragma options align=reset

extern void FNSSysInfoGet(FNSSysInfo *ioInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kFNSCreatorDefault = 0,
    kFNSProfileFileType = 'fnsp',
};

extern OSStatus FNSReferenceGetVersion(FNSFontReference iReference, FNSObjectVersion *oVersion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceDispose(FNSFontReference iReference) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceMatch(FNSFontReference iReference1, FNSFontReference iReference2, FNSMatchOptions iOptions, FNSMatchOptions *oFailedMatchOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceFlattenedSize(FNSFontReference iReference, ByteCount *oFlattenedSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceFlatten(FNSFontReference iReference, void *oFlatReference, ByteCount *oFlattenedSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceUnflatten(const void *iFlatReference, ByteCount iFlattenedSize, FNSFontReference *oReference) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileCreate(const FSSpec *iFile, FourCharCode iCreator, ItemCount iEstNumRefs, FNSObjectVersion iDesiredVersion, FNSFontProfile *oProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileOpen(const FSSpec *iFile, Boolean iOpenForWrite, FNSFontProfile *oProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileCreateWithFSRef(const FSRef *iParentDirectory, UniCharCount iNameLength, const UniChar *iName, FourCharCode iCreator, ItemCount iEstNumRefs, FNSObjectVersion iDesiredVersion, FNSFontProfile *oProfile) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus FNSProfileOpenWithFSRef(const FSRef *iFile, Boolean iOpenForWrite, FNSFontProfile *oProfile) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus FNSProfileGetVersion(FNSFontProfile iProfile, FNSObjectVersion *oVersion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileCompact(FNSFontProfile iProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileClose(FNSFontProfile iProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileAddReference(FNSFontProfile iProfile, FNSFontReference iReference) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileRemoveReference(FNSFontProfile iProfile, FNSFontReference iReference) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileRemoveIndReference(FNSFontProfile iProfile, UInt32 iIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileClear(FNSFontProfile iProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileCountReferences(FNSFontProfile iProfile, ItemCount *oCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileGetIndReference(FNSFontProfile iProfile, UInt32 iWhichReference, FNSFontReference *oReference) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSProfileMatchReference(FNSFontProfile iProfile, FNSFontReference iReference, FNSMatchOptions iMatchOptions, ItemCount iOutputSize, UInt32 *oIndices, ItemCount *oNumMatches) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceCreate(FMFont iFont, FNSObjectVersion iDesiredVersion, FNSFontReference *oReference) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceMatchFonts(FNSFontReference iReference, FNSMatchOptions iMatchOptions, ItemCount iOutputSize, FMFont *oFonts, ItemCount *oNumMatches) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceCreateFromFamily(FMFontFamily iFamily, FMFontStyle iStyle, FNSObjectVersion iDesiredVersion, FNSFontReference *oReference, FMFontStyle *oActualStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceMatchFamilies(FNSFontReference iReference, FNSMatchOptions iMatchOptions, ItemCount iOutputSize, FMFontFamilyInstance *oFonts, ItemCount *oNumMatches) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceGetFamilyInfo(FNSFontReference iReference, Str255 oFamilyName, ScriptCode *oFamilyNameScript, FMFontStyle *oActualStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceCountNames(FNSFontReference iReference, ItemCount *oNameCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceGetIndName(FNSFontReference iReference, ItemCount iFontNameIndex, ByteCount iMaximumNameLength, Ptr oName, ByteCount *oActualNameLength, FontNameCode *oFontNameCode, FontPlatformCode *oFontNamePlatform, FontScriptCode *oFontNameScript, FontLanguageCode *oFontNameLanguage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FNSReferenceFindName(FNSFontReference iReference, FontNameCode iFontNameCode, FontPlatformCode iFontNamePlatform, FontScriptCode iFontNameScript, FontLanguageCode iFontNameLanguage, ByteCount iMaximumNameLength, Ptr oName, ByteCount *oActualNameLength, ItemCount *oFontNameIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean FNSEnabled(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FONTSYNC__ */
