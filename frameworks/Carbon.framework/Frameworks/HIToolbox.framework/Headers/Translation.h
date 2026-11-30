/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Translation*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __TRANSLATION__
#define __TRANSLATION__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct FileTypeSpec FileTypeSpec;
typedef struct FileTranslationSpec FileTranslationSpec;

typedef OSType FileType;

typedef ResType ScrapType;

typedef short DocOpenMethod;

enum {
    domCannotOpen = 0,
    domNative = 1,
    domTranslateFirst = 2,
    domWildcard = 3,
};

typedef FileType TypesBlock[64];

typedef FileType *TypesBlockPtr;

typedef OptionBits TranslationAttributes;

enum {
    taDstDocNeedsResourceFork = 1,
    taDstIsAppTranslation = 2,
};

struct FileTypeSpec {
    FileType format;
    long hint;
    TranslationAttributes flags;
    OSType catInfoType;
    OSType catInfoCreator;
};

struct FileTranslationSpec {
    OSType componentSignature;
    const void *translationSystemInfo;
    FileTypeSpec src;
    FileTypeSpec dst;
};

typedef FileTranslationSpec *FileTranslationSpecArrayPtr;

typedef FileTranslationSpecArrayPtr *FileTranslationSpecArrayHandle;

extern OSErr GetFileTypesThatAppCanNativelyOpen(short appVRefNumHint, OSType appSignature, FileType *nativeTypes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ExtendFileTypeList(const FileType *originalTypeList, short numberOriginalTypes, FileType *extendedTypeList, short *numberExtendedTypes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CanDocBeOpened(const FSSpec *targetDocument, short appVRefNumHint, OSType appSignature, const FileType *nativeTypes, Boolean onlyNative, DocOpenMethod *howToOpen, FileTranslationSpec *howToTranslate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetFileTranslationPaths(const FSSpec *srcDocument, FileType dstDocType, unsigned short maxResultCount, FileTranslationSpecArrayPtr resultBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetPathFromTranslationDialog(const FSSpec *theDocument, const FSSpec *theApplication, TypesBlockPtr typeList, DocOpenMethod *howToOpen, FileTranslationSpec *howToTranslate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TranslateFile(const FSSpec *sourceDocument, const FSSpec *destinationDocument, const FileTranslationSpec *howToTranslate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDocumentKindString(short docVRefNum, OSType docType, OSType docCreator, Str63 kindString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTranslationExtensionName(const FileTranslationSpec *translationMethod, Str31 extensionName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*GetScrapDataProcPtr)(ScrapType requestedFormat, Handle dataH, void *srcDataGetterRefCon);
typedef GetScrapDataProcPtr GetScrapDataUPP;
extern GetScrapDataUPP NewGetScrapDataUPP(GetScrapDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeGetScrapDataUPP(GetScrapDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeGetScrapDataUPP(ScrapType requestedFormat, Handle dataH, void *srcDataGetterRefCon, GetScrapDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TranslateScrap(GetScrapDataUPP sourceDataGetter, void *sourceDataGetterRefCon, ScrapType destinationFormat, Handle destinationData, short progressDialogID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetTranslationAdvertisement(ComponentInstance self, PicHandle advertisement) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UpdateTranslationProgress(ComponentInstance self, short percentDone, Boolean *canceled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TRANSLATION__ */
