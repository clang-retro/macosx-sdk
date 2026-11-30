/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/TypeSelect*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __TYPESELECT__
#define __TYPESELECT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Events.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct TypeSelectRecord TypeSelectRecord;

typedef SInt16 TSCode;

enum {
    tsPreviousSelectMode = -1,
    tsNormalSelectMode = 0,
    tsNextSelectMode = 1,
};

struct TypeSelectRecord {
#if __LP64__
    UInt32 tsrLastKeyTime;
#else
    unsigned long tsrLastKeyTime;
#endif
    ScriptCode tsrScript;
    Str63 tsrKeyStrokes;
};

typedef Boolean (*IndexToStringProcPtr)(short item, ScriptCode *itemsScript, StringPtr *itemsStringPtr, void *yourDataPtr);
typedef IndexToStringProcPtr IndexToStringUPP;
extern IndexToStringUPP NewIndexToStringUPP(IndexToStringProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeIndexToStringUPP(IndexToStringUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeIndexToStringUPP(short item, ScriptCode *itemsScript, StringPtr *itemsStringPtr, void *yourDataPtr, IndexToStringUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TypeSelectNewKey(const EventRecord *theEvent, TypeSelectRecord *tsr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short TypeSelectFindItem(const TypeSelectRecord *tsr, short listSize, TSCode selectMode, IndexToStringUPP getStringProc, void *yourDataPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short TypeSelectCompare(const TypeSelectRecord *tsr, ScriptCode testStringScript, StringPtr testStringPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TypeSelectClear(TypeSelectRecord *tsr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TYPESELECT__ */
