/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ColorSync/CMTypes*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CMTYPES__
#define __CMTYPES__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CMRGBColor CMRGBColor;
typedef struct CMCMYKColor CMCMYKColor;
typedef struct CMCMYColor CMCMYColor;
typedef struct CMHLSColor CMHLSColor;
typedef struct CMHSVColor CMHSVColor;
typedef struct CMLabColor CMLabColor;
typedef struct CMLuvColor CMLuvColor;
typedef struct CMYxyColor CMYxyColor;
typedef struct CMGrayColor CMGrayColor;
typedef struct CMXYZColor CMXYZColor;
typedef struct CMMultichannel5Color CMMultichannel5Color;
typedef struct CMMultichannel6Color CMMultichannel6Color;
typedef struct CMMultichannel7Color CMMultichannel7Color;
typedef struct CMMultichannel8Color CMMultichannel8Color;
typedef struct CMNamedColor CMNamedColor;
typedef union CMColor CMColor;
typedef struct CMBitmap CMBitmap;
typedef struct CMFileLocation CMFileLocation;
typedef struct CMHandleLocation CMHandleLocation;
typedef struct CMPtrLocation CMPtrLocation;
typedef struct CMProcedureLocation CMProcedureLocation;
typedef struct CMPathLocation CMPathLocation;
typedef struct CMBufferLocation CMBufferLocation;
typedef union CMProfLoc CMProfLoc;
typedef struct CMProfileLocation CMProfileLocation;

typedef long CMError;

typedef struct OpaqueCMProfileRef *CMProfileRef;

typedef struct OpaqueCMProfileSearchRef *CMProfileSearchRef;

typedef struct OpaqueCMMatchRef *CMMatchRef;

typedef struct OpaqueCMWorldRef *CMWorldRef;

typedef UInt32 CMDisplayIDType;

typedef UInt32 CMChromaticAdaptation;

enum {
    cmUseDefaultChromaticAdaptation = 0,
    cmLinearChromaticAdaptation = 1,
    cmVonKriesChromaticAdaptation = 2,
    cmBradfordChromaticAdaptation = 3,
};

typedef UInt32 CMBitmapColorSpace;

enum {
    cmNoSpace = 0,
    cmRGBSpace = 1,
    cmCMYKSpace = 2,
    cmHSVSpace = 3,
    cmHLSSpace = 4,
    cmYXYSpace = 5,
    cmXYZSpace = 6,
    cmLUVSpace = 7,
    cmLABSpace = 8,
    cmReservedSpace1 = 9,
    cmGraySpace = 10,
    cmReservedSpace2 = 11,
    cmGamutResultSpace = 12,
    cmNamedIndexedSpace = 16,
    cmMCFiveSpace = 17,
    cmMCSixSpace = 18,
    cmMCSevenSpace = 19,
    cmMCEightSpace = 20,
    cmAlphaPmulSpace = 64,
    cmAlphaSpace = 128,
};

enum {
    cmNoProfileBase = 0,
    cmFileBasedProfile = 1,
    cmHandleBasedProfile = 2,
    cmPtrBasedProfile = 3,
    cmProcedureBasedProfile = 4,
    cmPathBasedProfile = 5,
    cmBufferBasedProfile = 6,
};

enum {
    cmOpenReadSpool = 1,
    cmOpenWriteSpool = 2,
    cmReadSpool = 3,
    cmWriteSpool = 4,
    cmCloseSpool = 5,
};

enum {
    cmOpenReadAccess = 1,
    cmOpenWriteAccess = 2,
    cmReadAccess = 3,
    cmWriteAccess = 4,
    cmCloseAccess = 5,
    cmCreateNewAccess = 6,
    cmAbortWriteAccess = 7,
    cmBeginAccess = 8,
    cmEndAccess = 9,
};

enum {
    cmInputUse = 'inpt',
    cmOutputUse = 'outp',
    cmDisplayUse = 'dply',
    cmProofUse = 'pruf',
};

