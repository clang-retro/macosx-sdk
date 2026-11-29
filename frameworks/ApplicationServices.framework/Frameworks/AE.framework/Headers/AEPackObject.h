/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/AE/AEPackObject*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AEPACKOBJECT__
#define __AEPACKOBJECT__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <AE/AppleEvents.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSErr CreateOffsetDescriptor(long theOffset, AEDesc *theDescriptor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CreateCompDescriptor(DescType comparisonOperator, AEDesc *operand1, AEDesc *operand2, Boolean disposeInputs, AEDesc *theDescriptor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CreateLogicalDescriptor(AEDescList *theLogicalTerms, DescType theLogicOperator, Boolean disposeInputs, AEDesc *theDescriptor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CreateObjSpecifier(DescType desiredClass, AEDesc *theContainer, DescType keyForm, AEDesc *keyData, Boolean disposeInputs, AEDesc *objSpecifier) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CreateRangeDescriptor(AEDesc *rangeStart, AEDesc *rangeStop, Boolean disposeInputs, AEDesc *theDescriptor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AEPACKOBJECT__ */
