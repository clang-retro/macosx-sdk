/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Notification*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __NOTIFICATION__
#define __NOTIFICATION__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct NMRec NMRec;

typedef NMRec *NMRecPtr;

typedef void (*NMProcPtr)(NMRecPtr requestPtr);
typedef NMProcPtr NMUPP;
extern NMUPP NewNMUPP(NMProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNMUPP(NMUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeNMUPP(NMRecPtr requestPtr, NMUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct NMRec {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 nmFlags;
#if __LP64__
    long nmPrivate;
#else
    SInt32 nmPrivate;
#endif
    SInt16 nmReserved;
    SInt16 nmMark;
    Handle nmIcon;
    Handle nmSound;
    StringPtr nmStr;
    ProcPtr nmResp;
#if __LP64__
    long nmRefCon;
#else
    SInt32 nmRefCon;
#endif
};

extern OSErr NMInstall(NMRecPtr nmptr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NMRemove(NMRecPtr nmptr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __NOTIFICATION__ */
