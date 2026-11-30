/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/MixedMode*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __MIXEDMODE__
#define __MIXEDMODE__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct PPCProcDescriptor PPCProcDescriptor;
typedef struct RoutineRecord RoutineRecord;

typedef UInt8 ISAType;

typedef UInt16 CallingConventionType;

typedef unsigned long ProcInfoType;

typedef UInt16 RegisterSelectorType;

typedef UInt16 RoutineFlagsType;

enum {
    kM68kISA = 0,
    kPowerPCISA = 1,
};

enum {
    kPascalStackBased,
    kCStackBased,
    kRegisterBased,
    kThinkCStackBased = 5,
    kD0DispatchedPascalStackBased = 8,
    kD0DispatchedCStackBased = 9,
    kD1DispatchedPascalStackBased = 12,
    kStackDispatchedPascalStackBased = 14,
    kSpecialCase,
};

struct PPCProcDescriptor {
    UInt32 code;
    UInt32 rtoc;
};

typedef UInt8 RDFlagsType;

struct RoutineRecord {
    ProcInfoType procInfo;
    UInt8 reserved1;
    ISAType ISA;
    RoutineFlagsType routineFlags;
    ProcPtr procDescriptor;
    UInt32 reserved2;
    UInt32 selector;
};

enum {
    MIXED_MODE_TRAP = 43774,
};

enum {
    kRoutineDescriptorVersion = 7,
};

enum {
    kSelectorsAreNotIndexable = 0,
};

enum {
    kNoByteCode,
    kOneByteCode,
    kTwoByteCode,
    kFourByteCode,
};

enum {
    kCallingConventionWidth = 4,
};

enum {
    kStackParameterPhase = 6,
};

enum {
    kStackParameterWidth = 2,
};

enum {
    kResultSizeWidth = 2,
};

enum {
    kRegisterD0 = 0,
    kRegisterD1,
    kRegisterD2,
    kRegisterD3,
    kRegisterA0,
    kRegisterA1,
    kRegisterA2,
    kRegisterA3,
    kRegisterD4,
    kRegisterD5,
    kRegisterD6,
    kREgisterD7,
    kRegisterA4,
    kRegisterA5,
    kRegisterA6,
    kCCRegisterCBit = 16,
    kCCRegisterVBit,
    kCCRegisterZBit,
    kCCRegisterNBit,
    kCCRegisterXBit,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MIXEDMODE__ */
