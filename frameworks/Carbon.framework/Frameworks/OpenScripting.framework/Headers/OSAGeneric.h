/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OpenScripting/OSAGeneric*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __OSAGENERIC__
#define __OSAGENERIC__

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


enum {
    kGenericComponentVersion = 256,
};

typedef OSType ScriptingComponentSelector;

typedef OSAID GenericID;

extern OSAError OSAGetDefaultScriptingComponent(ComponentInstance genericScriptingComponent, ScriptingComponentSelector *scriptingSubType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetDefaultScriptingComponent(ComponentInstance genericScriptingComponent, ScriptingComponentSelector scriptingSubType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetScriptingComponent(ComponentInstance genericScriptingComponent, ScriptingComponentSelector scriptingSubType, ComponentInstance *scriptingInstance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetScriptingComponentFromStored(ComponentInstance genericScriptingComponent, const AEDesc *scriptData, ScriptingComponentSelector *scriptingSubType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGenericToRealID(ComponentInstance genericScriptingComponent, OSAID *theScriptID, ComponentInstance *theExactComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSARealToGenericID(ComponentInstance genericScriptingComponent, OSAID *theScriptID, ComponentInstance theExactComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __OSAGENERIC__ */
