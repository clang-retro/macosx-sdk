/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/IntlResources*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __INTLRESOURCES__
#define __INTLRESOURCES__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct Intl0Rec Intl0Rec;
typedef struct Intl1Rec Intl1Rec;

enum {
    currSymLead = 16,
    currNegSym = 32,
    currTrailingZ = 64,
    currLeadingZ = 128,
};

enum {
    mdy = 0,
    dmy = 1,
    ymd = 2,
};

enum {
    dayLdingZ = 32,
    mntLdingZ = 64,
    century = 128,
};

enum {
    secLeadingZ = 32,
    minLeadingZ = 64,
    hrLeadingZ = 128,
};

enum {
    verUS = 0,
    verFrance = 1,
    verBritain = 2,
    verGermany = 3,
    verItaly = 4,
    verNetherlands = 5,
    verBelgiumLux = 6,
    verSweden = 7,
    verSpain = 8,
    verDenmark = 9,
    verPortugal = 10,
    verFrCanada = 11,
    verNorway = 12,
    verIsreal = 13,
    verJapan = 14,
    verAustralia = 15,
    verArabia = 16,
    verFinland = 17,
    verFrSwiss = 18,
    verGrSwiss = 19,
    verGreece = 20,
    verIceland = 21,
    verMalta = 22,
    verCyprus = 23,
    verTurkey = 24,
    verYugoslavia = 25,
};

struct Intl0Rec {
    Byte decimalPt;
    Byte thousSep;
    Byte listSep;
    Byte currSym1;
    Byte currSym2;
    Byte currSym3;
    Byte currFmt;
    Byte dateOrder;
    Byte shrtDateFmt;
    Byte dateSep;
    Byte timeCycle;
    Byte timeFmt;
    SInt32 mornStr;
    SInt32 eveStr;
    Byte timeSep;
    Byte time1Suff;
    Byte time2Suff;
    Byte time3Suff;
    Byte time4Suff;
    Byte time5Suff;
    Byte time6Suff;
    Byte time7Suff;
    Byte time8Suff;
    Byte metricSys;
    SInt16 intl0Vers;
};

typedef Intl0Rec *Intl0Ptr;

typedef Intl0Ptr *Intl0Hndl;

typedef Byte STRING15[16];

struct Intl1Rec {
    STRING15 days[7];
    STRING15 months[12];
    Byte suppressDay;
    Byte lngDateFmt;
    Byte dayLeading0;
    Byte abbrLen;
    SInt32 st0;
    SInt32 st1;
    SInt32 st2;
    SInt32 st3;
    SInt32 st4;
    SInt16 intl1Vers;
    SInt16 localRtn;
};

typedef Intl1Rec *Intl1Ptr;

typedef Intl1Ptr *Intl1Hndl;

typedef SInt64 LongDateTime;

typedef SignedByte DateForm;

enum {
    shortDate = 0,
    longDate = 1,
    abbrevDate = 2,
};

extern Handle GetIntlResource(SInt16 id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMetric(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ClearIntlResourceCache(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetIntlResourceTable(ScriptCode script, SInt16 tablecode, Handle *itlhandlep, SInt32 *offsetp, SInt32 *lengthp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __INTLRESOURCES__ */
