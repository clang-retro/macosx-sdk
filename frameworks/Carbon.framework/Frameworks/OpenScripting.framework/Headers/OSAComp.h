/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OpenScripting/OSAComp*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __OSACOMP__
#define __OSACOMP__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSErr OSAGetStorageType(AEDataStorage scriptData, DescType *dscType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OSAAddStorageType(AEDataStorage scriptData, DescType dscType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OSARemoveStorageType(AEDataStorage scriptData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __OSACOMP__ */
