/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/PrintCore/PMDefinitions*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PMDEFINITIONS__
#define __PMDEFINITIONS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct PMRect PMRect;
typedef struct PMResolution PMResolution;
typedef struct PMLanguageInfo PMLanguageInfo;

typedef struct OpaquePMDialog *PMDialog;

typedef struct OpaquePMPageFormat *PMPageFormat;

typedef struct OpaquePMPrintSettings *PMPrintSettings;

typedef struct OpaquePMPrintContext *PMPrintContext;

typedef struct OpaquePMPrintSession *PMPrintSession;

typedef struct OpaquePMPrinter *PMPrinter;

typedef struct OpaquePMServer *PMServer;

typedef struct OpaquePMPreset *PMPreset;

typedef struct OpaquePMPaper *PMPaper;

enum {
    kPMCancel = 128,
};

#define kPMNoData None

#define kPMDontWantSize None

#define kPMDontWantData None

#define kPMDontWantBoolean None

#define kPMNoReference None

#define kPMNoPrintSettings ((PMPrintSettings)NULL)

#define kPMNoPageFormat ((PMPageFormat)NULL)

#define kPMServerLocal ((PMServer)NULL)

typedef UInt16 PMDestinationType;

enum {
    kPMDestinationInvalid = 0,
    kPMDestinationPrinter = 1,
    kPMDestinationFile = 2,
    kPMDestinationFax = 3,
    kPMDestinationPreview = 4,
    kPMDestinationProcessPDF = 5,
};

enum {
    kPMDestinationTypeDefault = kPMDestinationPrinter,
};

typedef UInt32 PMTag;

enum {
    kPMCurrentValue = 'curr',
    kPMDefaultValue = 'dflt',
    kPMMinimumValue = 'minv',
    kPMMaximumValue = 'maxv',
    kPMSourceProfile = 'srcp',
    kPMMinRange = 'mnrg',
    kPMMaxRange = 'mxrg',
    kPMMinSquareResolution = 'mins',
    kPMMaxSquareResolution = 'maxs',
    kPMDefaultResolution = 'dftr',
};

typedef UInt16 PMOrientation;

enum {
    kPMPortrait = 1,
    kPMLandscape = 2,
    kPMReversePortrait = 3,
    kPMReverseLandscape = 4,
};

typedef UInt16 PMPrinterState;

enum {
    kPMPrinterIdle = 3,
    kPMPrinterProcessing = 4,
    kPMPrinterStopped = 5,
};

typedef UInt32 PMColorSpaceModel;

enum {
    kPMUnknownColorSpaceModel = 0,
    kPMGrayColorSpaceModel = 1,
    kPMRGBColorSpaceModel = 2,
    kPMCMYKColorSpaceModel = 3,
    kPMDevNColorSpaceModel = 4,
};

typedef UInt32 PMColorMode;

enum {
    kPMBlackAndWhite = 1,
    kPMGray = 2,
    kPMColor = 3,
    kPMColorModeDuotone = 4,
    kPMColorModeSpecialColor = 5,
};

typedef UInt32 PMQualityMode;

enum {
    kPMQualityLowest = 0,
    kPMQualityInkSaver = 1,
    kPMQualityDraft = 4,
    kPMQualityNormal = 8,
    kPMQualityPhoto = 11,
    kPMQualityBest = 13,
    kPMQualityHighest = 15,
};

typedef UInt32 PMPaperType;

enum {
    kPMPaperTypeUnknown = 0,
    kPMPaperTypePlain = 1,
    kPMPaperTypeCoated = 2,
    kPMPaperTypePremium = 3,
    kPMPaperTypeGlossy = 4,
    kPMPaperTypeTransparency = 5,
    kPMPaperTypeTShirt = 6,
};

typedef UInt32 PMDuplexMode;

enum {
    kPMDuplexNone = 1,
    kPMDuplexNoTumble = 2,
    kPMDuplexTumble = 3,
    kPMSimplexTumble = 4,
};

typedef UInt32 PMDataFormat;

enum {
    kPMDataFormatXMLDefault = 0,
    kPMDataFormatXMLMinimal = 1,
    kPMDataFormatXMLCompressed = 2,
};

typedef UInt16 PMPPDDomain;

enum {
    kAllPPDDomains = 1,
    kSystemPPDDomain = 2,
    kLocalPPDDomain = 3,
    kNetworkPPDDomain = 4,
    kUserPPDDomain = 5,
    kCUPSPPDDomain = 6,
};

#define kPMDocumentFormatDefault CFSTR("com.apple.documentformat.default")

#define kPMDocumentFormatPDF CFSTR("application/pdf")

#define kPMDocumentFormatPICT CFSTR("application/vnd.apple.printing-pict")

#define kPMDocumentFormatPostScript CFSTR("application/postscript")

#define kPMGraphicsContextDefault CFSTR("com.apple.graphicscontext.default")

#define kPMGraphicsContextQuickDraw CFSTR("com.apple.graphicscontext.quickdraw")

#define kPMGraphicsContextCoreGraphics CFSTR("com.apple.graphicscontext.coregraphics")

#define kPMPPDDescriptionType CFSTR("PPD")

#define kPMPrinterURI CFSTR("Printer URI")

enum {
    kPMGeneralError = -30870,
    kPMOutOfScope = -30871,
    kPMNoDefaultPrinter = -30872,
    kPMNotImplemented = -30873,
    kPMNoSuchEntry = -30874,
    kPMInvalidPrintSettings = -30875,
    kPMInvalidPageFormat = -30876,
    kPMValueOutOfRange = -30877,
    kPMLockIgnored = -30878,
    kPMInvalidPrintSession = -30879,
    kPMInvalidPrinter = -30880,
    kPMObjectInUse = -30881,
    kPMInvalidPreset = -30899,
};

enum {
    kPMAllocationFailure = memFullErr,
    kPMInternalError = kPMGeneralError,
    kPMInvalidParameter = paramErr,
};

enum {
    kPMPrintAllPages = -1,
};

enum {
    kPMUnlocked = false,
    kPMLocked = true,
};

struct PMRect {
    double top;
    double left;
    double bottom;
    double right;
};

typedef PMRect PMPaperMargins;

struct PMResolution {
    double hRes;
    double vRes;
};

struct PMLanguageInfo {
    Str32 level;
    Str32 version;
    Str32 release;
};

typedef PMLanguageInfo *PMLanguageInfoPtr;

typedef void (*PMIdleProcPtr)(void);
typedef PMIdleProcPtr PMIdleUPP;
extern PMIdleUPP NewPMIdleUPP(PMIdleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposePMIdleUPP(PMIdleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokePMIdleUPP(PMIdleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PMDEFINITIONS__ */
