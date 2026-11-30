/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/LangAnalysis/LanguageAnalysis*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __LANGUAGEANALYSIS__
#define __LANGUAGEANALYSIS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <CoreServices/CoreServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct LAMorphemeRec LAMorphemeRec;
typedef struct LAMorphemesArray LAMorphemesArray;

typedef struct OpaqueLAEnvironmentRef *LAEnvironmentRef;

typedef struct OpaqueLAContextRef *LAContextRef;

typedef AEKeyword LAPropertyKey;

typedef DescType LAPropertyType;

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct LAMorphemeRec {
#if __LP64__
    UInt32 sourceTextLength;
#else
    ByteCount sourceTextLength;
#endif
    LogicalAddress sourceTextPtr;
#if __LP64__
    UInt32 morphemeTextLength;
#else
    ByteCount morphemeTextLength;
#endif
    LogicalAddress morphemeTextPtr;
    UInt32 partOfSpeech;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct LAMorphemesArray {
    ItemCount morphemesCount;
#if __LP64__
    UInt32 processedTextLength;
#else
    ByteCount processedTextLength;
#endif
#if __LP64__
    UInt32 morphemesTextLength;
#else
    ByteCount morphemesTextLength;
#endif
    LAMorphemeRec morphemes[1];
};
#if __LP64__
#pragma pack(pop)
#endif

typedef LAMorphemesArray *LAMorphemesArrayPtr;

typedef AERecord LAMorphemeBundle;

typedef AERecord LAMorphemePath;

typedef AERecord LAMorpheme;

typedef AERecord LAHomograph;

enum {
    kLAMorphemesArrayVersion = 0,
};

enum {
    kLAEndOfSourceTextMask = 1,
};

enum {
    keyAELAMorphemeBundle = 'lmfb',
    keyAELAMorphemePath = 'lmfp',
    keyAELAMorpheme = 'lmfn',
    keyAELAHomograph = 'lmfh',
};

enum {
    typeLAMorphemeBundle = 'reco',
    typeLAMorphemePath = 'reco',
    typeLAMorpheme = 'list',
    typeLAHomograph = 'list',
};

enum {
    keyAEMorphemePartOfSpeechCode = 'lamc',
    keyAEMorphemeTextRange = 'lamt',
};

enum {
    kLADefaultEdge = 0,
    kLAFreeEdge = 1,
    kLAIncompleteEdge = 2,
};

enum {
    kLAAllMorphemes = 0,
};

extern UInt32 LALibraryVersion(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LATextToMorphemes(LAContextRef context, TextEncoding preferedEncoding, ByteCount textLength, ConstLogicalAddress sourceText, ByteCount bufferSize, OptionBits convertFlags, UInt32 structureVersion, ByteCount *acceptedLength, LAMorphemesArrayPtr resultBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAOpenAnalysisContext(LAEnvironmentRef environ, LAContextRef *context) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LACloseAnalysisContext(LAContextRef context) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAGetEnvironmentList(UInt32 maxCount, UInt32 *actualCount, LAEnvironmentRef environmentList[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAGetEnvironmentName(LAEnvironmentRef environment, Str63 environmentName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAGetEnvironmentRef(ConstStr63Param targetEnvironmentName, LAEnvironmentRef *environment) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LACreateCustomEnvironment(LAEnvironmentRef baseEnvironment, ConstStr63Param newEnvironmentName, Boolean persistent, LAEnvironmentRef *newEnvironment) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LADeleteCustomEnvironment(LAEnvironmentRef environment) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAOpenDictionary(LAEnvironmentRef environ, const FSSpec *dictionary) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LACloseDictionary(LAEnvironmentRef environ, const FSSpec *dictionary) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAListAvailableDictionaries(LAEnvironmentRef environ, ItemCount maxCount, ItemCount *actualCount, FSSpec dictionaryList[], Boolean opened[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAAddNewWord(LAEnvironmentRef environ, const FSSpec *dictionary, const AEDesc *dataList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAMorphemeAnalysis(LAContextRef context, ConstUniCharArrayPtr text, UniCharCount textLength, LAMorphemePath *leadingPath, LAMorphemePath *trailingPath, ItemCount pathCount, LAMorphemeBundle *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAContinuousMorphemeAnalysis(LAContextRef context, ConstUniCharArrayPtr text, UniCharCount textLength, Boolean incrementalText, LAMorphemePath *leadingPath, LAMorphemePath *trailingPath, Boolean *modified) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAGetMorphemes(LAContextRef context, LAMorphemePath *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAShiftMorphemes(LAContextRef context, ItemCount morphemeCount, LAMorphemePath *path, UniCharCount *shiftedLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LAResetAnalysis(LAContextRef context) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __LANGUAGEANALYSIS__ */
