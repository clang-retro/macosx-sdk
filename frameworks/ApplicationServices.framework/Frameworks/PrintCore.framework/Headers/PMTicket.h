/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/PrintCore/PMTicket*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PMTICKET__
#define __PMTICKET__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <PrintCore/PMDefinitions.h>
#include <CoreFoundation/CoreFoundation.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CStrList CStrList;
typedef struct SInt32List SInt32List;
typedef struct PMRectList PMRectList;
typedef struct PMTicketItemStruct PMTicketItemStruct;

typedef struct OpaquePMTicketRef *PMTicketRef;

typedef struct OpaquePMTemplateRef *PMTemplateRef;

#define kPMLocked true

#define kPMUnlocked false

typedef SInt16 PMTicketType;

typedef UInt16 PMPrintingPhaseType;

typedef SInt16 PMTicketErrors;

typedef UInt16 PMTicketItemType;

enum {
    kPMTicketTypeUnknown = -1,
    kPMJobTicketType = 1,
    kPMDocumentTicketType = 2,
    kPMPageTicketType = 3,
    kPMPageFormatTicketType = 4,
    kPMPrintSettingsTicketType = 5,
    kPMPrinterInfoTicketType = 6,
    kPMDestinationTicketType = 7,
    kPMConverterSetupTicketType = 8,
    kPMModuleInfoTicketType = 9,
    kPMTicketListType = 10,
    kPMPaperInfoTicketType = 11,
};

enum {
    kPMPhaseUnknown = 0,
    kPMPhasePreDialog = 1,
    kPMPhaseDialogsUp = 2,
    kPMPhasePostDialogs = 3,
    kPMPhasePreAppDrawing = 4,
    kPMPhaseAppDrawing = 5,
    kPMPhasePostAppDrawing = 6,
    kPMPhasePreConversion = 7,
    kPMPhaseConverting = 8,
    kPMPhasePostConversion = 9,
    kPMPhasePrinting = 10,
};

enum {
    kPMItemInvalidType = 0,
    kPMItemCStringType = 1,
    kPMItemSInt32Type = 2,
    kPMItemBooleanType = 3,
    kPMItemCStrListType = 4,
    kPMItemPMRectType = 5,
    kPMItemSInt32ListType = 6,
    kPMItemPMRectListType = 7,
};

enum {
    kPMCoverPageNone = 1,
    kPMCoverPageBefore = 2,
    kPMCoverPageAfter = 3,
};

enum {
    kPSNoErrorHandler = 0,
    kPSErrorHandler = 1,
};

enum {
    kPMPSTTRasterizerUnknown = 0,
    kPMPSTTRasterizerNone = 1,
    kPMPSTTRasterizerAccept68K = 2,
    kPMPSTTRasterizerType42 = 3,
};

enum {
    kPMPSTargetLanguageLevel2and3 = -3,
    kPMPSTargetLanguageLevel1and2 = -2,
    kPMPSTargetLanguageLevelUnknown = -1,
    kPMPSTargetLanguageLevel1 = 1,
    kPMPSTargetLanguageLevel2 = 2,
    kPMPSTargetLanguageLevel3 = 3,
    kPMPSTargetLanguageLevelDefault = -1,
};

struct CStrList {
    SInt32 count;
    const char **strArray;
};

typedef const CStrList ConstCStrList;

struct SInt32List {
    SInt32 count;
    const SInt32 *sInt32Array;
};

typedef const SInt32List ConstSInt32List;

struct PMRectList {
    SInt32 count;
    const PMRect **pmRectArray;
};

typedef const PMRectList ConstPMRectList;

#define kPMPrinterInfoPrelude "com.apple.print.PrinterInfo."

#define kPM8BitCommStr kPMPrinterInfoPrelude "PM8BitComm"

#define kPM8BitCommKey CFSTR(kPM8BitCommStr)

#define kPMPageFormatPrelude "com.apple.print.PageFormat."

#define kPMAdjustedPageRectStr kPMPageFormatPrelude "PMAdjustedPageRect"

#define kPMAdjustedPageRectKey CFSTR(kPMAdjustedPageRectStr)

#define kPMAdjustedPaperRectStr kPMPageFormatPrelude "PMAdjustedPaperRect"

