/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/PrintCore/PMCore*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PMCORE__
#define __PMCORE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ColorSync/CMTypes.h>
#include <PrintCore/PMDefinitions.h>
#include <QD/Quickdraw.h>
#include <CoreGraphics/CoreGraphics.h>
#include <ColorSync/CMTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef const void *PMObject;

extern OSStatus PMRetain(PMObject object) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMRelease(PMObject object) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMCreateSession(PMPrintSession *printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionError(PMPrintSession printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionSetError(PMPrintSession printSession, OSStatus printError) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionBeginDocumentNoDialog(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionBeginCGDocumentNoDialog(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMSessionEndDocumentNoDialog(PMPrintSession printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionBeginPageNoDialog(PMPrintSession printSession, PMPageFormat pageFormat, const PMRect *pageFrame) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionEndPageNoDialog(PMPrintSession printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionSetDocumentFormatGeneration(PMPrintSession printSession, CFStringRef docFormat, CFArrayRef graphicsContexts, CFTypeRef options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionGetDocumentFormatGeneration(PMPrintSession printSession, CFStringRef *docFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionGetGraphicsContext(PMPrintSession printSession, CFStringRef graphicsContext, void **graphicsContextRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionGetCGGraphicsContext(PMPrintSession printSession, CGContextRef *context) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMSessionSetIdleProc(PMPrintSession printSession, PMIdleUPP idleProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionSetDataInSession(PMPrintSession printSession, CFStringRef key, CFTypeRef data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionGetDataFromSession(PMPrintSession printSession, CFStringRef key, CFTypeRef *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionCreatePrinterList(PMPrintSession printSession, CFArrayRef *printerList, CFIndex *currentIndex, PMPrinter *currentPrinter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionGetCurrentPrinter(PMPrintSession printSession, PMPrinter *currentPrinter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionSetCurrentPrinter(PMPrintSession session, CFStringRef printerName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionSetCurrentPMPrinter(PMPrintSession session, PMPrinter printer) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMSessionSetDestination(PMPrintSession printSession, PMPrintSettings printSettings, PMDestinationType destType, CFStringRef destFormat, CFURLRef destLocation) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus PMSessionGetDestinationType(PMPrintSession printSession, PMPrintSettings printSettings, PMDestinationType *destTypeP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus PMSessionCopyDestinationFormat(PMPrintSession printSession, PMPrintSettings printSettings, CFStringRef *destFormatP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus PMSessionCopyDestinationLocation(PMPrintSession printSession, PMPrintSettings printSettings, CFURLRef *destLocationP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus PMSessionCopyOutputFormatList(PMPrintSession printSession, PMDestinationType destType, CFArrayRef *documentFormatP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus PMSessionCreatePageFormatList(PMPrintSession printSession, PMPrinter printer, CFArrayRef *pageFormatList) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus PMSessionIsDocumentFormatSupported(PMPrintSession printSession, CFStringRef docFormat, Boolean *supported) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionGetDocumentFormatSupported(PMPrintSession printSession, CFArrayRef *docFormats, UInt32 limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionDefaultPrintSettings(PMPrintSession printSession, PMPrintSettings printSettings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionDefaultPageFormat(PMPrintSession printSession, PMPageFormat pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionValidatePrintSettings(PMPrintSession printSession, PMPrintSettings printSettings, Boolean *changed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionValidatePageFormat(PMPrintSession printSession, PMPageFormat pageFormat, Boolean *changed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionGeneral(PMPrintSession printSession, Ptr pData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionConvertOldPrintRecord(PMPrintSession printSession, Handle printRecordHandle, PMPrintSettings *printSettings, PMPageFormat *pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionMakeOldPrintRecord(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat pageFormat, Handle *printRecordHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionEnableColorSync(PMPrintSession printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionDisableColorSync(PMPrintSession printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPostScriptBegin(PMPrintSession printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPostScriptEnd(PMPrintSession printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPostScriptHandle(PMPrintSession printSession, Handle psHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPostScriptData(PMPrintSession printSession, Ptr psPtr, Size len) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPostScriptFile(PMPrintSession printSession, FSSpec *psFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionSetPSInjectionData(PMPrintSession printSession, PMPrintSettings printSettings, CFArrayRef injectionDictArray) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMCopyAvailablePPDs(PMPPDDomain domain, CFArrayRef *ppds) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMCopyLocalizedPPD(CFURLRef ppd, CFURLRef *localizedPPD) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMCopyPPDData(CFURLRef ppd, CFDataRef *data) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMCreatePageFormat(PMPageFormat *pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMCreatePrintSettings(PMPrintSettings *printSettings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMCopyPageFormat(PMPageFormat formatSrc, PMPageFormat formatDest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMCopyPrintSettings(PMPrintSettings settingSrc, PMPrintSettings settingDest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMFlattenPageFormat(PMPageFormat pageFormat, Handle *flatFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMUnflattenPageFormat(Handle flatFormat, PMPageFormat *pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMFlattenPrintSettings(PMPrintSettings printSettings, Handle *flatSettings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMUnflattenPrintSettings(Handle flatSettings, PMPrintSettings *printSettings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMFlattenPageFormatToCFData(PMPageFormat pageFormat, CFDataRef *flatFormat) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMUnflattenPageFormatWithCFData(CFDataRef flatFormat, PMPageFormat *pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMFlattenPrintSettingsToCFData(PMPrintSettings printSettings, CFDataRef *flatSetting) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMUnflattenPrintSettingsWithCFData(CFDataRef flatSetting, PMPrintSettings *printSettings) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMPageFormatCreateDataRepresentation(PMPageFormat pageFormat, CFDataRef *data, PMDataFormat format) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPageFormatCreateWithDataRepresentation(CFDataRef data, PMPageFormat *pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPrintSettingsCreateDataRepresentation(PMPrintSettings printSettings, CFDataRef *data, PMDataFormat format) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPrintSettingsCreateWithDataRepresentation(CFDataRef data, PMPrintSettings *printSettings) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMGetAdjustedPageRect(PMPageFormat pageFormat, PMRect *pageRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetAdjustedPaperRect(PMPageFormat pageFormat, PMRect *paperRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetUnadjustedPageRect(PMPageFormat pageFormat, PMRect *pageRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetUnadjustedPaperRect(PMPageFormat pageFormat, PMRect *paperRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetAdjustedPageRect(PMPageFormat pageFormat, const PMRect *pageRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetUnadjustedPaperRect(PMPageFormat pageFormat, const PMRect *paperRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetOrientation(PMPageFormat pageFormat, PMOrientation *orientation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetOrientation(PMPageFormat pageFormat, PMOrientation orientation, Boolean lock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetPhysicalPaperSize(PMPageFormat pageFormat, PMRect *paperSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetPhysicalPaperSize(PMPageFormat pageFormat, const PMRect *paperSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetPhysicalPageSize(PMPageFormat pageFormat, PMRect *pageSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetScale(PMPageFormat pageFormat, double *scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetScale(PMPageFormat pageFormat, double scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetResolution(PMPageFormat pageFormat, PMResolution *res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetResolution(PMPageFormat pageFormat, const PMResolution *res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetPageFormatExtendedData(PMPageFormat pageFormat, OSType dataID, UInt32 *size, void *extendedData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetPageFormatExtendedData(PMPageFormat pageFormat, OSType dataID, UInt32 size, void *extendedData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetPageFormatPaper(PMPageFormat format, PMPaper *paper) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMCreatePageFormatWithPMPaper(PMPageFormat *pageFormat, PMPaper paper) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPageFormatGetPrinterID(PMPageFormat pageFormat, CFStringRef *printerID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMGetPrintSettingsExtendedData(PMPrintSettings printSettings, OSType dataID, UInt32 *size, void *extendedData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetPrintSettingsExtendedData(PMPrintSettings printSettings, OSType dataID, UInt32 size, void *extendedData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetCollate(PMPrintSettings printSettings, Boolean *collate) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMSetCollate(PMPrintSettings printSettings, Boolean collate) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMGetCopies(PMPrintSettings printSettings, UInt32 *copies) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetCopies(PMPrintSettings printSettings, UInt32 copies, Boolean lock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetFirstPage(PMPrintSettings printSettings, UInt32 *first) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetFirstPage(PMPrintSettings printSettings, UInt32 first, Boolean lock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetLastPage(PMPrintSettings printSettings, UInt32 *last) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetLastPage(PMPrintSettings printSettings, UInt32 last, Boolean lock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetPageRange(PMPrintSettings printSettings, UInt32 *minPage, UInt32 *maxPage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetPageRange(PMPrintSettings printSettings, UInt32 minPage, UInt32 maxPage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetColorMode(PMPrintSettings printSettings, PMColorMode *colorMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetColorMode(PMPrintSettings printSettings, PMColorMode colorMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetDuplex(PMPrintSettings printSettings, PMDuplexMode *duplexSetting) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMSetDuplex(PMPrintSettings printSettings, PMDuplexMode duplexSetting) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMGetJobNameCFString(PMPrintSettings printSettings, CFStringRef *name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetJobNameCFString(PMPrintSettings printSettings, CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetJobName(PMPrintSettings printSettings, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetJobName(PMPrintSettings printSettings, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrintSettingsGetJobName(PMPrintSettings printSettings, CFStringRef *name) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMPrintSettingsSetJobName(PMPrintSettings printSettings, CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMPrintSettingsGetValue(PMPrintSettings printSettings, CFStringRef key, CFTypeRef *value) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPrintSettingsSetValue(PMPrintSettings printSettings, CFStringRef key, CFTypeRef value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPrintSettingsCopyAsDictionary(PMPrintSettings printSettings, CFDictionaryRef *settingsDictionary) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPrintSettingsCopyKeys(PMPrintSettings printSettings, CFArrayRef *settingsKeys) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPrintSettingsToOptions(PMPrintSettings printSettings, char **options) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPrintSettingsToOptionsWithPrinterAndPageFormat(PMPrintSettings printSettings, PMPrinter printer, PMPageFormat pageFormat, char **options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFStringRef PMPrinterGetName(PMPrinter printer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern CFStringRef PMPrinterGetID(PMPrinter printer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern CFStringRef PMPrinterGetLocation(PMPrinter printer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPrinterGetState(PMPrinter printer, PMPrinterState *state) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPrinterGetDeviceURI(PMPrinter printer, CFURLRef *deviceURI) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPrinterCopyDeviceURI(PMPrinter printer, CFURLRef *deviceURI) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMPrinterGetMakeAndModelName(PMPrinter printer, CFStringRef *makeAndModel) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPrinterGetDescriptionURL(PMPrinter printer, CFStringRef descriptionType, CFURLRef *fileURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrinterCopyDescriptionURL(PMPrinter printer, CFStringRef descriptionType, CFURLRef *fileURL) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMPrinterGetLanguageInfo(PMPrinter printer, PMLanguageInfo *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrinterGetDriverCreator(PMPrinter printer, OSType *creator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrinterGetDriverReleaseInfo(PMPrinter printer, VersRec *release) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrinterGetPrinterResolutionCount(PMPrinter printer, UInt32 *countP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrinterGetPrinterResolution(PMPrinter printer, PMTag tag, PMResolution *res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrinterGetIndexedPrinterResolution(PMPrinter printer, UInt32 index, PMResolution *res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrinterGetOutputResolution(PMPrinter printer, PMPrintSettings printSettings, PMResolution *resolutionP) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPrinterSetOutputResolution(PMPrinter printer, PMPrintSettings printSettings, const PMResolution *resolutionP) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPrinterGetMimeTypes(PMPrinter printer, PMPrintSettings settings, CFArrayRef *mimeTypes) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPrinterGetPaperList(PMPrinter printer, CFArrayRef *paperList) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPrinterGetCommInfo(PMPrinter printer, Boolean *supportsTransparentP, Boolean *supportsEightBitP) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean PMPrinterIsFavorite(PMPrinter printer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean PMPrinterIsDefault(PMPrinter printer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean PMPrinterIsPostScriptCapable(PMPrinter printer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPrinterIsPostScriptPrinter(PMPrinter printer, Boolean *isPSPrinter) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPrinterIsRemote(PMPrinter printer, Boolean *isRemoteP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPrinterSetDefault(PMPrinter printer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern PMPrinter PMPrinterCreateFromPrinterID(CFStringRef printerID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPrinterCopyHostName(PMPrinter printer, CFStringRef *hostNameP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPrinterCopyPresets(PMPrinter printer, CFArrayRef *presetList) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPrinterWritePostScriptToURL(PMPrinter printer, PMPrintSettings settings, PMPageFormat format, CFStringRef mimeType, CFURLRef sourceFileURL, CFURLRef destinationFileURL) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPrinterPrintWithFile(PMPrinter printer, PMPrintSettings settings, PMPageFormat format, CFStringRef mimeType, CFURLRef fileURL) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPrinterPrintWithProvider(PMPrinter printer, PMPrintSettings settings, PMPageFormat format, CFStringRef mimeType, CGDataProviderRef provider) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMServerCreatePrinterList(PMServer server, CFArrayRef *printerList) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMServerLaunchPrinterBrowser(PMServer server, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPresetCopyName(PMPreset preset, CFStringRef *name) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPresetCreatePrintSettings(PMPreset preset, PMPrintSession session, PMPrintSettings *printSettings) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPresetGetAttributes(PMPreset preset, CFDictionaryRef *attributes) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPaperCreateCustom(PMPrinter printer, CFStringRef id, CFStringRef name, double width, double height, const PMPaperMargins *margins, PMPaper *paperP) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPaperGetWidth(PMPaper paper, double *paperWidth) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPaperGetHeight(PMPaper paper, double *paperHeight) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPaperGetMargins(PMPaper paper, PMPaperMargins *paperMargins) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPaperGetID(PMPaper paper, CFStringRef *paperID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMPaperGetPPDPaperName(PMPaper paper, CFStringRef *paperName) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPaperCreateLocalizedName(PMPaper paper, PMPrinter printer, CFStringRef *paperName) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMPaperGetPrinterID(PMPaper paper, CFStringRef *printerID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean PMPaperIsCustom(PMPaper paper) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMWorkflowCopyItems(CFArrayRef *workflowItems) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMWorkflowSubmitPDFWithOptions(CFURLRef workflowItem, CFStringRef title, const char *options, CFURLRef pdfFile) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMWorkflowSubmitPDFWithSettings(CFURLRef workflowItem, PMPrintSettings settings, CFURLRef pdfFile) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CGImageRef PMCGImageCreateWithEPSDataProvider(CGDataProviderRef epsDataProvider, CGImageRef epsPreview) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus PMGetGrafPtr(PMPrintContext printContext, GrafPtr *grafPort) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMBegin(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMEnd(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMError(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetError(OSStatus printError) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMNewPageFormat(PMPageFormat *pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMDisposePageFormat(PMPageFormat pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMNewPrintSettings(PMPrintSettings *printSettings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMDisposePrintSettings(PMPrintSettings printSettings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMDefaultPageFormat(PMPageFormat pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMDefaultPrintSettings(PMPrintSettings printSettings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMValidatePageFormat(PMPageFormat pageFormat, Boolean *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMValidatePrintSettings(PMPrintSettings printSettings, Boolean *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGeneral(Ptr pData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMConvertOldPrintRecord(Handle printRecordHandle, PMPrintSettings *printSettings, PMPageFormat *pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMMakeOldPrintRecord(PMPrintSettings printSettings, PMPageFormat pageFormat, Handle *printRecordHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMIsPostScriptDriver(Boolean *isPostScript) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetLanguageInfo(PMLanguageInfo *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetDriverCreator(OSType *creator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetDriverReleaseInfo(VersRec *release) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetPrinterResolutionCount(UInt32 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetPrinterResolution(PMTag tag, PMResolution *res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetIndexedPrinterResolution(UInt32 index, PMResolution *res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMEnableColorSync(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMDisableColorSync(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPostScriptBegin(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPostScriptEnd(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPostScriptHandle(Handle psHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPostScriptData(Ptr psPtr, Size len) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPostScriptFile(FSSpec *psFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetIdleProc(PMIdleUPP idleProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMCreateGenericPrinter(PMPrinter *printer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMPaperGetName(PMPaper paper, CFStringRef *paperName) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSStatus PMPrinterSendCommand(PMPrinter printer, CFStringRef commandString, CFStringRef jobTitle, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

extern OSStatus PMFlattenPageFormatToURL(PMPageFormat pageFormat, CFURLRef flattenFileURL) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMFlattenPrintSettingsToURL(PMPrintSettings printSettings, CFURLRef flattenFileURL) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMUnflattenPageFormatWithURL(CFURLRef unflattenFileURL, PMPageFormat *pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMUnflattenPrintSettingsWithURL(CFURLRef unflattenFileURL, PMPrintSettings *printSettings) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PMGetDestination(PMPrintSettings printSettings, PMDestinationType *destType, CFURLRef *fileURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetProfile(PMPrintSettings printSettings, PMTag tag, const CMProfileLocation *profile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPaperCreate(PMPrinter printer, CFStringRef id, CFStringRef name, double width, double height, const PMPaperMargins *margins, PMPaper *paperP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSStatus PMPrinterCopyState(PMPrinter printer, CFDictionaryRef *stateDict) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern OSStatus PMPrinterCreatePaperInfoListForMenu(PMPrinter printer, PMPageFormat pageFormat, CFArrayRef *paperInfoList) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PMCORE__ */
