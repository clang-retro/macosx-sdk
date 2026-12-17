/*
 * NLLanguage.h: the names of the languages, and the linkage macro of
 * Natural Language. A language is a BCP 47 language tag.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Natural Language documentation.
 */
#ifndef NLLanguage_h
#define NLLanguage_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define NL_EXTERN extern "C"
#else
#define NL_EXTERN extern
#endif

typedef NSString *NLLanguage;

NL_EXTERN NLLanguage const NLLanguageUndetermined;
NL_EXTERN NLLanguage const NLLanguageAmharic;
NL_EXTERN NLLanguage const NLLanguageArabic;
NL_EXTERN NLLanguage const NLLanguageArmenian;
NL_EXTERN NLLanguage const NLLanguageBengali;
NL_EXTERN NLLanguage const NLLanguageBulgarian;
NL_EXTERN NLLanguage const NLLanguageBurmese;
NL_EXTERN NLLanguage const NLLanguageCatalan;
NL_EXTERN NLLanguage const NLLanguageCherokee;
NL_EXTERN NLLanguage const NLLanguageCroatian;
NL_EXTERN NLLanguage const NLLanguageCzech;
NL_EXTERN NLLanguage const NLLanguageDanish;
NL_EXTERN NLLanguage const NLLanguageDutch;
NL_EXTERN NLLanguage const NLLanguageEnglish;
NL_EXTERN NLLanguage const NLLanguageFinnish;
NL_EXTERN NLLanguage const NLLanguageFrench;
NL_EXTERN NLLanguage const NLLanguageGeorgian;
NL_EXTERN NLLanguage const NLLanguageGerman;
NL_EXTERN NLLanguage const NLLanguageGreek;
NL_EXTERN NLLanguage const NLLanguageGujarati;
NL_EXTERN NLLanguage const NLLanguageHebrew;
NL_EXTERN NLLanguage const NLLanguageHindi;
NL_EXTERN NLLanguage const NLLanguageHungarian;
NL_EXTERN NLLanguage const NLLanguageIcelandic;
NL_EXTERN NLLanguage const NLLanguageIndonesian;
NL_EXTERN NLLanguage const NLLanguageItalian;
NL_EXTERN NLLanguage const NLLanguageJapanese;
NL_EXTERN NLLanguage const NLLanguageKannada;
NL_EXTERN NLLanguage const NLLanguageKhmer;
NL_EXTERN NLLanguage const NLLanguageKorean;
NL_EXTERN NLLanguage const NLLanguageLao;
NL_EXTERN NLLanguage const NLLanguageMalay;
NL_EXTERN NLLanguage const NLLanguageMalayalam;
NL_EXTERN NLLanguage const NLLanguageMarathi;
NL_EXTERN NLLanguage const NLLanguageMongolian;
NL_EXTERN NLLanguage const NLLanguageNorwegian;
NL_EXTERN NLLanguage const NLLanguageOriya;
NL_EXTERN NLLanguage const NLLanguagePersian;
NL_EXTERN NLLanguage const NLLanguagePolish;
NL_EXTERN NLLanguage const NLLanguagePortuguese;
NL_EXTERN NLLanguage const NLLanguagePunjabi;
NL_EXTERN NLLanguage const NLLanguageRomanian;
NL_EXTERN NLLanguage const NLLanguageRussian;
NL_EXTERN NLLanguage const NLLanguageSimplifiedChinese;
NL_EXTERN NLLanguage const NLLanguageSinhalese;
NL_EXTERN NLLanguage const NLLanguageSlovak;
NL_EXTERN NLLanguage const NLLanguageSpanish;
NL_EXTERN NLLanguage const NLLanguageSwedish;
NL_EXTERN NLLanguage const NLLanguageTamil;
NL_EXTERN NLLanguage const NLLanguageTelugu;
NL_EXTERN NLLanguage const NLLanguageThai;
NL_EXTERN NLLanguage const NLLanguageTibetan;
NL_EXTERN NLLanguage const NLLanguageTraditionalChinese;
NL_EXTERN NLLanguage const NLLanguageTurkish;
NL_EXTERN NLLanguage const NLLanguageUkrainian;
NL_EXTERN NLLanguage const NLLanguageUrdu;
NL_EXTERN NLLanguage const NLLanguageVietnamese;

#endif