#define kPMAdjustedPaperRectKey CFSTR(kPMAdjustedPaperRectStr)

#define kPMJobTicketPrelude "com.apple.print.JobInfo."

#define kPMApplicationNameStr kPMJobTicketPrelude "PMApplicationName"

#define kPMConverterSetupPrelude "com.apple.print.ConverterSetup."

#define kPMBandingRequestedStr kPMConverterSetupPrelude "PMBandingRequested"

#define kPMBandingRequestedKey CFSTR(kPMBandingRequestedStr)

#define kPMPrintSettingsPrelude "com.apple.print.PrintSettings."

#define kPMBorderStr kPMPrintSettingsPrelude "PMBorder"

#define kPMBorderKey CFSTR(kPMBorderStr)

#define kPMBorderTypeStr kPMPrintSettingsPrelude "PMBorderType"

#define kPMBorderTypeKey CFSTR(kPMBorderTypeStr)

#define kPMCVColorSyncProfileIDStr kPMConverterSetupPrelude "PMProfileID"

#define kPMCVColorSyncProfileIDKey CFSTR(kPMCVColorSyncProfileIDStr)

#define kPMColorDeviceIDStr kPMPrinterInfoPrelude "PMColorDeviceID"

#define kPMColorDeviceIDKey CFSTR(kPMColorDeviceIDStr)

#define kPMColorModeStr kPMPrintSettingsPrelude "PMColorMode"

#define kPMColorModeKey CFSTR(kPMColorModeStr)

#define kPMColorSpaceModelStr kPMPrintSettingsPrelude "PMColorSpaceModel"

#define kPMColorSpaceModelKey CFSTR(kPMColorSpaceModelStr)

#define kPMColorSyncProfileIDStr kPMPrintSettingsPrelude "PMColorSyncProfileID"

#define kPMColorSyncProfileIDKey CFSTR(kPMColorSyncProfileIDStr)

#define kPMColorSyncProfilesStr kPMPrinterInfoPrelude "PMColorSyncProfiles"

#define kPMColorSyncProfilesKey CFSTR(kPMColorSyncProfilesStr)

#define kPMCompiledPPDStr kPMPrinterInfoPrelude "PMCompiledPPD"

#define kPMCompiledPPDKey CFSTR(kPMCompiledPPDStr)

#define kPMPaperInfoPrelude "com.apple.print.PaperInfo."

#define kPMConstrainedPaperStr kPMPaperInfoPrelude "PMConstrainedPaper"

#define kPMConstrainedPaperKey CFSTR(kPMConstrainedPaperStr)

#define kPMConverterResHorizontalStr kPMConverterSetupPrelude "PMConversionResHorizontal"

#define kPMConverterResHorizontalKey CFSTR(kPMConverterResHorizontalStr)

#define kPMConverterResVerticalStr kPMConverterSetupPrelude "PMConversionResVertcial"

#define kPMConverterResVerticalKey CFSTR(kPMConverterResVerticalStr)

#define kPMConverterSetupTicket CFSTR( "com.apple.print.ConverterSetupTicket" )

#define kPMCopiesStr kPMPrintSettingsPrelude "PMCopies"

#define kPMCopiesKey CFSTR(kPMCopiesStr)

#define kPMCopyCollateDefault (true)

#define kPMCopyCollateStr kPMPrintSettingsPrelude "PMCopyCollate"

#define kPMCopyCollateKey CFSTR(kPMCopyCollateStr)

#define kPMCoverPageDefault (kPMCoverPageNone)

#define kPMCoverPageStr kPMPrintSettingsPrelude "PMCoverPage"

#define kPMCoverPageKey CFSTR(kPMCoverPageStr)

#define kPMCoverPageSourceStr kPMPrintSettingsPrelude "PMCoverPageSource"

#define kPMCoverPageSourceKey CFSTR(kPMCoverPageSourceStr)

#define kPMDepthSwitchingEnabledStr kPMConverterSetupPrelude "PMDepthSwitching"

#define kPMDepthSwitchingEnabledKey CFSTR(kPMDepthSwitchingEnabledStr)

#define kPMDescriptionFileStr kPMPrinterInfoPrelude "PMDescriptionFile"

