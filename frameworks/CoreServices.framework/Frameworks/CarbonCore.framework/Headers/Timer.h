/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Timer*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __TIMER__
#define __TIMER__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/OSUtils.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct TMTask TMTask;

typedef TMTask *TMTaskPtr;

typedef void (*TimerProcPtr)(TMTaskPtr tmTaskPtr);
typedef TimerProcPtr TimerUPP;
extern TimerUPP NewTimerUPP(TimerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTimerUPP(TimerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeTimerUPP(TMTaskPtr tmTaskPtr, TimerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct TMTask {
    QElemPtr qLink;
    SInt16 qType;
    TimerUPP tmAddr;
#if __LP64__
    long tmCount;
#else
    SInt32 tmCount;
#endif
#if __LP64__
    long tmWakeUp;
#else
    SInt32 tmWakeUp;
#endif
#if __LP64__
    long tmReserved;
#else
    SInt32 tmReserved;
#endif
};

extern void InsTime(QElemPtr taskp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InsXTime(QElemPtr taskp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RmvTime(QElemPtr taskp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PrimeTime(QElemPtr taskp, SInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Microseconds(UnsignedWide *microTickCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InstallTimeTask(QElemPtr tmTaskPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InstallXTimeTask(QElemPtr tmTaskPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PrimeTimeTask(QElemPtr tmTaskPtr, SInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveTimeTask(QElemPtr tmTaskPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TIMER__ */
