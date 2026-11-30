/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/MachineExceptions*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __MACHINEEXCEPTIONS__
#define __MACHINEEXCEPTIONS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct MachineInformationPowerPC MachineInformationPowerPC;
typedef struct RegisterInformationPowerPC RegisterInformationPowerPC;
typedef struct FPUInformationPowerPC FPUInformationPowerPC;
typedef union Vector128 Vector128;
typedef struct VectorInformationPowerPC VectorInformationPowerPC;
typedef struct MachineInformationIntel MachineInformationIntel;
typedef struct RegisterInformationIntel RegisterInformationIntel;
typedef struct FPUInformationIntel FPUInformationIntel;
typedef union Vector128Intel Vector128Intel;
typedef struct VectorInformationIntel VectorInformationIntel;
typedef struct MemoryExceptionInformation MemoryExceptionInformation;
typedef union ExceptionInfo ExceptionInfo;
typedef struct ExceptionInformationPowerPC ExceptionInformationPowerPC;
typedef struct ExceptionInformationIntel ExceptionInformationIntel;

typedef struct OpaqueAreaID *AreaID;

#pragma options align=power
struct MachineInformationPowerPC {
    UnsignedWide CTR;
    UnsignedWide LR;
    UnsignedWide PC;
    unsigned long CRRegister;
    unsigned long XER;
    unsigned long MSR;
    unsigned long MQ;
    unsigned long ExceptKind;
    unsigned long DSISR;
    UnsignedWide DAR;
    UnsignedWide Reserved;
};
#pragma options align=reset

#pragma options align=power
struct RegisterInformationPowerPC {
    UnsignedWide R0;
    UnsignedWide R1;
    UnsignedWide R2;
    UnsignedWide R3;
    UnsignedWide R4;
    UnsignedWide R5;
    UnsignedWide R6;
    UnsignedWide R7;
    UnsignedWide R8;
    UnsignedWide R9;
    UnsignedWide R10;
    UnsignedWide R11;
    UnsignedWide R12;
    UnsignedWide R13;
    UnsignedWide R14;
    UnsignedWide R15;
    UnsignedWide R16;
    UnsignedWide R17;
    UnsignedWide R18;
    UnsignedWide R19;
    UnsignedWide R20;
    UnsignedWide R21;
    UnsignedWide R22;
    UnsignedWide R23;
    UnsignedWide R24;
    UnsignedWide R25;
    UnsignedWide R26;
    UnsignedWide R27;
    UnsignedWide R28;
    UnsignedWide R29;
    UnsignedWide R30;
    UnsignedWide R31;
};
#pragma options align=reset

#pragma options align=power
struct FPUInformationPowerPC {
    UnsignedWide Registers[32];
    unsigned long FPSCR;
    unsigned long Reserved;
};
#pragma options align=reset

#if defined(__VEC__)
#pragma options align=power
union Vector128 {
    vector unsigned int v;
    unsigned long l[4];
    unsigned short s[8];
    unsigned char c[16];
};
#pragma options align=reset
#endif

#if !defined(__VEC__)
#pragma options align=power
union Vector128 {
    unsigned long l[4];
    unsigned short s[8];
    unsigned char c[16];
};
#pragma options align=reset
#endif

#pragma options align=power
struct VectorInformationPowerPC {
    Vector128 Registers[32];
    Vector128 VSCR;
    UInt32 VRsave;
};
#pragma options align=reset