#define kPMDescriptionFileKey CFSTR(kPMDescriptionFileStr)

#define kPMDestinationPrinterIDStr "DestinationPrinterID"

#define kPMDestinationPrinterIDKey CFSTR(kPMDestinationPrinterIDStr)

#define kPMDestinationTicket CFSTR( "com.apple.print.DestinationTicket" )

#define kPMDestinationTypeStr kPMPrintSettingsPrelude "PMDestinationType"

#define kPMDestinationTypeKey CFSTR(kPMDestinationTypeStr)

#define kPMDocumentTicket CFSTR( "com.apple.print.DocumentTicket" )

#define kPMDocumentTicketPrelude "com.apple.print.DocumentTicket."

#define kPMDoesCopiesStr kPMPrinterInfoPrelude "PMDoesCopies"

#define kPMDoesCopyCollateStr kPMPrinterInfoPrelude "PMDoesCopyCollate"

#define kPMDoesCopyCollateKey CFSTR(kPMDoesCopyCollateStr)

#define kPMDoesReverseOrderStr kPMPrinterInfoPrelude "PMDoesReverseOrder"

#define kPMDoesReverseOrderKey CFSTR(kPMDoesReverseOrderStr)

#define kPMDontFetchItem NULL

#define kPMDrawingResHorizontalStr kPMPageFormatPrelude "PMHorizontalRes"

#define kPMDrawingResHorizontalKey CFSTR(kPMDrawingResHorizontalStr)

#define kPMDrawingResVerticalStr kPMPageFormatPrelude "PMVerticalRes"

#define kPMDrawingResVerticalKey CFSTR(kPMDrawingResVerticalStr)

#define kPMDriverCreatorStr kPMPrinterInfoPrelude "PMDriverCreator"

#define kPMDriverCreatorKey CFSTR(kPMDriverCreatorStr)

#define kPMDuplexDefault (kPMDuplexNone)

#define kPMDuplexingStr kPMPrintSettingsPrelude "PMDuplexing"

#define kPMDuplexingKey CFSTR(kPMDuplexingStr)

#define kPMDuplexingRequiresFlippedMarginAdjustStr kPMPrintSettingsPrelude "PMDuplexingRequiresFlippedMargins"

#define kPMDuplexingRequiresFlippedMarginAdjustKey CFSTR(kPMDuplexingRequiresFlippedMarginAdjustStr)

#define kPMFaxCoverSheetStr "faxCoverSheet"

#define kPMFaxCoverSheetKey CFSTR(kPMFaxCoverSheetStr)

#define kPMFaxCoverSheetMessageStr "faxCoverSheetMessage"

#define kPMFaxCoverSheetMessageKey CFSTR(kPMFaxCoverSheetMessageStr)

#define kPMFaxNumberStr "phone"

#define kPMFaxNumberKey CFSTR(kPMFaxNumberStr)

#define kPMFaxPrefixStr "faxPrefix"

#define kPMFaxPrefixKey CFSTR(kPMFaxPrefixStr)

#define kPMFaxSubjectStr "faxSubject"

#define kPMFaxSubjectKey CFSTR(kPMFaxSubjectStr)

#define kPMFaxToStr "faxTo"

#define kPMFaxToKey CFSTR(kPMFaxToStr)

#define kPMFaxToneDialingStr "faxToneDialing"

#define kPMFaxToneDialingKey CFSTR(kPMFaxToneDialingStr)

#define kPMFaxUseSoundStr "faxUseSound"

#define kPMFaxUseSoundKey CFSTR(kPMFaxUseSoundStr)

#define kPMFaxWaitForDialToneStr "faxWaitForDialTone"

#define kPMFaxWaitForDialToneKey CFSTR(kPMFaxWaitForDialToneStr)

#define kPMFirstPageStr kPMPrintSettingsPrelude "PMFirstPage"

#define kPMFirstPageKey CFSTR(kPMFirstPageStr)

#define kPMFormattingPrinterStr kPMPageFormatPrelude "FormattingPrinter"

#define kPMFormattingPrinterKey CFSTR(kPMFormattingPrinterStr)

#define kPMHasCustomDuplexPDEStr kPMPrintSettingsPrelude "HasCustomDuplexPDE"

