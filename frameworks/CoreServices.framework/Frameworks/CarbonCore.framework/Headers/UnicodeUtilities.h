/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/UnicodeUtilities*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __UNICODEUTILITIES__
#define __UNICODEUTILITIES__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/MacLocales.h>
#include <CarbonCore/TextCommon.h>
#include <CoreFoundation/CFString.h>
#include <CoreFoundation/CFDate.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct UCKeyStateRecord UCKeyStateRecord;
typedef struct UCKeyStateEntryTerminal UCKeyStateEntryTerminal;
typedef struct UCKeyStateEntryRange UCKeyStateEntryRange;
typedef struct UCKeyboardTypeHeader UCKeyboardTypeHeader;
typedef struct UCKeyboardLayout UCKeyboardLayout;
typedef struct UCKeyLayoutFeatureInfo UCKeyLayoutFeatureInfo;
typedef struct UCKeyModifiersToTableNum UCKeyModifiersToTableNum;
typedef struct UCKeyToCharTableIndex UCKeyToCharTableIndex;
typedef struct UCKeyStateRecordsIndex UCKeyStateRecordsIndex;
typedef struct UCKeyStateTerminators UCKeyStateTerminators;
typedef struct UCKeySequenceDataIndex UCKeySequenceDataIndex;

typedef UInt16 UCKeyCharSeq;

struct UCKeyStateRecord {
    UCKeyCharSeq stateZeroCharData;
    UInt16 stateZeroNextState;
    UInt16 stateEntryCount;
    UInt16 stateEntryFormat;
    UInt32 stateEntryData[1];
};

struct UCKeyStateEntryTerminal {
    UInt16 curState;
    UCKeyCharSeq charData;
};

struct UCKeyStateEntryRange {
    UInt16 curStateStart;
    UInt8 curStateRange;
    UInt8 deltaMultiplier;
    UCKeyCharSeq charData;
    UInt16 nextState;
};

struct UCKeyboardTypeHeader {
    UInt32 keyboardTypeFirst;
    UInt32 keyboardTypeLast;
    ByteOffset keyModifiersToTableNumOffset;
    ByteOffset keyToCharTableIndexOffset;
    ByteOffset keyStateRecordsIndexOffset;
    ByteOffset keyStateTerminatorsOffset;
    ByteOffset keySequenceDataIndexOffset;
};

struct UCKeyboardLayout {
    UInt16 keyLayoutHeaderFormat;
    UInt16 keyLayoutDataVersion;
    ByteOffset keyLayoutFeatureInfoOffset;
    ItemCount keyboardTypeCount;
    UCKeyboardTypeHeader keyboardTypeList[1];
};

struct UCKeyLayoutFeatureInfo {
    UInt16 keyLayoutFeatureInfoFormat;
    UInt16 reserved;
    UniCharCount maxOutputStringLength;
};

struct UCKeyModifiersToTableNum {
    UInt16 keyModifiersToTableNumFormat;
    UInt16 defaultTableNum;
    ItemCount modifiersCount;
    UInt8 tableNum[1];
};

struct UCKeyToCharTableIndex {
    UInt16 keyToCharTableIndexFormat;
    UInt16 keyToCharTableSize;
    ItemCount keyToCharTableCount;
    ByteOffset keyToCharTableOffsets[1];
};

struct UCKeyStateRecordsIndex {
    UInt16 keyStateRecordsIndexFormat;
    UInt16 keyStateRecordCount;
    ByteOffset keyStateRecordOffsets[1];
};

struct UCKeyStateTerminators {
    UInt16 keyStateTerminatorsFormat;
    UInt16 keyStateTerminatorCount;
    UCKeyCharSeq keyStateTerminators[1];
};

struct UCKeySequenceDataIndex {
    UInt16 keySequenceDataIndexFormat;
    UInt16 charSequenceCount;
    UInt16 charSequenceOffsets[1];
};

enum {
    kUCKeyOutputStateIndexMask = 16384,
    kUCKeyOutputSequenceIndexMask = 32768,
    kUCKeyOutputTestForIndexMask = 49152,
    kUCKeyOutputGetIndexMask = 16383,
};

enum {
    kUCKeyStateEntryTerminalFormat = 1,
    kUCKeyStateEntryRangeFormat = 2,
};

enum {
    kUCKeyLayoutHeaderFormat = 4098,
    kUCKeyLayoutFeatureInfoFormat = 8193,
    kUCKeyModifiersToTableNumFormat = 12289,
    kUCKeyToCharTableIndexFormat = 16385,
    kUCKeyStateRecordsIndexFormat = 20481,
    kUCKeyStateTerminatorsFormat = 24577,
    kUCKeySequenceDataIndexFormat = 28673,
};

enum {
    kUCKeyActionDown = 0,
    kUCKeyActionUp = 1,
    kUCKeyActionAutoKey = 2,
    kUCKeyActionDisplay = 3,
};

enum {
    kUCKeyTranslateNoDeadKeysBit = 0,
    kUCKeyTranslateNoDeadKeysMask = 1 << kUCKeyTranslateNoDeadKeysBit,
};