enum {
    kDefaultCMMSignature = 'appl',
};

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMRGBColor {
    UInt16 red;
    UInt16 green;
    UInt16 blue;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMCMYKColor {
    UInt16 cyan;
    UInt16 magenta;
    UInt16 yellow;
    UInt16 black;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMCMYColor {
    UInt16 cyan;
    UInt16 magenta;
    UInt16 yellow;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMHLSColor {
    UInt16 hue;
    UInt16 lightness;
    UInt16 saturation;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMHSVColor {
    UInt16 hue;
    UInt16 saturation;
    UInt16 value;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMLabColor {
    UInt16 L;
    UInt16 a;
    UInt16 b;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMLuvColor {
    UInt16 L;
    UInt16 u;
    UInt16 v;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMYxyColor {
    UInt16 capY;
    UInt16 x;
    UInt16 y;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMGrayColor {
    UInt16 gray;
};
#if __LP64__
#pragma pack(pop)
#endif

typedef UInt16 CMXYZComponent;

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMXYZColor {
    CMXYZComponent X;
    CMXYZComponent Y;
    CMXYZComponent Z;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMMultichannel5Color {
    UInt8 components[5];
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMMultichannel6Color {
    UInt8 components[6];
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMMultichannel7Color {
    UInt8 components[7];
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMMultichannel8Color {
    UInt8 components[8];
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMNamedColor {
    UInt32 namedColorIndex;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
union CMColor {
    CMRGBColor rgb;
    CMHSVColor hsv;
    CMHLSColor hls;
    CMXYZColor XYZ;
    CMLabColor Lab;
    CMLuvColor Luv;
    CMYxyColor Yxy;
    CMCMYKColor cmyk;
    CMCMYColor cmy;
    CMGrayColor gray;
    CMMultichannel5Color mc5;
    CMMultichannel6Color mc6;
    CMMultichannel7Color mc7;
    CMMultichannel8Color mc8;
    CMNamedColor namedColor;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMBitmap {
    char *image;
    long width;
    long height;
    long rowBytes;
    long pixelSize;
    CMBitmapColorSpace space;
#if __LP64__
    UInt32 user1;
#else
    long user1;
#endif
#if __LP64__
    UInt32 user2;
#else
    long user2;
#endif
};
#if __LP64__
#pragma pack(pop)
#endif

typedef OSErr (*CMFlattenProcPtr)(long command, long *size, void *data, void *refCon);
typedef CMFlattenProcPtr CMFlattenUPP;
extern CMFlattenUPP NewCMFlattenUPP(CMFlattenProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCMFlattenUPP(CMFlattenUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeCMFlattenUPP(long command, long *size, void *data, void *refCon, CMFlattenUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*CMBitmapCallBackProcPtr)(long progress, void *refCon);
typedef CMBitmapCallBackProcPtr CMBitmapCallBackUPP;
extern CMBitmapCallBackUPP NewCMBitmapCallBackUPP(CMBitmapCallBackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCMBitmapCallBackUPP(CMBitmapCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeCMBitmapCallBackUPP(long progress, void *refCon, CMBitmapCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*CMConcatCallBackProcPtr)(long progress, void *refCon);
typedef CMConcatCallBackProcPtr CMConcatCallBackUPP;
extern CMConcatCallBackUPP NewCMConcatCallBackUPP(CMConcatCallBackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCMConcatCallBackUPP(CMConcatCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeCMConcatCallBackUPP(long progress, void *refCon, CMConcatCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*CMProfileFilterProcPtr)(CMProfileRef prof, void *refCon);
typedef CMProfileFilterProcPtr CMProfileFilterUPP;
extern CMProfileFilterUPP NewCMProfileFilterUPP(CMProfileFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCMProfileFilterUPP(CMProfileFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeCMProfileFilterUPP(CMProfileRef prof, void *refCon, CMProfileFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*CMProfileAccessProcPtr)(long command, long offset, long *size, void *data, void *refCon);
typedef CMProfileAccessProcPtr CMProfileAccessUPP;
extern CMProfileAccessUPP NewCMProfileAccessUPP(CMProfileAccessProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCMProfileAccessUPP(CMProfileAccessUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeCMProfileAccessUPP(long command, long offset, long *size, void *data, void *refCon, CMProfileAccessUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMFileLocation {
    FSSpec spec;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMHandleLocation {
    Handle h;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMPtrLocation {
    Ptr p;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMProcedureLocation {
    CMProfileAccessUPP proc;
    void *refCon;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMPathLocation {
#if __LP64__
    char path[1024];
#else
    char path[256];
#endif
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMBufferLocation {
    void *buffer;
    UInt32 size;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
union CMProfLoc {
    CMFileLocation fileLoc;
    CMHandleLocation handleLoc;
    CMPtrLocation ptrLoc;
    CMProcedureLocation procLoc;
    CMPathLocation pathLoc;
    CMBufferLocation bufferLoc;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMProfileLocation {
    short locType;
    CMProfLoc u;
};
#if __LP64__
#pragma pack(pop)
#endif

enum {
    cmOriginalProfileLocationSize = 72,
    cmCurrentProfileLocationSize = sizeof(CMProfileLocation),
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CMTYPES__ */