#define kPMHasCustomDuplexPDEKey CFSTR(kPMHasCustomDuplexPDEStr)

#define kPMInputFileTypeListStr kPMPrinterInfoPrelude "PMInputFileTypeList"

#define kPMInputFileTypeListKey CFSTR(kPMInputFileTypeListStr)

#define kPMInstallableOptionStr kPMPrinterInfoPrelude "PMInstallableOption"

#define kPMInstallableOptionKey CFSTR(kPMInstallableOptionStr)

#define kPMIsBinaryOKStr kPMPrinterInfoPrelude "PMIsBinaryOK"

#define kPMIsBinaryOKKey CFSTR(kPMIsBinaryOKStr)

#define kPMJobHoldUntilTimeStr kPMPrintSettingsPrelude "PMJobHoldUntilTime"

#define kPMJobHoldUntilTimeKey CFSTR(kPMJobHoldUntilTimeStr)

#define kPMJobNameStr kPMJobTicketPrelude "PMJobName"

#define kPMJobNameKey CFSTR(kPMJobNameStr)

#define kPMJobOwnerStr kPMJobTicketPrelude "PMJobOwner"

#define kPMJobOwnerKey CFSTR(kPMJobOwnerStr)

#define kPMJobPriorityStr kPMPrintSettingsPrelude "PMJobPriority"

#define kPMJobPriorityKey CFSTR(kPMJobPriorityStr)

#define kPMJobStateStr kPMPrintSettingsPrelude "PMJobState"

#define kPMJobStateKey CFSTR(kPMJobStateStr)

#define kPMJobTemplateStr kPMJobTicketPrelude "PMJobTemplate"

#define kPMJobTemplateKey CFSTR(kPMJobTemplateStr)

#define kPMJobTicket CFSTR( "com.apple.print.JobTicket" )

#define kPMLastPageStr kPMPrintSettingsPrelude "PMLastPage"

#define kPMLastPageKey CFSTR(kPMLastPageStr)

#define kPMLayoutColumnsStr kPMPrintSettingsPrelude "PMLayoutColumns"

#define kPMLayoutColumnsKey CFSTR(kPMLayoutColumnsStr)

#define kPMLayoutDirectionStr kPMPrintSettingsPrelude "PMLayoutDirection"

#define kPMLayoutDirectionKey CFSTR(kPMLayoutDirectionStr)

#define kPMLayoutNUpStr kPMPrintSettingsPrelude "PMLayoutNUp"

#define kPMLayoutNUpKey CFSTR(kPMLayoutNUpStr)

#define kPMLayoutRowsStr kPMPrintSettingsPrelude "PMLayoutRows"

#define kPMLayoutRowsKey CFSTR(kPMLayoutRowsStr)

#define kPMLayoutTileOrientationStr kPMPrintSettingsPrelude "PMLayoutTileOrientation"

#define kPMLayoutTileOrientationKey CFSTR(kPMLayoutTileOrientationStr)

#define kPMMakeAndModelNameStr kPMPrinterInfoPrelude "PMMakeAndModelName"

#define kPMMakeAndModelNameKey CFSTR(kPMMakeAndModelNameStr)

#define kPMMatchPaperStr kPMPaperInfoPrelude "PMMatchPaper"

#define kPMMatchPaperKey CFSTR(kPMMatchPaperStr)

#define kPMModuleInfoTicket CFSTR( "com.apple.print.ModuleInfoTicket" )

#define kPMOutputFilenameStr kPMPrintSettingsPrelude "PMOutputFilename"

#define kPMOutputFilenameKey CFSTR(kPMOutputFilenameStr)

#define kPMOutputOrderStr "OutputOrder"

#define kPMOutputOrderKey CFSTR(kPMOutputOrderStr)

#define kPMOutputTypeStr kPMJobTicketPrelude "PMOutputType"

#define kPMOutputTypeKey CFSTR(kPMOutputTypeStr)

#define kPMOutputTypeListStr kPMPrinterInfoPrelude "PMOutputTypeList"

#define kPMOutputTypeListKey CFSTR(kPMOutputTypeListStr)

#define kPMPPDNameStr kPMPrinterInfoPrelude "PPD"

