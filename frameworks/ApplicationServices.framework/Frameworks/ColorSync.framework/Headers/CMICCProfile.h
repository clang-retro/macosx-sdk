/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ColorSync/CMICCProfile*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CMICCPROFILE__
#define __CMICCPROFILE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CMDateTimeType CMDateTimeType;
typedef struct CMFixedXYZColor CMFixedXYZColor;
typedef struct CMFixedXYColor CMFixedXYColor;
typedef struct CM2Header CM2Header;
typedef struct CM4Header CM4Header;
typedef struct CMDateTime CMDateTime;
typedef struct CMVideoCardGammaTable CMVideoCardGammaTable;
typedef struct CMVideoCardGammaFormula CMVideoCardGammaFormula;
typedef struct CMVideoCardGamma CMVideoCardGamma;

enum {
    cmMagicNumber = 'acsp',
};

enum {
    cmCS1ProfileVersion = 256,
    cmCS2ProfileVersion = 35651584,
};
#define cmProfileMajorVersionMask 0xFF000000U

enum {
    cmPerceptual = 0,
    cmRelativeColorimetric = 1,
    cmSaturation = 2,
    cmAbsoluteColorimetric = 3,
};

enum {
    cmInputClass = 'scnr',
    cmDisplayClass = 'mntr',
    cmOutputClass = 'prtr',
    cmLinkClass = 'link',
    cmAbstractClass = 'abst',
    cmColorSpaceClass = 'spac',
    cmNamedColorClass = 'nmcl',
};

enum {
    cmXYZData = 'XYZ ',
    cmLabData = 'Lab ',
    cmLuvData = 'Luv ',
    cmYCbCrData = 'YCbr',
    cmYxyData = 'Yxy ',
    cmRGBData = 'RGB ',
    cmSRGBData = 'sRGB',
    cmGrayData = 'GRAY',
    cmHSVData = 'HSV ',
    cmHLSData = 'HLS ',
    cmCMYKData = 'CMYK',
    cmCMYData = 'CMY ',
};

enum {
    cmCopyrightTag = 'cprt',
    cmProfileDescriptionTag = 'desc',
    cmMediaWhitePointTag = 'wtpt',
    cmMediaBlackPointTag = 'bkpt',
    cmRedColorantTag = 'rXYZ',
    cmGreenColorantTag = 'gXYZ',
    cmBlueColorantTag = 'bXYZ',
    cmRedTRCTag = 'rTRC',
    cmGreenTRCTag = 'gTRC',
    cmBlueTRCTag = 'bTRC',
    cmGrayTRCTag = 'kTRC',
    cmAToB0Tag = 'A2B0',
    cmAToB1Tag = 'A2B1',
    cmAToB2Tag = 'A2B2',
    cmBToA0Tag = 'B2A0',
    cmBToA1Tag = 'B2A1',
    cmBToA2Tag = 'B2A2',
    cmGamutTag = 'gamt',
    cmNamedColor2Tag = 'ncl2',
    cmDeviceMfgDescTag = 'dmnd',
    cmDeviceModelDescTag = 'dmdd',
};

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMDateTime {
    UInt16 year;
    UInt16 month;
    UInt16 dayOfTheMonth;
    UInt16 hours;
    UInt16 minutes;
    UInt16 seconds;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMDateTimeType {
    OSType typeDescriptor;
    UInt32 reserved;
    CMDateTime dateTime;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMFixedXYZColor {
    Fixed X;
    Fixed Y;
    Fixed Z;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMFixedXYColor {
    Fixed x;
    Fixed y;
};
#if __LP64__
#pragma pack(pop)
#endif

typedef unsigned char CMProfileMD5[16];

typedef CMProfileMD5 *CMProfileMD5Ptr;

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CM2Header {
    UInt32 size;
    OSType CMMType;
    UInt32 profileVersion;
    OSType profileClass;
    OSType dataColorSpace;
    OSType profileConnectionSpace;
    CMDateTime dateTime;
    OSType CS2profileSignature;
    OSType platform;
    UInt32 flags;
    OSType deviceManufacturer;
    UInt32 deviceModel;
    UInt32 deviceAttributes[2];
    UInt32 renderingIntent;
    CMFixedXYZColor white;
    OSType creator;
    char reserved[44];
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CM4Header {
    UInt32 size;
    OSType CMMType;
    UInt32 profileVersion;
    OSType profileClass;
    OSType dataColorSpace;
    OSType profileConnectionSpace;
    CMDateTime dateTime;
    OSType CS2profileSignature;
    OSType platform;
    UInt32 flags;
    OSType deviceManufacturer;
    UInt32 deviceModel;
    UInt32 deviceAttributes[2];
    UInt32 renderingIntent;
    CMFixedXYZColor white;
    OSType creator;
    CMProfileMD5 digest;
    char reserved[28];
};
#if __LP64__
#pragma pack(pop)
#endif

enum {
    cmVideoCardGammaTag = 'vcgt',
};

enum {
    cmVideoCardGammaTableType = 0,
    cmVideoCardGammaFormulaType = 1,
};

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMVideoCardGammaTable {
    UInt16 channels;
    UInt16 entryCount;
    UInt16 entrySize;
    char data[1];
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMVideoCardGammaFormula {
    Fixed redGamma;
    Fixed redMin;
    Fixed redMax;
    Fixed greenGamma;
    Fixed greenMin;
    Fixed greenMax;
    Fixed blueGamma;
    Fixed blueMin;
    Fixed blueMax;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMVideoCardGamma {
    UInt32 tagType;
    union {
        CMVideoCardGammaTable table;
        CMVideoCardGammaFormula formula;
    } u;
};
#if __LP64__
#pragma pack(pop)
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CMICCPROFILE__ */
