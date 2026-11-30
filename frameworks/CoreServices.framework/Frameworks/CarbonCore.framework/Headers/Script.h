/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Script*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __SCRIPT__
#define __SCRIPT__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/IntlResources.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct DateCacheRec DateCacheRec;
typedef struct LongDateRec LongDateRec;
typedef struct NumFormatStringRec NumFormatStringRec;
typedef struct WideCharArr WideCharArr;
typedef struct NumberParts NumberParts;
typedef struct TogglePB TogglePB;
typedef struct BreakTable BreakTable;
typedef struct OffsetPair OffsetPair;
typedef struct FVector FVector;
typedef struct TokenRec TokenRec;
typedef struct TokenBlock TokenBlock;

typedef SInt16 String2DateStatus;

enum {
    smRoman = 0,
};

enum {
    smCharPunct = 0,
    smCharAscii = 1,
    smCharEuro = 7,
};

enum {
    smPunctNormal = 0,
    smPunctNumber = 256,
    smPunctSymbol = 512,
    smPunctBlank = 768,
};

enum {
    smCharLeft = 0,
    smCharRight = 8192,
};

enum {
    smCharLower = 0,
    smCharUpper = 16384,
};

enum {
    smChar1byte = 0,
    smChar2byte = 32768,
};

enum {
    smTransAscii = 0,
    smTransNative = 1,
    smTransLower = 16384,
    smTransUpper = 32768,
    smMaskAscii = 1,
    smMaskNative = 2,
    smMaskAll = -1,
};

enum {
    smScriptVersion = 0,
    smScriptMunged = 2,
    smScriptEnabled = 4,
    smScriptRight = 6,
    smScriptJust = 8,
    smScriptRedraw = 10,
    smScriptSysFond = 12,
    smScriptAppFond = 14,
    smScriptNumber = 16,
    smScriptDate = 18,
    smScriptSort = 20,
    smScriptRsvd1 = 22,
    smScriptRsvd2 = 24,
    smScriptRsvd3 = 26,
    smScriptRsvd4 = 28,
    smScriptRsvd5 = 30,
    smScriptKeys = 32,
    smScriptIcon = 34,
    smScriptPrint = 36,
    smScriptTrap = 38,
    smScriptCreator = 40,
    smScriptFile = 42,
    smScriptName = 44,
};

enum {
    smVersion = 0,
    smMunged = 2,
    smEnabled = 4,
    smBiDirect = 6,
    smFontForce = 8,
    smIntlForce = 10,
    smForced = 12,
    smDefault = 14,
    smPrint = 16,
    smSysScript = 18,
    smAppScript = 20,
    smKeyScript = 22,
    smSysRef = 24,
    smKeyCache = 26,
    smKeySwap = 28,
};

enum {
    smKCHRCache = 38,
};

enum {
    smVerbNotFound = -1,
};

enum {
    smBreakWord = 0,
    smBreakChar = 1,
    smBreakOverflow = 2,
};

enum {
    NotTruncated = 0,
    Truncated = 1,
    TruncErr = -1,
};

typedef UInt8 StyledLineBreakCode;

#if !__LP64__
struct DateCacheRec {
    SInt16 hidden[256];
};
#endif

typedef DateCacheRec *DateCachePtr;

struct LongDateRec {
    SInt16 era;
    SInt16 year;
    SInt16 month;
    SInt16 day;
    SInt16 hour;
    SInt16 minute;
    SInt16 second;
    SInt16 dayOfWeek;
    SInt16 dayOfYear;
    SInt16 weekOfYear;
    SInt16 pm;
    SInt16 res1;
    SInt16 res2;
    SInt16 res3;
};

typedef LongDateRec *LongDatePtr;

typedef SInt16 TruncCode;

typedef SInt16 JustStyleCode;

typedef SInt8 CharByteTable[256];

typedef SInt16 ScriptRunStatus;

typedef SInt16 FormatStatus;

struct NumFormatStringRec {
    Byte fLength;
    Byte fVersion;
    SignedByte data[254];
};

typedef UInt16 WideChar;

struct WideCharArr {
    SInt16 size;
    WideChar data[10];
};

struct NumberParts {
    SInt16 version;
    WideChar data[31];
    WideCharArr pePlus;
    WideCharArr peMinus;
    WideCharArr peMinusPlus;
    WideCharArr altNumTable;
    char reserved[20];
};

typedef extended80 Extended80;

typedef SInt16 ToggleResults;

typedef UInt8 LongDateField;

typedef char DateDelta;