#define kPMPPDNameKey CFSTR(kPMPPDNameStr)

#define kPMPPDPaperNameStr kPMPaperInfoPrelude "ppd.PMPaperName"

#define kPMPPDPaperNameKey CFSTR(kPMPPDPaperNameStr)

#define kPMPSErrorHandlerStr kPMPrintSettingsPrelude "PMPSErrorHandler"

#define kPMPSErrorHandlerKey CFSTR(kPMPSErrorHandlerStr)

#define kPMPSErrorOnScreenStr kPMPrintSettingsPrelude "PMPSErrorOnScreen"

#define kPMPSErrorOnScreenKey CFSTR(kPMPSErrorOnScreenStr)

#define kPMPSTraySwitchStr kPMPrintSettingsPrelude "PMPSTraySwitch"

#define kPMPSTraySwitchKey CFSTR(kPMPSTraySwitchStr)

#define kPMPageBackupRecordDataStr kPMPageFormatPrelude "BackupPrintRecord"

#define kPMPageBackupRecordDataKey CFSTR(kPMPageBackupRecordDataStr)

#define kPMPageBackupRecordHdlStr kPMPageFormatPrelude "BackupPrintRecordHandle"

#define kPMPageBackupRecordHdlKey CFSTR(kPMPageBackupRecordHdlStr)

#define kPMPageCustomDialogHdlStr kPMPageFormatPrelude "CustomDialogRecord"

#define kPMPageCustomDialogHdlKey CFSTR(kPMPageCustomDialogHdlStr)

#define kPMPageFormatTicket CFSTR( "com.apple.print.PageFormatTicket" )

#define kPMPageOrientationStr kPMPageFormatPrelude "PMOrientation"

#define kPMPageOrientationKey CFSTR(kPMPageOrientationStr)

#define kPMPageRangeStr kPMPrintSettingsPrelude "PMPageRange"

#define kPMPageRangeKey CFSTR(kPMPageRangeStr)

#define kPMPageScalingHorizontalStr kPMPageFormatPrelude "PMScaling"

#define kPMPageScalingHorizontalKey CFSTR(kPMPageScalingHorizontalStr)

#define kPMPageScalingVerticalStr kPMPageFormatPrelude "PMVerticalScaling"

#define kPMPageScalingVerticalKey CFSTR(kPMPageScalingVerticalStr)

#define kPMPageSetStr "page-set"

#define kPMPageSetKey CFSTR(kPMPageSetStr)

#define kPMPageTicket CFSTR( "com.apple.print.PageTicket" )

#define kPMPageTicketPrelude "com.apple.print.PageTicket."

#define kPMPaperInfoTicket CFSTR( "com.apple.print.PaperInfoTicket" )

#define kPMPaperNameStr kPMPaperInfoPrelude "PMPaperName"

#define kPMPaperNameKey CFSTR(kPMPaperNameStr)

#define kPMPaperSourceStr kPMPrintSettingsPrelude "PMPaperSource"

#define kPMPaperSourceKey CFSTR(kPMPaperSourceStr)

#define kPMPaperTypeStr kPMPrintSettingsPrelude "PMPaperType"

#define kPMPaperTypeKey CFSTR(kPMPaperTypeStr)

#define kPMPhaseStr kPMJobTicketPrelude "PMPrintingPhase"

#define kPMPhaseKey CFSTR(kPMPhaseStr)

#define kPMPostScriptLevelStr kPMPrinterInfoPrelude "PMPostScriptLevel"

#define kPMPostScriptLevelKey CFSTR(kPMPostScriptLevelStr)

#define kPMPostScriptRevisionStr kPMPrinterInfoPrelude "PMPSRevision"

#define kPMPostScriptRevisionKey CFSTR(kPMPostScriptRevisionStr)

#define kPMPostScriptTrueTypeFontRasterizerStr kPMPrinterInfoPrelude "PMPSTTRasterizer"

#define kPMPostScriptTrueTypeFontRasterizerKey CFSTR(kPMPostScriptTrueTypeFontRasterizerStr)

#define kPMPostScriptVersionStr kPMPrinterInfoPrelude "PMPSVersion"

#define kPMPostScriptVersionKey CFSTR(kPMPostScriptVersionStr)