extern OSStatus UCKeyTranslate(const UCKeyboardLayout *keyLayoutPtr, UInt16 virtualKeyCode, UInt16 keyAction, UInt32 modifierKeyState, UInt32 keyboardType, OptionBits keyTranslateOptions, UInt32 *deadKeyState, UniCharCount maxStringLength, UniCharCount *actualStringLength, UniChar unicodeString[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueCollatorRef *CollatorRef;

typedef UInt32 UCCollateOptions;

typedef UInt32 UCCollationValue;

enum {
    kUCCollateComposeInsensitiveMask = 1 << 1,
    kUCCollateWidthInsensitiveMask = 1 << 2,
    kUCCollateCaseInsensitiveMask = 1 << 3,
    kUCCollateDiacritInsensitiveMask = 1 << 4,
    kUCCollatePunctuationSignificantMask = 1 << 15,
    kUCCollateDigitsOverrideMask = 1 << 16,
    kUCCollateDigitsAsNumberMask = 1 << 17,
};

enum {
    kUCCollateStandardOptions = kUCCollateComposeInsensitiveMask | kUCCollateWidthInsensitiveMask,
};

enum {
    kUCCollateTypeHFSExtended = 1,
};

enum {
    kUCCollateTypeSourceMask = 255,
    kUCCollateTypeShiftBits = 24,
};

enum {
    kUCCollateTypeMask = kUCCollateTypeSourceMask << kUCCollateTypeShiftBits,
};

extern OSStatus UCCreateCollator(LocaleRef locale, LocaleOperationVariant opVariant, UCCollateOptions options, CollatorRef *collatorRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCGetCollationKey(CollatorRef collatorRef, const UniChar *textPtr, UniCharCount textLength, ItemCount maxKeySize, ItemCount *actualKeySize, UCCollationValue collationKey[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCCompareCollationKeys(const UCCollationValue *key1Ptr, ItemCount key1Length, const UCCollationValue *key2Ptr, ItemCount key2Length, Boolean *equivalent, SInt32 *order) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCCompareText(CollatorRef collatorRef, const UniChar *text1Ptr, UniCharCount text1Length, const UniChar *text2Ptr, UniCharCount text2Length, Boolean *equivalent, SInt32 *order) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCDisposeCollator(CollatorRef *collatorRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCCompareTextDefault(UCCollateOptions options, const UniChar *text1Ptr, UniCharCount text1Length, const UniChar *text2Ptr, UniCharCount text2Length, Boolean *equivalent, SInt32 *order) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCCompareTextNoLocale(UCCollateOptions options, const UniChar *text1Ptr, UniCharCount text1Length, const UniChar *text2Ptr, UniCharCount text2Length, Boolean *equivalent, SInt32 *order) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueTextBreakLocatorRef *TextBreakLocatorRef;

typedef UInt32 UCTextBreakType;

enum {
    kUCTextBreakCharMask = 1 << 0,
    kUCTextBreakClusterMask = 1 << 2,
    kUCTextBreakWordMask = 1 << 4,
    kUCTextBreakLineMask = 1 << 6,
};

typedef UInt32 UCTextBreakOptions;

enum {
    kUCTextBreakLeadingEdgeMask = 1 << 0,
    kUCTextBreakGoBackwardsMask = 1 << 1,
    kUCTextBreakIterateMask = 1 << 2,
};

extern OSStatus UCCreateTextBreakLocator(LocaleRef locale, LocaleOperationVariant opVariant, UCTextBreakType breakTypes, TextBreakLocatorRef *breakRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCFindTextBreak(TextBreakLocatorRef breakRef, UCTextBreakType breakType, UCTextBreakOptions options, const UniChar *textPtr, UniCharCount textLength, UniCharArrayOffset startOffset, UniCharArrayOffset *breakOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCDisposeTextBreakLocator(TextBreakLocatorRef *breakRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueUCTypeSelectRef *UCTypeSelectRef;

typedef SInt32 UCTypeSelectOptions;

typedef UInt16 UCTSWalkDirection;

enum {
    kUCTSDirectionNext = 0,
    kUCTSDirectionPrevious = 1,
};

typedef Boolean (*IndexToUCStringProcPtr)(UInt32 index, void *listDataPtr, void *refcon, CFStringRef *outString, UCTypeSelectOptions *tsOptions);
typedef IndexToUCStringProcPtr IndexToUCStringUPP;
extern IndexToUCStringUPP NewIndexToUCStringUPP(IndexToUCStringProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeIndexToUCStringUPP(IndexToUCStringUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeIndexToUCStringUPP(UInt32 index, void *listDataPtr, void *refcon, CFStringRef *outString, UCTypeSelectOptions *tsOptions, IndexToUCStringUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCTypeSelectCreateSelector(LocaleRef locale, LocaleOperationVariant opVariant, UCCollateOptions options, UCTypeSelectRef *newSelector) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus UCTypeSelectFlushSelectorData(UCTypeSelectRef ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCTypeSelectReleaseSelector(UCTypeSelectRef *ref) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean UCTypeSelectWouldResetBuffer(UCTypeSelectRef inRef, CFStringRef inText, double inEventTime) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus UCTypeSelectAddKeyToSelector(UCTypeSelectRef inRef, CFStringRef inText, double inEventTime, Boolean *updateFlag) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus UCTypeSelectCompare(UCTypeSelectRef ref, CFStringRef inText, SInt32 *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCTypeSelectFindItem(UCTypeSelectRef ref, UInt32 listSize, void *listDataPtr, void *refcon, IndexToUCStringUPP userUPP, UInt32 *closestItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCTypeSelectWalkList(UCTypeSelectRef ref, CFStringRef currSelect, UCTSWalkDirection direction, UInt32 listSize, void *listDataPtr, void *refcon, IndexToUCStringUPP userUPP, UInt32 *closestItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __UNICODEUTILITIES__ */