struct TogglePB {
#if __LP64__
    long togFlags;
#else
    SInt32 togFlags;
#endif
    ResType amChars;
    ResType pmChars;
#if __LP64__
    long reserved[4];
#else
    SInt32 reserved[4];
#endif
};

enum {
    smSystemScript = -1,
};

extern void LongDateToSeconds(LongDateRec *ldatep, UInt32 *secs_outp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LongSecondsToDate(UInt32 *secs_inp, LongDateRec *ldatep) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetScriptManagerVariable(SInt16 verb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetScriptManagerVariable(SInt16 verb, SInt32 param) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetScriptVariable(SInt16 script, SInt16 verb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetScriptVariable(SInt16 script, SInt16 verb, SInt32 param) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 FontToScript(SInt16 fontnum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 FontScript(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 IntlScript(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern String2DateStatus StringToTime(Ptr textp, SInt32 len, Ptr cachep, SInt32 *lenusedp, Ptr *datetimep) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetSysDirection(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetSysDirection(SInt16 just) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InitDateCache(DateCachePtr theCache) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern String2DateStatus StringToDate(Ptr text, SInt32 length, DateCachePtr cache, SInt32 *length_used_ret, LongDatePtr date_time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean FillParseTable(CharByteTable table, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 ReplaceText(Handle base_text, Handle subst_text, Str15 key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern FormatStatus StringToExtended(Str255 string, NumFormatStringRec *formatp, NumberParts *partsp, Extended80 *xp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern FormatStatus ExtendedToString(Extended80 *xp, NumFormatStringRec *formatp, NumberParts *partsp, Str255 string) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern FormatStatus StringToFormatRec(ConstStringPtr in_string, NumberParts *partsp, NumFormatStringRec *out_string) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ToggleResults ToggleDate(LongDateTime *lsecsp, LongDateField field, DateDelta delta, SInt16 ch, TogglePB *paramsp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ScriptRunStatus FindScriptRun(Ptr textPtr, SInt32 textLen, SInt32 *lenUsedp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LowercaseText(Ptr textp, SInt16 len, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UppercaseText(Ptr textp, SInt16 len, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StripDiacritics(Ptr textp, SInt16 len, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UppercaseStripDiacritics(Ptr textp, SInt16 len, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CharacterByteType(Ptr textBuf, SInt16 textOffset, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CharacterType(Ptr textbufp, SInt16 offset, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 TransliterateText(Handle srch, Handle dsth, SInt16 target, SInt32 srcmask, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct BreakTable {
    char charTypes[256];
    SInt16 tripleLength;
    SInt16 triples[1];
};
#endif

typedef BreakTable *BreakTablePtr;

struct OffsetPair {
    SInt16 offFirst;
    SInt16 offSecond;
};

typedef OffsetPair OffsetTable[3];

struct FVector {
    SInt16 start;
    SInt16 length;
};

typedef FVector TripleInt[3];

typedef SInt16 FormatOrder[1];

typedef FormatOrder *FormatOrderPtr;

typedef Boolean (*StyleRunDirectionProcPtr)(SInt16 styleRunIndex, void *dirParam);
typedef StyleRunDirectionProcPtr StyleRunDirectionUPP;
extern StyleRunDirectionUPP NewStyleRunDirectionUPP(StyleRunDirectionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeStyleRunDirectionUPP(StyleRunDirectionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeStyleRunDirectionUPP(SInt16 styleRunIndex, void *dirParam, StyleRunDirectionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 ScriptTokenType;

typedef ScriptTokenType DelimType[2];

typedef ScriptTokenType CommentType[4];

struct TokenRec {
    ScriptTokenType theToken;
    Ptr position;
#if __LP64__
    long length;
#else
    SInt32 length;
#endif
    StringPtr stringPosition;
};

typedef TokenRec *TokenRecPtr;

struct TokenBlock {
    Ptr source;
#if __LP64__
    long sourceLength;
#else
    SInt32 sourceLength;
#endif
    Ptr tokenList;
#if __LP64__
    long tokenLength;
#else
    SInt32 tokenLength;
#endif
#if __LP64__
    long tokenCount;
#else
    SInt32 tokenCount;
#endif
    Ptr stringList;
#if __LP64__
    long stringLength;
#else
    SInt32 stringLength;
#endif
#if __LP64__
    long stringCount;
#else
    SInt32 stringCount;
#endif
    Boolean doString;
    Boolean doAppend;
    Boolean doAlphanumeric;
    Boolean doNest;
    ScriptTokenType leftDelims[2];
    ScriptTokenType rightDelims[2];
    ScriptTokenType leftComment[4];
    ScriptTokenType rightComment[4];
    ScriptTokenType escapeCode;
    ScriptTokenType decimalCode;
    Handle itlResource;
#if __LP64__
    long reserved[8];
#else
    SInt32 reserved[8];
#endif
};

typedef TokenBlock *TokenBlockPtr;

typedef SInt8 TokenResults;

enum {
    tokenOK = 0,
    tokenOverflow = 1,
    stringOverflow = 2,
    badDelim = 3,
    badEnding = 4,
    crash = 5,
};

enum {
    tokenUnknown = 0,
    tokenWhite = 1,
    tokenLeftLit = 2,
    tokenRightLit = 3,
    tokenAlpha = 4,
    tokenNumeric = 5,
    tokenNewLine = 6,
    tokenLeftComment = 7,
    tokenRightComment = 8,
    tokenLiteral = 9,
    tokenEscape = 10,
    tokenAltNum = 11,
    tokenRealNum = 12,
    tokenAltReal = 13,
    tokenReserve1 = 14,
    tokenReserve2 = 15,
    tokenLeftParen = 16,
    tokenRightParen = 17,
    tokenLeftBracket = 18,
    tokenRightBracket = 19,
    tokenLeftCurly = 20,
    tokenRightCurly = 21,
    tokenLeftEnclose = 22,
    tokenRightEnclose = 23,
    tokenPlus = 24,
    tokenMinus = 25,
    tokenAsterisk = 26,
    tokenDivide = 27,
    tokenPlusMinus = 28,
    tokenSlash = 29,
    tokenBackSlash = 30,
    tokenLess = 31,
    tokenGreat = 32,
    tokenEqual = 33,
    tokenLessEqual2 = 34,
    tokenLessEqual1 = 35,
    tokenGreatEqual2 = 36,
    tokenGreatEqual1 = 37,
    token2Equal = 38,
    tokenColonEqual = 39,
    tokenNotEqual = 40,
    tokenLessGreat = 41,
    tokenExclamEqual = 42,
    tokenExclam = 43,
    tokenTilde = 44,
    tokenComma = 45,
    tokenPeriod = 46,
    tokenLeft2Quote = 47,
    tokenRight2Quote = 48,
    tokenLeft1Quote = 49,
    tokenRight1Quote = 50,
    token2Quote = 51,
    token1Quote = 52,
    tokenSemicolon = 53,
    tokenPercent = 54,
    tokenCaret = 55,
    tokenUnderline = 56,
    tokenAmpersand = 57,
    tokenAtSign = 58,
    tokenBar = 59,
    tokenQuestion = 60,
    tokenPi = 61,
    tokenRoot = 62,
    tokenSigma = 63,
    tokenIntegral = 64,
    tokenMicro = 65,
    tokenLeftSingGuillemet = 66,
    tokenRightSingGuillemet = 67,
    tokenLeftDoubleGuillemet = 68,
    tokenRightDoubleGuillemet = 69,
    tokenEmpty = -1,
    delimPad = -2,
};

extern void FindWordBreaks(Ptr textPtr, SInt16 textLength, SInt16 offset, Boolean leadingEdge, BreakTablePtr breaks, OffsetTable offsets, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TokenResults IntlTokenize(TokenBlockPtr tokenParam) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 ScriptOrder(ScriptCode script1, ScriptCode script2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LanguageOrder(LangCode language1, LangCode language2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 StringOrder(ConstStr255Param aStr, ConstStr255Param bStr, ScriptCode aScript, ScriptCode bScript, LangCode aLang, LangCode bLang) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 TextOrder(const void *aPtr, const void *bPtr, SInt16 aLen, SInt16 bLen, ScriptCode aScript, ScriptCode bScript, LangCode aLang, LangCode bLang) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CompareText(const void *aPtr, const void *bPtr, SInt16 aLen, SInt16 bLen, Handle itl2Handle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 IdenticalText(const void *aPtr, const void *bPtr, SInt16 aLen, SInt16 bLen, Handle itl2Handle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CompareString(ConstStr255Param aStr, ConstStr255Param bStr, Handle itl2Handle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 IdenticalString(ConstStr255Param aStr, ConstStr255Param bStr, Handle itl2Handle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern FormatStatus FormatRecToString(const NumFormatStringRec *myCanonical, const NumberParts *partsTable, Str255 outString, TripleInt positions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 ValidDate(LongDateRec *date, SInt32 flags, LongDateTime *newSecs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    smTruncEnd = 0,
    smTruncMiddle = 16384,
    truncEnd = 0,
    truncMiddle = 16384,
};

enum {
    smNotTruncated = 0,
    smTruncated = 1,
    smTruncErr = -1,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SCRIPT__ */
