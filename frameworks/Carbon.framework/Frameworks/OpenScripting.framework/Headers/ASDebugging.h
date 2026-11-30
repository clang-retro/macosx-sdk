/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OpenScripting/ASDebugging*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ASDEBUGGING__
#define __ASDEBUGGING__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <OpenScripting/OSA.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSAError ASSetProperty(ComponentInstance scriptingComponent, OSAID contextID, const AEDesc *variableName, OSAID scriptValueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError ASGetProperty(ComponentInstance scriptingComponent, OSAID contextID, const AEDesc *variableName, OSAID *resultingScriptValueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError ASSetHandler(ComponentInstance scriptingComponent, OSAID contextID, const AEDesc *handlerName, OSAID compiledScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError ASGetHandler(ComponentInstance scriptingComponent, OSAID contextID, const AEDesc *handlerName, OSAID *resultingCompiledScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError ASGetAppTerminology(ComponentInstance scriptingComponent, FSSpec *fileSpec, short terminologID, Boolean *didLaunch, AEDesc *terminologyList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSAID OSADebugSessionRef;

typedef OSAID OSADebugCallFrameRef;

typedef UInt32 OSADebugStepKind;

enum {
    eStepOver = 0,
    eStepIn = 1,
    eStepOut = 2,
    eRun = 3,
};

extern OSAError OSADebuggerCreateSession(ComponentInstance scriptingComponent, OSAID inScript, OSAID inContext, OSADebugSessionRef *outSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerGetSessionState(ComponentInstance scriptingComponent, OSADebugSessionRef inSession, AERecord *outState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerSessionStep(ComponentInstance scriptingComponent, OSADebugSessionRef inSession, OSADebugStepKind inKind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerDisposeSession(ComponentInstance scriptingComponent, OSADebugSessionRef inSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerGetStatementRanges(ComponentInstance scriptingComponent, OSADebugSessionRef inSession, AEDescList *outStatementRangeArray) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerGetBreakpoint(ComponentInstance scriptingComponent, OSADebugSessionRef inSession, UInt32 inSrcOffset, OSAID *outBreakpoint) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerSetBreakpoint(ComponentInstance scriptingComponent, OSADebugSessionRef inSession, UInt32 inSrcOffset, OSAID inBreakpoint) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerGetDefaultBreakpoint(ComponentInstance scriptingComponent, OSADebugSessionRef inSession, OSAID *outBreakpoint) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerGetCurrentCallFrame(ComponentInstance scriptingComponent, OSADebugSessionRef inSession, OSADebugCallFrameRef *outCallFrame) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerGetCallFrameState(ComponentInstance scriptingComponent, OSADebugCallFrameRef inCallFrame, AERecord *outState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerGetVariable(ComponentInstance scriptingComponent, OSADebugCallFrameRef inCallFrame, const AEDesc *inVariableName, OSAID *outVariable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerSetVariable(ComponentInstance scriptingComponent, OSADebugCallFrameRef inCallFrame, const AEDesc *inVariableName, OSAID inVariable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerGetPreviousCallFrame(ComponentInstance scriptingComponent, OSADebugCallFrameRef inCurrentFrame, OSADebugCallFrameRef *outPrevFrame) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADebuggerDisposeCallFrame(ComponentInstance scriptingComponent, OSADebugCallFrameRef inCallFrame) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ASDEBUGGING__ */
