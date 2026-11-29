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

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ASDEBUGGING__ */
