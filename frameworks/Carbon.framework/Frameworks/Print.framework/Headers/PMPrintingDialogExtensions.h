/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/Print/PMPrintingDialogExtensions*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PMPRINTINGDIALOGEXTENSIONS__
#define __PMPRINTINGDIALOGEXTENSIONS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<PrintCore/PrintCore.h>)
#include <PrintCore/PrintCore.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern CFStringRef PMCreateLocalizedPaperSizeCFString(PMTicketRef listofPaperTickets, UInt16 paperToUse) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern CFStringRef PMCreatePaperSizeCFString(PMTicketRef selectedPaper) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
extern void PMUpdatePrintButton(PMDestinationType dest) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PMPRINTINGDIALOGEXTENSIONS__ */