#define kPMPreviewStr kPMPrintSettingsPrelude "PMPreview"

#define kPMPreviewKey CFSTR(kPMPreviewStr)

#define kPMPrimaryPaperFeedStr kPMPrintSettingsPrelude "PMPrimaryPaperFeed"

#define kPMPrimaryPaperFeedKey CFSTR(kPMPrimaryPaperFeedStr)

#define kPMPrintBackupRecordDataStr kPMPrintSettingsPrelude "BackupPrintRecord"

#define kPMPrintBackupRecordDataKey CFSTR(kPMPrintBackupRecordDataStr)

#define kPMPrintBackupRecordHdlStr kPMPrintSettingsPrelude "BackupPrintRecordHandle"

#define kPMPrintBackupRecordHdlKey CFSTR(kPMPrintBackupRecordHdlStr)

#define kPMPrintCustomDialogHdlStr kPMPrintSettingsPrelude "CustomDialogRecord"

#define kPMPrintCustomDialogHdlKey CFSTR(kPMPrintCustomDialogHdlStr)

#define kPMPrintOrientationStr kPMPrintSettingsPrelude "PMOrientation"

#define kPMPrintOrientationKey CFSTR(kPMPrintOrientationStr)

#define kPMPrintScalingAlignmentStr kPMPrintSettingsPrelude "PMScalingAlignment"

#define kPMPrintScalingAlignmentKey CFSTR(kPMPrintScalingAlignmentStr)

#define kPMPrintScalingHorizontalStr kPMPrintSettingsPrelude "PMScaling"

#define kPMPrintScalingHorizontalKey CFSTR(kPMPrintScalingHorizontalStr)

#define kPMPrintScalingVerticalStr kPMPrintSettingsPrelude "PMVerticalScaling"

#define kPMPrintScalingVerticalKey CFSTR(kPMPrintScalingVerticalStr)

#define kPMPrintSettingsTicket CFSTR( "com.apple.print.PrintSettingsTicket" )

#define kPMPrinterAddressStr kPMPrinterInfoPrelude "PMPrinterAddress"

#define kPMPrinterAddressKey CFSTR(kPMPrinterAddressStr)

#define kPMPrinterFontStr kPMPrinterInfoPrelude "Printer Fonts"

#define kPMPrinterFontKey CFSTR(kPMPrinterFontStr)

#define kPMPrinterInfoTicket CFSTR( "com.apple.print.PrinterInfoTicket" )

#define kPMPrinterIsPostScriptDriverStr kPMPrinterInfoPrelude "PMIsPostScriptDriver"

#define kPMPrinterIsPostScriptDriverKey CFSTR(kPMPrinterIsPostScriptDriverStr)

#define kPMPrinterLongNameStr kPMPrinterInfoPrelude "PMPrinterLongName"

#define kPMPrinterLongNameKey CFSTR(kPMPrinterLongNameStr)

#define kPMPrinterMaxResStr kPMPrinterInfoPrelude "PMPrinterMaxRes"

#define kPMPrinterMaxResKey CFSTR(kPMPrinterMaxResStr)

#define kPMPrinterMinResStr kPMPrinterInfoPrelude "PMPrinterMinRes"

#define kPMPrinterMinResKey CFSTR(kPMPrinterMinResStr)

#define kPMPrinterModuleFormatStr kPMDocumentTicketPrelude "PMDocPMInputFormat"

#define kPMPrinterModuleFormatKey CFSTR(kPMPrinterModuleFormatStr)

#define kPMPrinterShortNameStr kPMPrinterInfoPrelude "PMPrinterShortName"

#define kPMPrinterShortNameKey CFSTR(kPMPrinterShortNameStr)

#define kPMPrinterSuggestedResStr kPMPrinterInfoPrelude "PMPrinterSuggestedRes"

#define kPMPrinterSuggestedResKey CFSTR(kPMPrinterSuggestedResStr)

#define kPMQualityStr kPMPrintSettingsPrelude "PMQuality"

#define kPMQualityKey CFSTR(kPMQualityStr)

#define kPMRequestedPixelFormatStr kPMConverterSetupPrelude "PMPixelFormat"

