/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ATS/SFNTTypes*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __SFNTTYPES__
#define __SFNTTYPES__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef UInt32 FontNameCode;

typedef UInt32 FontPlatformCode;

typedef UInt32 FontScriptCode;

typedef UInt32 FontLanguageCode;

enum {
    kFontCopyrightName = 0,
    kFontFamilyName = 1,
    kFontStyleName = 2,
    kFontUniqueName = 3,
    kFontFullName = 4,
    kFontVersionName = 5,
    kFontPostscriptName = 6,
    kFontTrademarkName = 7,
    kFontManufacturerName = 8,
    kFontDesignerName = 9,
    kFontDescriptionName = 10,
    kFontVendorURLName = 11,
    kFontDesignerURLName = 12,
    kFontLicenseDescriptionName = 13,
    kFontLicenseInfoURLName = 14,
    kFontLastReservedName = 255,
};

#define kFontNoNameCode 0xFFFFFFFFU
#define kFontNoPlatformCode 0xFFFFFFFFU
#define kFontNoScriptCode 0xFFFFFFFFU
#define kFontNoLanguageCode 0xFFFFFFFFU

enum {
    kFontUnicodePlatform = 0,
    kFontMacintoshPlatform = 1,
    kFontReservedPlatform = 2,
    kFontMicrosoftPlatform = 3,
    kFontCustomPlatform = 4,
};

enum {
    kFontUnicodeDefaultSemantics = 0,
    kFontUnicodeV1_1Semantics = 1,
    kFontISO10646_1993Semantics = 2,
    kFontUnicodeV2_0BMPOnlySemantics = 3,
    kFontUnicodeV2_0FullCoverageSemantics = 4,
    kFontUnicodeV4_0VariationSequenceSemantics = 5,
    kFontUnicode_FullRepertoire = 6,
};

enum {
    kFontRomanScript = 0,
    kFontJapaneseScript = 1,
    kFontTraditionalChineseScript = 2,
    kFontChineseScript = 2,
    kFontKoreanScript = 3,
    kFontArabicScript = 4,
    kFontHebrewScript = 5,
    kFontGreekScript = 6,
    kFontCyrillicScript = 7,
    kFontRussian = 7,
    kFontRSymbolScript = 8,
    kFontDevanagariScript = 9,
    kFontGurmukhiScript = 10,
    kFontGujaratiScript = 11,
    kFontOriyaScript = 12,
    kFontBengaliScript = 13,
    kFontTamilScript = 14,
    kFontTeluguScript = 15,
    kFontKannadaScript = 16,
    kFontMalayalamScript = 17,
    kFontSinhaleseScript = 18,
    kFontBurmeseScript = 19,
    kFontKhmerScript = 20,
    kFontThaiScript = 21,
    kFontLaotianScript = 22,
    kFontGeorgianScript = 23,
    kFontArmenianScript = 24,
    kFontSimpleChineseScript = 25,
    kFontTibetanScript = 26,
    kFontMongolianScript = 27,
    kFontGeezScript = 28,
    kFontEthiopicScript = 28,
    kFontAmharicScript = 28,
    kFontSlavicScript = 29,
    kFontEastEuropeanRomanScript = 29,
    kFontVietnameseScript = 30,
    kFontExtendedArabicScript = 31,
    kFontSindhiScript = 31,
    kFontUninterpretedScript = 32,
};

enum {
    kFontMicrosoftSymbolScript = 0,
    kFontMicrosoftStandardScript = 1,
    kFontMicrosoftUCS4Script = 10,
};

enum {
    kFontCustom8BitScript = 0,
    kFontCustom816BitScript = 1,
    kFontCustom16BitScript = 2,
};

