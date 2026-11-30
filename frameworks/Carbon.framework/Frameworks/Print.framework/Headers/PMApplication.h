/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/Print/PMApplication*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PMAPPLICATION__
#define __PMAPPLICATION__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Dialogs.h>
#if !defined(__has_include) || __has_include(<PrintCore/PrintCore.h>)
#include <PrintCore/PrintCore.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef void (*PMItemProcPtr)(DialogRef theDialog, short item);
typedef PMItemProcPtr PMItemUPP;
extern PMItemUPP NewPMItemUPP(PMItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposePMItemUPP(PMItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokePMItemUPP(DialogRef theDialog, short item, PMItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*PMPrintDialogInitProcPtr)(PMPrintSettings printSettings, PMDialog *theDialog);
typedef PMPrintDialogInitProcPtr PMPrintDialogInitUPP;
extern PMPrintDialogInitUPP NewPMPrintDialogInitUPP(PMPrintDialogInitProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposePMPrintDialogInitUPP(PMPrintDialogInitUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokePMPrintDialogInitUPP(PMPrintSettings printSettings, PMDialog *theDialog, PMPrintDialogInitUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*PMPageSetupDialogInitProcPtr)(PMPageFormat pageFormat, PMDialog *theDialog);
typedef PMPageSetupDialogInitProcPtr PMPageSetupDialogInitUPP;
extern PMPageSetupDialogInitUPP NewPMPageSetupDialogInitUPP(PMPageSetupDialogInitProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposePMPageSetupDialogInitUPP(PMPageSetupDialogInitUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokePMPageSetupDialogInitUPP(PMPageFormat pageFormat, PMDialog *theDialog, PMPageSetupDialogInitUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*PMSheetDoneProcPtr)(PMPrintSession printSession, WindowRef documentWindow, Boolean accepted);
typedef PMSheetDoneProcPtr PMSheetDoneUPP;
extern PMSheetDoneUPP NewPMSheetDoneUPP(PMSheetDoneProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposePMSheetDoneUPP(PMSheetDoneUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokePMSheetDoneUPP(PMPrintSession printSession, WindowRef documentWindow, Boolean accepted, PMSheetDoneUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionBeginDocument(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionBeginCGDocument(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat pageFormat) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PMSessionEndDocument(PMPrintSession printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionBeginPage(PMPrintSession printSession, PMPageFormat pageFormat, const PMRect *pageFrame) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionEndPage(PMPrintSession printSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPageSetupDialog(PMPrintSession printSession, PMPageFormat pageFormat, Boolean *accepted) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPrintDialog(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat constPageFormat, Boolean *accepted) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPageSetupDialogInit(PMPrintSession printSession, PMPageFormat pageFormat, PMDialog *newDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPrintDialogInit(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat constPageFormat, PMDialog *newDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPrintDialogMain(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat constPageFormat, Boolean *accepted, PMPrintDialogInitUPP myInitProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionPageSetupDialogMain(PMPrintSession printSession, PMPageFormat pageFormat, Boolean *accepted, PMPageSetupDialogInitUPP myInitProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionUseSheets(PMPrintSession printSession, WindowRef documentWindow, PMSheetDoneUPP sheetDoneProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSessionEnablePrinterPresets(PMPrintSession session, CFStringRef graphicsType) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMSessionDisablePrinterPresets(PMPrintSession session) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMGetDialogPtr(PMDialog pmDialog, DialogRef *theDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetModalFilterProc(PMDialog pmDialog, ModalFilterUPP *filterProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetModalFilterProc(PMDialog pmDialog, ModalFilterUPP filterProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetItemProc(PMDialog pmDialog, PMItemUPP *itemProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetItemProc(PMDialog pmDialog, PMItemUPP itemProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetDialogAccepted(PMDialog pmDialog, Boolean *process) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetDialogAccepted(PMDialog pmDialog, Boolean process) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMGetDialogDone(PMDialog pmDialog, Boolean *done) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMSetDialogDone(PMDialog pmDialog, Boolean done) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMBeginDocument(PMPrintSettings printSettings, PMPageFormat pageFormat, PMPrintContext *printContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMEndDocument(PMPrintContext printContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMBeginPage(PMPrintContext printContext, const PMRect *pageFrame) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMEndPage(PMPrintContext printContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPageSetupDialog(PMPageFormat pageFormat, Boolean *accepted) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrintDialog(PMPrintSettings printSettings, PMPageFormat constPageFormat, Boolean *accepted) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPageSetupDialogInit(PMPageFormat pageFormat, PMDialog *newDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrintDialogInit(PMPrintSettings printSettings, PMDialog *newDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrintDialogInitWithPageFormat(PMPrintSettings printSettings, PMPageFormat constPageFormat, PMDialog *newDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPrintDialogMain(PMPrintSettings printSettings, PMPageFormat constPageFormat, Boolean *accepted, PMPrintDialogInitUPP myInitProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMPageSetupDialogMain(PMPageFormat pageFormat, Boolean *accepted, PMPageSetupDialogInitUPP myInitProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OptionBits PMPrintDialogOptionFlags;

enum {
    kPMHideInlineItems = 0,
    kPMShowDefaultInlineItems = 1 << 15,
    kPMShowInlineCopies = 1 << 0,
    kPMShowInlinePageRange = 1 << 1,
    kPMShowInlinePageRangeWithSelection = 1 << 6,
    kPMShowInlinePaperSize = 1 << 2,
    kPMShowInlineOrientation = 1 << 3,
    kPMShowInlineScale = 1 << 7,
    kPMShowPageAttributesPDE = 1 << 8,
};

extern OSStatus PMShowPrintDialogWithOptions(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat pageFormat, PMPrintDialogOptionFlags printDialogOptions, Boolean *accepted) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMShowPrintDialogWithOptionsAsSheet(PMPrintSession printSession, PMPrintSettings printSettings, PMPageFormat pageFormat, PMPrintDialogOptionFlags printDialogOptions, WindowRef documentWindow, PMSheetDoneUPP sheetDoneProc) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus PMShowPageSetupDialogAsSheet(PMPrintSession printSession, PMPageFormat pageFormat, WindowRef documentWindow, PMSheetDoneUPP sheetDoneProc) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PMAPPLICATION__ */