#define kPMRequestedPixelFormatKey CFSTR(kPMRequestedPixelFormatStr)

#define kPMRequestedPixelLayoutStr kPMConverterSetupPrelude "PMPixelLayout"

#define kPMRequestedPixelLayoutKey CFSTR(kPMRequestedPixelLayoutStr)

#define kPMRequiredBandHeightStr kPMConverterSetupPrelude "PMRequiredBandHeight"

#define kPMRequiredBandHeightKey CFSTR(kPMRequiredBandHeightStr)

#define kPMSecondaryPaperFeedStr kPMPrintSettingsPrelude "PMSecondaryPaperFeed"

#define kPMSecondaryPaperFeedKey CFSTR(kPMSecondaryPaperFeedStr)

#define kPMSpoolFormatStr kPMDocumentTicketPrelude "PMSpoolFormat"

#define kPMSpoolFormatKey CFSTR(kPMSpoolFormatStr)

#define kPMSupportsColorStr kPMPrinterInfoPrelude "PMSupportsColor"

#define kPMSupportsColorKey CFSTR(kPMSupportsColorStr)

#define kPMTicketList CFSTR( "com.apple.print.TicketList" )

#define kPMTicketListPrelude "com.apple.print.TicketList."

#define kPMTopLevel ((UInt32)0)

#define kPMTotalBeginPagesStr kPMPrintSettingsPrelude "PMTotalBeginPages"

#define kPMTotalBeginPagesKey CFSTR(kPMTotalBeginPagesStr)

#define kPMTotalMemAvailableStr kPMPrinterInfoPrelude "PMTotalMemAvailable"

#define kPMTotalMemAvailableKey CFSTR(kPMTotalMemAvailableStr)

#define kPMTotalMemInstalledStr kPMPrinterInfoPrelude "PMTotalMemInstalled"

#define kPMTotalMemInstalledKey CFSTR(kPMTotalMemInstalledStr)

#define kPMTotalSidesImagedStr kPMPrintSettingsPrelude "PMTotalSidesImaged"

#define kPMTotalSidesImagedKey CFSTR(kPMTotalSidesImagedStr)

#define kPMTransparentCommStr kPMPrinterInfoPrelude "PMTransparentComm"

#define kPMTransparentCommKey CFSTR(kPMTransparentCommStr)

#define kPMUnadjustedPageRectStr kPMPaperInfoPrelude "PMUnadjustedPageRect"

#define kPMUnadjustedPageRectKey CFSTR(kPMUnadjustedPageRectStr)

#define kPMUnadjustedPaperRectStr kPMPaperInfoPrelude "PMUnadjustedPaperRect"

#define kPMUnadjustedPaperRectKey CFSTR(kPMUnadjustedPaperRectStr)

#define kPMUserLanguageStr kPMJobTicketPrelude "PMUserLanguage"

#define kPMWhiteSkippingEnabledStr kPMConverterSetupPrelude "PMWhiteSpaceSkipping"

#define kPMWhiteSkippingEnabledKey CFSTR(kPMWhiteSkippingEnabledStr)

#define kPMApplicationNameKey CFSTR(kPMApplicationNameStr)

#define kPMDoesCopiesKey CFSTR(kPMDoesCopiesStr)