#if !__LP64__
#pragma options align=power
struct MachineInformationIntel {
    unsigned long CS;
    unsigned long DS;
    unsigned long SS;
    unsigned long ES;
    unsigned long FS;
    unsigned long GS;
    unsigned long EFLAGS;
    unsigned long EIP;
    unsigned long ExceptTrap;
    unsigned long ExceptErr;
    unsigned long ExceptAddr;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct RegisterInformationIntel {
    unsigned long EAX;
    unsigned long EBX;
    unsigned long ECX;
    unsigned long EDX;
    unsigned long ESI;
    unsigned long EDI;
    unsigned long EBP;
    unsigned long ESP;
};
#pragma options align=reset
#endif

typedef unsigned char FPRegIntel[10];

#if !__LP64__
#pragma options align=power
struct FPUInformationIntel {
    FPRegIntel Registers[8];
    unsigned short Control;
    unsigned short Status;
    unsigned short Tag;
    unsigned short Opcode;
    unsigned int EIP;
    unsigned short CS;
    unsigned short Reserved1;
    unsigned int DataOffset;
    unsigned short DS;
    unsigned short Reserved2;
};
#pragma options align=reset
#endif

#pragma options align=power
union Vector128Intel {
    float f[4];
    unsigned long l[4];
    unsigned char c[16];
};
#pragma options align=reset

#pragma options align=power
struct VectorInformationIntel {
    Vector128Intel Registers[8];
};
#pragma options align=reset

typedef unsigned long MemoryReferenceKind;

enum {
    kWriteReference = 0,
    kReadReference = 1,
    kFetchReference = 2,
    writeReference = kWriteReference,
    readReference = kReadReference,
    fetchReference = kFetchReference,
};

#pragma options align=power
struct MemoryExceptionInformation {
    AreaID theArea;
    LogicalAddress theAddress;
    OSStatus theError;
    MemoryReferenceKind theReference;
};
#pragma options align=reset

typedef unsigned long ExceptionKind;

enum {
    kUnknownException = 0,
    kIllegalInstructionException = 1,
    kTrapException = 2,
    kAccessException = 3,
    kUnmappedMemoryException = 4,
    kExcludedMemoryException = 5,
    kReadOnlyMemoryException = 6,
    kUnresolvablePageFaultException = 7,
    kPrivilegeViolationException = 8,
    kTraceException = 9,
    kInstructionBreakpointException = 10,
    kDataBreakpointException = 11,
    kIntegerException = 12,
    kFloatingPointException = 13,
    kStackOverflowException = 14,
    kTaskTerminationException = 15,
    kTaskCreationException = 16,
    kDataAlignmentException = 17,
};

#pragma options align=power
union ExceptionInfo {
    MemoryExceptionInformation *memoryInfo;
};
#pragma options align=reset

#pragma options align=power
struct ExceptionInformationPowerPC {
    ExceptionKind theKind;
    MachineInformationPowerPC *machineState;
    RegisterInformationPowerPC *registerImage;
    FPUInformationPowerPC *FPUImage;
    ExceptionInfo info;
    VectorInformationPowerPC *vectorImage;
};
#pragma options align=reset

#pragma options align=power
struct ExceptionInformationIntel {
    ExceptionKind theKind;
    MachineInformationIntel *machineState;
    RegisterInformationIntel *registerImage;
    FPUInformationIntel *FPUImage;
    ExceptionInfo info;
    VectorInformationIntel *vectorImage;
};
#pragma options align=reset

#if TARGET_CPU_PPC
typedef ExceptionInformationPowerPC ExceptionInformation;
#endif

#if TARGET_CPU_PPC
typedef MachineInformationPowerPC MachineInformation;
#endif

#if TARGET_CPU_PPC
typedef RegisterInformationPowerPC RegisterInformation;
#endif

#if TARGET_CPU_PPC
typedef FPUInformationPowerPC FPUInformation;
#endif

#if TARGET_CPU_PPC
typedef VectorInformationPowerPC VectorInformation;
#endif

#if !TARGET_CPU_PPC
typedef ExceptionInformationIntel ExceptionInformation;
#endif

#if !TARGET_CPU_PPC
typedef MachineInformationIntel MachineInformation;
#endif

#if !TARGET_CPU_PPC
typedef RegisterInformationIntel RegisterInformation;
#endif

#if !TARGET_CPU_PPC
typedef FPUInformationIntel FPUInformation;
#endif

#if !TARGET_CPU_PPC
typedef VectorInformationIntel VectorInformation;
#endif

typedef OSStatus (*ExceptionHandlerProcPtr)(ExceptionInformation *theException);
typedef ExceptionHandlerProcPtr ExceptionHandlerUPP;
extern ExceptionHandlerUPP NewExceptionHandlerUPP(ExceptionHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeExceptionHandlerUPP(ExceptionHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeExceptionHandlerUPP(ExceptionInformation *theException, ExceptionHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ExceptionHandlerUPP ExceptionHandler;

extern ExceptionHandler InstallExceptionHandler(ExceptionHandler theHandler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MACHINEEXCEPTIONS__ */
