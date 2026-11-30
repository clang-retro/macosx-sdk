/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/TextCommon*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __TEXTCOMMON__
#define __TEXTCOMMON__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct TextEncodingRun TextEncodingRun;
typedef struct ScriptCodeRun ScriptCodeRun;

typedef UInt32 TextEncoding;

extern OSStatus GetTextEncodingFromScriptInfo(ScriptCode iTextScriptID, LangCode iTextLanguageID, RegionCode iTextRegionID, TextEncoding *oEncoding) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus GetScriptInfoFromTextEncoding(TextEncoding iEncoding, ScriptCode *oTextScriptID, LangCode *oTextLanguageID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef UInt8 *TextPtr;

typedef const UInt8 *ConstTextPtr;

typedef UniChar *UniCharArrayPtr;

typedef const UniChar *ConstUniCharArrayPtr;

typedef UniCharArrayPtr *UniCharArrayHandle;

typedef unsigned long UniCharArrayOffset;

typedef UInt32 TextEncodingBase;

typedef UInt32 TextEncodingVariant;

typedef UInt32 TextEncodingFormat;

typedef UInt32 TextEncodingNameSelector;

typedef UInt32 UCCharPropertyType;

typedef UInt32 UCCharPropertyValue;

struct TextEncodingRun {
    ByteOffset offset;
    TextEncoding textEncoding;
};

typedef TextEncodingRun *TextEncodingRunPtr;

typedef const TextEncodingRun *ConstTextEncodingRunPtr;

struct ScriptCodeRun {
    ByteOffset offset;
    ScriptCode script;
};

typedef ScriptCodeRun *ScriptCodeRunPtr;

typedef const ScriptCodeRun *ConstScriptCodeRunPtr;

enum {
    kTextEncodingMacRoman = 0,
    kTextEncodingMacJapanese = 1,
    kTextEncodingMacChineseTrad = 2,
    kTextEncodingMacKorean = 3,
    kTextEncodingMacArabic = 4,
    kTextEncodingMacHebrew = 5,
    kTextEncodingMacGreek = 6,
    kTextEncodingMacCyrillic = 7,
    kTextEncodingMacDevanagari = 9,
    kTextEncodingMacGurmukhi = 10,
    kTextEncodingMacGujarati = 11,
    kTextEncodingMacThai = 21,
    kTextEncodingMacChineseSimp = 25,
    kTextEncodingMacCentralEurRoman = 29,
    kTextEncodingMacSymbol = 33,
    kTextEncodingMacDingbats = 34,
    kTextEncodingMacTurkish = 35,
    kTextEncodingMacCroatian = 36,
    kTextEncodingMacIcelandic = 37,
    kTextEncodingMacRomanian = 38,
    kTextEncodingUnicodeDefault = 256,
    kTextEncodingUnicodeV1_1 = 257,
    kTextEncodingISO10646_1993 = 257,
    kTextEncodingUnicodeV2_0 = 259,
    kTextEncodingUnicodeV2_1 = 259,
    kTextEncodingUnicodeV3_0 = 260,
    kTextEncodingISOLatin1 = 513,
    kTextEncodingISOLatin2 = 514,
    kTextEncodingISOLatinCyrillic = 517,
    kTextEncodingISOLatinArabic = 518,
    kTextEncodingISOLatinGreek = 519,
    kTextEncodingISOLatinHebrew = 520,
    kTextEncodingISOLatin5 = 521,
    kTextEncodingDOSLatinUS = 1024,
    kTextEncodingDOSLatin1 = 1040,
    kTextEncodingDOSJapanese = 1056,
    kTextEncodingWindowsLatin1 = 1280,
    kTextEncodingWindowsANSI = 1280,
    kTextEncodingWindowsLatin2 = 1281,
    kTextEncodingWindowsCyrillic = 1282,
    kTextEncodingUS_ASCII = 1536,
    kTextEncodingISO_2022_JP = 2080,
    kTextEncodingEUC_JP = 2336,
    kTextEncodingEUC_CN = 2352,
    kTextEncodingEUC_KR = 2368,
    kTextEncodingShiftJIS = 2561,
    kTextEncodingKOI8_R = 2562,
    kTextEncodingBig5 = 2563,
    kTextEncodingMacRomanLatin1 = 2564,
    kTextEncodingHZ_GB_2312 = 2565,
    kTextEncodingMultiRun = 4095,
    kTextEncodingUnknown = 65535,
};

enum {
    kTextEncodingDefaultVariant = 0,
    kTextEncodingDefaultFormat = 0,
    kUnicode16BitFormat = 0,
    kUnicodeUTF7Format = 1,
    kUnicodeUTF8Format = 2,
    kUnicode32BitFormat = 3,
};

enum {
    kTextScriptDontCare = -128,
    kTextLanguageDontCare = -128,
    kTextRegionDontCare = -128,
};

enum {
    kTextEncodingFullName = 0,
    kTextEncodingBaseName = 1,
    kTextEncodingVariantName = 2,
    kTextEncodingFormatName = 3,
};

enum {
    kUCCharPropTypeGenlCategory = 1,
    kUCCharPropTypeCombiningClass = 2,
    kUCCharPropTypeBidiCategory = 3,
};

extern TextEncoding CreateTextEncoding(TextEncodingBase encodingBase, TextEncodingVariant encodingVariant, TextEncodingFormat encodingFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TextEncodingBase GetTextEncodingBase(TextEncoding encoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TextEncodingVariant GetTextEncodingVariant(TextEncoding encoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TextEncodingFormat GetTextEncodingFormat(TextEncoding encoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TextEncoding ResolveDefaultTextEncoding(TextEncoding encoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetTextEncodingName(TextEncoding iEncoding, TextEncodingNameSelector iNamePartSelector, RegionCode iPreferredRegion, TextEncoding iPreferredEncoding, ByteCount iOutputBufLen, ByteCount *oNameLength, RegionCode *oActualRegion, TextEncoding *oActualEncoding, TextPtr oEncodingName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UpgradeScriptInfoToTextEncoding(ScriptCode iTextScriptID, LangCode iTextLanguageID, RegionCode iRegionID, ConstStr255Param iTextFontname, TextEncoding *oEncoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RevertTextEncodingToScriptInfo(TextEncoding iEncoding, ScriptCode *oTextScriptID, LangCode *oTextLanguageID, StringPtr oTextFontname) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NearestMacTextEncodings(TextEncoding generalEncoding, TextEncoding *bestMacEncoding, TextEncoding *alternateMacEncoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCGetCharProperty(const UniChar *charPtr, UniCharCount textLength, UCCharPropertyType propType, UCCharPropertyValue *propValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TEXTCOMMON__ */