#define kPMUserLanguageKey CFSTR(kPMUserLanguageStr)

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketCreate(CFAllocatorRef allocator, CFStringRef ticketType, PMTicketRef *newTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketCopy(CFAllocatorRef allocator, PMTicketRef sourceTicket, PMTicketRef *destinationTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetRetainCount(PMTicketRef ticket, CFIndex *retainCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketRetain(PMTicketRef ticket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketRelease(PMTicketRef ticket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketReleaseAndClear(PMTicketRef *ticket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetLockedState(PMTicketRef ticket, Boolean *lockedState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketConfirmTicket(PMTicketRef ticket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketValidate(PMTicketRef ticket, PMTemplateRef verifyingTemplate, CFArrayRef *invalidItems) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetType(PMTicketRef ticket, CFStringRef *ticketType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetEnumType(PMTicketRef ticket, PMTicketType *ticketType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetAllocator(PMTicketRef ticket, CFAllocatorRef *allocator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetAPIVersion(PMTicketRef ticket, CFStringRef *apiVersion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketToXML(PMTicketRef ticket, CFDataRef *anXMLTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketWriteXMLToFile(PMTicketRef ticket, const char *path) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketWriteXML(PMTicketRef ticket, FILE *file) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMXMLToTicket(CFAllocatorRef allocator, CFDataRef anXMLTicket, PMTicketRef *ticket, CFStringRef *conversionError) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketReadXMLFromFile(CFAllocatorRef allocator, const char *path, PMTicketRef *ticket, CFStringRef *errorString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetCFString(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFStringRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetPString(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, ConstStringPtr value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetCString(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const char *value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetCStringArray(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const char **cStringArray, UInt32 count, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetCFNumber(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFNumberRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetSInt32(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, SInt32 value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetSInt32Array(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const SInt32 *sInt32Array, UInt32 count, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetUInt32(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, UInt32 value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetUInt32Array(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const UInt32 *uInt32Array, UInt32 count, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetDouble(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, double value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetDoubleArray(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const double *array, UInt32 count, Boolean changeable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetPMResolution(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, PMResolution *value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetPMResolutionArray(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, PMResolution *pmResolutionArray, UInt32 count, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetPMRect(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, PMRect *value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetPMRectArray(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, PMRect *pmRectArray, UInt32 count, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetCFData(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFDataRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetBytes(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const UInt8 *data, UInt32 size, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetCFBoolean(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFBooleanRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetBoolean(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, Boolean value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetCFDate(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFDateRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetCFArray(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFArrayRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetCFDictionary(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFDictionaryRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetTemplate(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, PMTemplateRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetItem(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFTypeRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetMetaItem(PMTicketRef ticket, CFStringRef key, CFTypeRef item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketFillFromArray(PMTicketRef ticket, CFStringRef clientID, const PMTicketItemStruct *items, UInt32 itemCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketCopyItem(PMTicketRef sourceTicket, PMTicketRef destTicket, CFStringRef clientID, CFStringRef key, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketIsItemLocked(PMTicketRef ticket, CFStringRef key, Boolean *locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketLockItem(PMTicketRef ticket, CFStringRef clientID, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketUnlockItem(PMTicketRef ticket, CFStringRef clientID, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketDeleteItem(PMTicketRef ticket, CFStringRef clientID, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketReleaseItem(PMTicketRef ticket, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern Boolean PMTicketContainsItem(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetCFString(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFStringRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetPString(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, UInt32 bufferSize, CFStringEncoding encoding, StringPtr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetCString(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, UInt32 bufferSize, CFStringEncoding encoding, char *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetCFNumber(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFNumberRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetSInt32(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, SInt32 *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetUInt32(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, UInt32 *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetDouble(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, double *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetPMResolution(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, PMResolution *res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetPMRect(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, PMRect *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetCFData(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFDataRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetBytes(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, UInt8 *data, UInt32 *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetCFBoolean(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFBooleanRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetBoolean(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, Boolean *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetCFDate(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFDateRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetCFArray(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFArrayRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetCFDictionary(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFDictionaryRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketCreateTemplate(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, PMTemplateRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetItem(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFTypeRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetMetaItem(PMTicketRef ticket, CFStringRef key, CFTypeRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketSetTicket(PMTicketRef ticket, PMTicketRef ticketToAdd, UInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketContainsTicket(PMTicketRef ticket, CFStringRef requestedType, UInt32 index, Boolean *exists) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetTicket(PMTicketRef ticket, CFStringRef requestedType, UInt32 index, PMTicketRef *retrievedTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketRemoveTicket(PMTicketRef ticket, CFStringRef typeToRemove, UInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMTicketGetPPDDict(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFMutableDictionaryRef *dict) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern CFArrayRef PMTicketCopyKeys(PMTicketRef ticket) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern CFDictionaryRef PMTicketCreateDict(PMTicketRef ticket) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMSessionGetTicketFromSession(PMPrintSession session, CFStringRef key, PMTicketRef *theTicket) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern OSStatus PMSessionGetTemplateFromSession(PMPrintSession session, CFStringRef key, PMTemplateRef *theTemplate) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PMTICKET__ */
