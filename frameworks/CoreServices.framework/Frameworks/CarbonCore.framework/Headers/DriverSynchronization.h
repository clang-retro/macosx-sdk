/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/DriverSynchronization*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __DRIVERSYNCHRONIZATION__
#define __DRIVERSYNCHRONIZATION__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern Boolean CompareAndSwap(UInt32 oldValue, UInt32 newValue, UInt32 *oldValuePtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TestAndClear(UInt32 bit, UInt8 *startAddress) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TestAndSet(UInt32 bit, UInt8 *startAddress) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt8 IncrementAtomic8(SInt8 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt8 DecrementAtomic8(SInt8 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt8 AddAtomic8(SInt32 amount, SInt8 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 BitAndAtomic8(UInt32 mask, UInt8 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 BitOrAtomic8(UInt32 mask, UInt8 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 BitXorAtomic8(UInt32 mask, UInt8 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 IncrementAtomic16(SInt16 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 DecrementAtomic16(SInt16 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 AddAtomic16(SInt32 amount, SInt16 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt16 BitAndAtomic16(UInt32 mask, UInt16 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt16 BitOrAtomic16(UInt32 mask, UInt16 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt16 BitXorAtomic16(UInt32 mask, UInt16 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 IncrementAtomic(SInt32 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 DecrementAtomic(SInt32 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 AddAtomic(SInt32 amount, SInt32 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 BitAndAtomic(UInt32 mask, UInt32 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 BitOrAtomic(UInt32 mask, UInt32 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 BitXorAtomic(UInt32 mask, UInt32 *address) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DRIVERSYNCHRONIZATION__ */
