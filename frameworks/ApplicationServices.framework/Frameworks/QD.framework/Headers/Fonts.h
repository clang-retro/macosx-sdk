/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/Fonts*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __FONTS__
#define __FONTS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ATS/ATSTypes.h>
#include <QD/Quickdraw.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct FMetricRec FMetricRec;
typedef struct FamRec FamRec;
typedef struct WidthTable WidthTable;
typedef struct FMInput FMInput;
typedef struct FMOutput FMOutput;
typedef struct FontRec FontRec;

extern OSStatus FMCreateFontFamilyIterator(const FMFilter *iFilter, void *iRefCon, OptionBits iOptions, FMFontFamilyIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMDisposeFontFamilyIterator(FMFontFamilyIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMResetFontFamilyIterator(const FMFilter *iFilter, void *iRefCon, OptionBits iOptions, FMFontFamilyIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetNextFontFamily(FMFontFamilyIterator *ioIterator, FMFontFamily *oFontFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMCreateFontIterator(const FMFilter *iFilter, void *iRefCon, OptionBits iOptions, FMFontIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMDisposeFontIterator(FMFontIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMResetFontIterator(const FMFilter *iFilter, void *iRefCon, OptionBits iOptions, FMFontIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetNextFont(FMFontIterator *ioIterator, FMFont *oFont) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMCreateFontFamilyInstanceIterator(FMFontFamily iFontFamily, FMFontFamilyInstanceIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMDisposeFontFamilyInstanceIterator(FMFontFamilyInstanceIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMResetFontFamilyInstanceIterator(FMFontFamily iFontFamily, FMFontFamilyInstanceIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetNextFontFamilyInstance(FMFontFamilyInstanceIterator *ioIterator, FMFont *oFont, FMFontStyle *oStyle, FMFontSize *oSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern FMFontFamily FMGetFontFamilyFromName(ConstStr255Param iName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontFamilyName(FMFontFamily iFontFamily, Str255 oName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontFamilyTextEncoding(FMFontFamily iFontFamily, TextEncoding *oTextEncoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontFamilyGeneration(FMFontFamily iFontFamily, FMGeneration *oGeneration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontFormat(FMFont iFont, FourCharCode *oFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontTableDirectory(FMFont iFont, ByteCount iLength, void *iBuffer, ByteCount *oActualLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontTable(FMFont iFont, FourCharCode iTag, ByteOffset iOffset, ByteCount iLength, void *iBuffer, ByteCount *oActualLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontGeneration(FMFont iFont, FMGeneration *oGeneration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontContainer(FMFont iFont, FSSpec *oFontContainer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontFromFontFamilyInstance(FMFontFamily iFontFamily, FMFontStyle iStyle, FMFont *oFont, FMFontStyle *oIntrinsicStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontFamilyInstanceFromFont(FMFont iFont, FMFontFamily *oFontFamily, FMFontStyle *oStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ATSFontRef FMGetATSFontRefFromFont(FMFont iFont) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ATSFontFamilyRef FMGetATSFontFamilyRefFromFontFamily(FMFontFamily iFamily) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern FMFont FMGetFontFromATSFontRef(ATSFontRef iFont) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern FMFontFamily FMGetFontFamilyFromATSFontFamilyRef(ATSFontFamilyRef iFamily) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus FMActivateFonts(const FSSpec *iFontContainer, const FMFilter *iFilter, void *iRefCon, OptionBits iOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMDeactivateFonts(const FSSpec *iFontContainer, const FMFilter *iFilter, void *iRefCon, OptionBits iOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern FMGeneration FMGetGeneration(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FMGetFontContainerFromFontFamilyInstance(FMFontFamily iFontFamily, FMFontStyle iStyle, FMFontSize iFontSize, FSSpec *oFontContainer) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus FMGetFontFamilyResource(FMFontFamily iFontFamily, FMFontStyle iFontStyle, FMFontSize iFontSize, ByteCount iBufferSize, void *ioBuffer, ByteCount *oSize) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus FMFontGetCGFontRefFromFontFamilyInstance(FMFontFamily iFontFamily, FMFontStyle iStyle, CGFontRef *oFont, FMFontStyle *oStyle) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

enum {
    systemFont = 0,
    applFont = 1,
};

enum {
    kFontIDNewYork = 2,
    kFontIDGeneva = 3,
    kFontIDMonaco = 4,
    kFontIDVenice = 5,
    kFontIDLondon = 6,
    kFontIDAthens = 7,
    kFontIDSanFrancisco = 8,
    kFontIDToronto = 9,
    kFontIDCairo = 11,
    kFontIDLosAngeles = 12,
    kFontIDTimes = 20,
    kFontIDHelvetica = 21,
    kFontIDCourier = 22,
    kFontIDSymbol = 23,
    kFontIDTaliesin = 24,
};
#if OLDROUTINENAMES
#define n kFontIDNewYork
#endif
#if OLDROUTINENAMES
#define e kFontIDNewYork
#endif
#if OLDROUTINENAMES
#define w kFontIDNewYork
#endif
#if OLDROUTINENAMES
#define Y kFontIDNewYork
#endif
#if OLDROUTINENAMES
#define o kFontIDNewYork
#endif
#if OLDROUTINENAMES
#define r kFontIDNewYork
#endif
#if OLDROUTINENAMES
#define k kFontIDNewYork
#endif
#if OLDROUTINENAMES
#define g kFontIDGeneva
#endif
#if OLDROUTINENAMES
#define e kFontIDGeneva
#endif
#if OLDROUTINENAMES
#define n kFontIDGeneva
#endif
#if OLDROUTINENAMES
#define e kFontIDGeneva
#endif
#if OLDROUTINENAMES
#define v kFontIDGeneva
#endif
#if OLDROUTINENAMES
#define a kFontIDGeneva
#endif
#if OLDROUTINENAMES
#define m kFontIDMonaco
#endif
#if OLDROUTINENAMES
#define o kFontIDMonaco
#endif
#if OLDROUTINENAMES
#define n kFontIDMonaco
#endif
#if OLDROUTINENAMES
#define a kFontIDMonaco
#endif
#if OLDROUTINENAMES
#define c kFontIDMonaco
#endif
#if OLDROUTINENAMES
#define o kFontIDMonaco
#endif
#if OLDROUTINENAMES
#define v kFontIDVenice
#endif
#if OLDROUTINENAMES
#define e kFontIDVenice
#endif
#if OLDROUTINENAMES
#define n kFontIDVenice
#endif
#if OLDROUTINENAMES
#define i kFontIDVenice
#endif
#if OLDROUTINENAMES
#define c kFontIDVenice
#endif
#if OLDROUTINENAMES
#define e kFontIDVenice
#endif
#if OLDROUTINENAMES
#define l kFontIDLondon
#endif
#if OLDROUTINENAMES
#define o kFontIDLondon
#endif
#if OLDROUTINENAMES
#define n kFontIDLondon
#endif
#if OLDROUTINENAMES
#define d kFontIDLondon
#endif
#if OLDROUTINENAMES
#define o kFontIDLondon
#endif
#if OLDROUTINENAMES
#define n kFontIDLondon
#endif
#if OLDROUTINENAMES
#define a kFontIDAthens
#endif
#if OLDROUTINENAMES
#define t kFontIDAthens
#endif
#if OLDROUTINENAMES
#define h kFontIDAthens
#endif
#if OLDROUTINENAMES
#define e kFontIDAthens
#endif
#if OLDROUTINENAMES
#define n kFontIDAthens
#endif
#if OLDROUTINENAMES
#define s kFontIDAthens
#endif
#if OLDROUTINENAMES
#define s kFontIDSanFrancisco
#endif
#if OLDROUTINENAMES
#define a kFontIDSanFrancisco
#endif
#if OLDROUTINENAMES
#define n kFontIDSanFrancisco
#endif
#if OLDROUTINENAMES
#define F kFontIDSanFrancisco
#endif
#if OLDROUTINENAMES
#define r kFontIDSanFrancisco
#endif
#if OLDROUTINENAMES
#define a kFontIDSanFrancisco
#endif
#if OLDROUTINENAMES
#define n kFontIDSanFrancisco
#endif
#if OLDROUTINENAMES
#define t kFontIDToronto
#endif
#if OLDROUTINENAMES
#define o kFontIDToronto
#endif
#if OLDROUTINENAMES
#define r kFontIDToronto
#endif
#if OLDROUTINENAMES
#define o kFontIDToronto
#endif
#if OLDROUTINENAMES
#define n kFontIDToronto
#endif
#if OLDROUTINENAMES
#define t kFontIDToronto
#endif
#if OLDROUTINENAMES
#define o kFontIDToronto
#endif
#if OLDROUTINENAMES
#define c kFontIDCairo
#endif
#if OLDROUTINENAMES
#define a kFontIDCairo
#endif
#if OLDROUTINENAMES
#define i kFontIDCairo
#endif
#if OLDROUTINENAMES
#define r kFontIDCairo
#endif
#if OLDROUTINENAMES
#define o kFontIDCairo
#endif
#if OLDROUTINENAMES
#define l kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define o kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define s kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define A kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define n kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define g kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define e kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define l kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define e kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define s kFontIDLosAngeles
#endif
#if OLDROUTINENAMES
#define t kFontIDTimes
#endif
#if OLDROUTINENAMES
#define i kFontIDTimes
#endif
#if OLDROUTINENAMES
#define m kFontIDTimes
#endif
#if OLDROUTINENAMES
#define e kFontIDTimes
#endif
#if OLDROUTINENAMES
#define s kFontIDTimes
#endif
#if OLDROUTINENAMES
#define h kFontIDHelvetica
#endif
#if OLDROUTINENAMES
#define e kFontIDHelvetica
#endif
#if OLDROUTINENAMES
#define l kFontIDHelvetica
#endif
#if OLDROUTINENAMES
#define v kFontIDHelvetica
#endif
#if OLDROUTINENAMES
#define e kFontIDHelvetica
#endif
#if OLDROUTINENAMES
#define t kFontIDHelvetica
#endif
#if OLDROUTINENAMES
#define i kFontIDHelvetica
#endif
#if OLDROUTINENAMES
#define c kFontIDHelvetica
#endif
#if OLDROUTINENAMES
#define a kFontIDHelvetica
#endif
#if OLDROUTINENAMES
#define c kFontIDCourier
#endif
#if OLDROUTINENAMES
#define o kFontIDCourier
#endif
#if OLDROUTINENAMES
#define u kFontIDCourier
#endif
#if OLDROUTINENAMES
#define r kFontIDCourier
#endif
#if OLDROUTINENAMES
#define i kFontIDCourier
#endif
#if OLDROUTINENAMES
#define e kFontIDCourier
#endif
#if OLDROUTINENAMES
#define r kFontIDCourier
#endif
#if OLDROUTINENAMES
#define s kFontIDSymbol
#endif
#if OLDROUTINENAMES
#define y kFontIDSymbol
#endif
#if OLDROUTINENAMES
#define m kFontIDSymbol
#endif
#if OLDROUTINENAMES
#define b kFontIDSymbol
#endif
#if OLDROUTINENAMES
#define o kFontIDSymbol
#endif
#if OLDROUTINENAMES
#define l kFontIDSymbol
#endif
#if OLDROUTINENAMES
#define t kFontIDTaliesin
#endif
#if OLDROUTINENAMES
#define a kFontIDTaliesin
#endif
#if OLDROUTINENAMES
#define l kFontIDTaliesin
#endif
#if OLDROUTINENAMES
#define i kFontIDTaliesin
#endif
#if OLDROUTINENAMES
#define e kFontIDTaliesin
#endif
#if OLDROUTINENAMES
#define s kFontIDTaliesin
#endif
#if OLDROUTINENAMES
#define i kFontIDTaliesin
#endif
#if OLDROUTINENAMES
#define n kFontIDTaliesin
#endif

enum {
    commandMark = 17,
    checkMark = 18,
    diamondMark = 19,
    appleMark = 20,
};

enum {
    propFont = 36864,
    prpFntH = 36865,
    prpFntW = 36866,
    prpFntHW = 36867,
};

enum {
    fixedFont = 45056,
    fxdFntH = 45057,
    fxdFntW = 45058,
    fxdFntHW = 45059,
};

enum {
    fontWid = 44208,
};

struct FMetricRec {
    Fixed ascent;
    Fixed descent;
    Fixed leading;
    Fixed widMax;
    Handle wTabHandle;
};

struct FamRec {
    SInt16 ffFlags;
    SInt16 ffFamID;
    SInt16 ffFirstChar;
    SInt16 ffLastChar;
    SInt16 ffAscent;
    SInt16 ffDescent;
    SInt16 ffLeading;
    SInt16 ffWidMax;
    SInt32 ffWTabOff;
    SInt32 ffKernOff;
    SInt32 ffStylOff;
    SInt16 ffProperty[9];
    SInt16 ffIntl[2];
    SInt16 ffVersion;
};

struct WidthTable {
    Fixed tabData[256];
    Handle tabFont;
#if __LP64__
    long sExtra;
#else
    SInt32 sExtra;
#endif
#if __LP64__
    long style;
#else
    SInt32 style;
#endif
    SInt16 fID;
    SInt16 fSize;
    SInt16 face;
    SInt16 device;
    Point inNumer;
    Point inDenom;
    SInt16 aFID;
    Handle fHand;
    Boolean usedFam;
    Byte aFace;
    SInt16 vOutput;
    SInt16 hOutput;
    SInt16 vFactor;
    SInt16 hFactor;
    SInt16 aSize;
    SInt16 tabSize;
};

struct FMInput {
    SInt16 family;
    SInt16 size;
    Style face;
    Boolean needBits;
    SInt16 device;
    Point numer;
    Point denom;
};

struct FMOutput {
    SInt16 errNum;
    Handle fontHandle;
    Byte bold;
    Byte italic;
    Byte ulOffset;
    Byte ulShadow;
    Byte ulThick;
    Byte shadow;
    SignedByte extra;
    Byte ascent;
    Byte descent;
    Byte widMax;
    SignedByte leading;
    Byte unused;
    Point numer;
    Point denom;
};

typedef FMOutput *FMOutPtr;

struct FontRec {
    SInt16 fontType;
    SInt16 firstChar;
    SInt16 lastChar;
    SInt16 widMax;
    SInt16 kernMax;
    SInt16 nDescent;
    SInt16 fRectWidth;
    SInt16 fRectHeight;
    SInt16 owTLoc;
    SInt16 ascent;
    SInt16 descent;
    SInt16 leading;
    SInt16 rowWords;
};

typedef FamRec *FamRecPtr;

typedef FamRecPtr *FamRecHandle;

typedef WidthTable *WidthTablePtr;

typedef WidthTablePtr *WidthTableHandle;

extern void GetFontName(SInt16 fnum, StringPtr fnam) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetFNum(ConstStringPtr fnam, SInt16 *fnum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean RealFont(SInt16 fnum, SInt16 sz) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern FMOutPtr FMSwapFont(FMInput *fmip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FontMetrics(FMetricRec *metrp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetFScaleDisable(Boolean disable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetFractEnable(Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetOutlinePreferred(Boolean _outline_perferred_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetOutlinePreferred(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsOutline(Point numer, Point denom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OutlineMetrics(SInt16 byte_count, Ptr text, Point numer, Point denom, SInt16 *y_max, SInt16 *y_min, Fixed *aw_array, Fixed *lsb_array, Rect *bounds_array) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPreserveGlyph(Boolean preserve_glyph) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetPreserveGlyph(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlushFonts(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetSysFont(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetAppFont(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetDefFontSize(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetAntiAliasedTextEnabled(Boolean iEnable, SInt16 iMinFontSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsAntiAliasedTextEnabled(SInt16 *oMinFontSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QDTextBounds(SInt16 byteCount, const void *textAddr, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FetchFontInfo(SInt16 fontID, SInt16 fontSize, SInt16 fontStyle, FontInfo *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FONTS__ */