enum {
    kFontEnglishLanguage = 0,
    kFontFrenchLanguage = 1,
    kFontGermanLanguage = 2,
    kFontItalianLanguage = 3,
    kFontDutchLanguage = 4,
    kFontSwedishLanguage = 5,
    kFontSpanishLanguage = 6,
    kFontDanishLanguage = 7,
    kFontPortugueseLanguage = 8,
    kFontNorwegianLanguage = 9,
    kFontHebrewLanguage = 10,
    kFontJapaneseLanguage = 11,
    kFontArabicLanguage = 12,
    kFontFinnishLanguage = 13,
    kFontGreekLanguage = 14,
    kFontIcelandicLanguage = 15,
    kFontMalteseLanguage = 16,
    kFontTurkishLanguage = 17,
    kFontCroatianLanguage = 18,
    kFontTradChineseLanguage = 19,
    kFontUrduLanguage = 20,
    kFontHindiLanguage = 21,
    kFontThaiLanguage = 22,
    kFontKoreanLanguage = 23,
    kFontLithuanianLanguage = 24,
    kFontPolishLanguage = 25,
    kFontHungarianLanguage = 26,
    kFontEstonianLanguage = 27,
    kFontLettishLanguage = 28,
    kFontLatvianLanguage = 28,
    kFontSaamiskLanguage = 29,
    kFontLappishLanguage = 29,
    kFontFaeroeseLanguage = 30,
    kFontFarsiLanguage = 31,
    kFontPersianLanguage = 31,
    kFontRussianLanguage = 32,
    kFontSimpChineseLanguage = 33,
    kFontFlemishLanguage = 34,
    kFontIrishLanguage = 35,
    kFontAlbanianLanguage = 36,
    kFontRomanianLanguage = 37,
    kFontCzechLanguage = 38,
    kFontSlovakLanguage = 39,
    kFontSlovenianLanguage = 40,
    kFontYiddishLanguage = 41,
    kFontSerbianLanguage = 42,
    kFontMacedonianLanguage = 43,
    kFontBulgarianLanguage = 44,
    kFontUkrainianLanguage = 45,
    kFontByelorussianLanguage = 46,
    kFontUzbekLanguage = 47,
    kFontKazakhLanguage = 48,
    kFontAzerbaijaniLanguage = 49,
    kFontAzerbaijanArLanguage = 50,
    kFontArmenianLanguage = 51,
    kFontGeorgianLanguage = 52,
    kFontMoldavianLanguage = 53,
    kFontKirghizLanguage = 54,
    kFontTajikiLanguage = 55,
    kFontTurkmenLanguage = 56,
    kFontMongolianLanguage = 57,
    kFontMongolianCyrLanguage = 58,
    kFontPashtoLanguage = 59,
    kFontKurdishLanguage = 60,
    kFontKashmiriLanguage = 61,
    kFontSindhiLanguage = 62,
    kFontTibetanLanguage = 63,
    kFontNepaliLanguage = 64,
    kFontSanskritLanguage = 65,
    kFontMarathiLanguage = 66,
    kFontBengaliLanguage = 67,
    kFontAssameseLanguage = 68,
    kFontGujaratiLanguage = 69,
    kFontPunjabiLanguage = 70,
    kFontOriyaLanguage = 71,
    kFontMalayalamLanguage = 72,
    kFontKannadaLanguage = 73,
    kFontTamilLanguage = 74,
    kFontTeluguLanguage = 75,
    kFontSinhaleseLanguage = 76,
    kFontBurmeseLanguage = 77,
    kFontKhmerLanguage = 78,
    kFontLaoLanguage = 79,
    kFontVietnameseLanguage = 80,
    kFontIndonesianLanguage = 81,
    kFontTagalogLanguage = 82,
    kFontMalayRomanLanguage = 83,
    kFontMalayArabicLanguage = 84,
    kFontAmharicLanguage = 85,
    kFontTigrinyaLanguage = 86,
    kFontGallaLanguage = 87,
    kFontOromoLanguage = 87,
    kFontSomaliLanguage = 88,
    kFontSwahiliLanguage = 89,
    kFontRuandaLanguage = 90,
    kFontRundiLanguage = 91,
    kFontChewaLanguage = 92,
    kFontMalagasyLanguage = 93,
    kFontEsperantoLanguage = 94,
    kFontWelshLanguage = 128,
    kFontBasqueLanguage = 129,
    kFontCatalanLanguage = 130,
    kFontLatinLanguage = 131,
    kFontQuechuaLanguage = 132,
    kFontGuaraniLanguage = 133,
    kFontAymaraLanguage = 134,
    kFontTatarLanguage = 135,
    kFontUighurLanguage = 136,
    kFontDzongkhaLanguage = 137,
    kFontJavaneseRomLanguage = 138,
    kFontSundaneseRomLanguage = 139,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SFNTTYPES__ */
