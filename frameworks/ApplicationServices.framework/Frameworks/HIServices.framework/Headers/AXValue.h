/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/AXValue*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AXVALUE__
#define __AXVALUE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef UInt32 AXValueType;

enum {
    kAXValueIllegalType = 0,
    kAXValueCGPointType = 1,
    kAXValueCGSizeType = 2,
    kAXValueCGRectType = 3,
    kAXValueCFRangeType = 4,
    kAXValueAXErrorType = 5,
};

typedef struct __AXValue *AXValueRef;

extern CFTypeID AXValueGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern AXValueRef AXValueCreate(AXValueType theType, const void *valuePtr) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern AXValueType AXValueGetType(AXValueRef value) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean AXValueGetValue(AXValueRef value, AXValueType theType, void *valuePtr) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AXVALUE__ */
