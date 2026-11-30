/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/TSMTE*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __TSMTE__
#define __TSMTE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/TextEdit.h>
#include <HIToolbox/TextServices.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct TSMTERec TSMTERec;

enum {
    kTSMTESignature = 'tmTE',
    kTSMTEDialog = 'tmDI',
};

enum {
    kTSMTEAutoScroll = 1,
};

typedef void (*TSMTEPreUpdateProcPtr)(TEHandle textH, long refCon);
typedef TSMTEPreUpdateProcPtr TSMTEPreUpdateUPP;
extern TSMTEPreUpdateUPP NewTSMTEPreUpdateUPP(TSMTEPreUpdateProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTSMTEPreUpdateUPP(TSMTEPreUpdateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeTSMTEPreUpdateUPP(TEHandle textH, long refCon, TSMTEPreUpdateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*TSMTEPostUpdateProcPtr)(TEHandle textH, long fixLen, long inputAreaStart, long inputAreaEnd, long pinStart, long pinEnd, long refCon);
typedef TSMTEPostUpdateProcPtr TSMTEPostUpdateUPP;
extern TSMTEPostUpdateUPP NewTSMTEPostUpdateUPP(TSMTEPostUpdateProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTSMTEPostUpdateUPP(TSMTEPostUpdateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeTSMTEPostUpdateUPP(TEHandle textH, long fixLen, long inputAreaStart, long inputAreaEnd, long pinStart, long pinEnd, long refCon, TSMTEPostUpdateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct TSMTERec {
    TEHandle textH;
    TSMTEPreUpdateUPP preUpdateProc;
    TSMTEPostUpdateUPP postUpdateProc;
    long updateFlag;
    long refCon;
};
#endif

typedef TSMTERec *TSMTERecPtr;

typedef TSMTERecPtr *TSMTERecHandle;

extern Boolean IsTSMTEDialog(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TSMDocumentID GetTSMTEDialogDocumentID(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TSMTERecHandle GetTSMTEDialogTSMTERecHandle(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTSMTEDialogDocumentID(DialogRef dialog, TSMDocumentID documentID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTSMTEDialogTSMTERecHandle(DialogRef dialog, TSMTERecHandle tsmteRecHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TSMTE__ */
