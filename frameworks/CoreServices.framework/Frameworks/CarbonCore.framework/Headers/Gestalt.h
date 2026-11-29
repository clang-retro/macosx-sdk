/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Gestalt*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __GESTALT__
#define __GESTALT__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    gestaltPhysicalRAMSize = 'ram ',
    gestaltAddressingModeAttr = 'addr',
    gestaltAliasMgrAttr = 'alis',
    gestaltAppleEventsAttr = 'evnt',
    gestaltAppleTalkVersion = 'atlk',
    gestaltAUXVersion = 'a/ux',
    gestaltConnMgrAttr = 'conn',
    gestaltCRMAttr = 'crm ',
    gestaltCTBVersion = 'ctbv',
    gestaltDBAccessMgrAttr = 'dbac',
    gestaltDITLExtAttr = 'ditl',
    gestaltEasyAccessAttr = 'easy',
    gestaltEditionMgrAttr = 'edtn',
    gestaltExtToolboxTable = 'xttt',
    gestaltFindFolderAttr = 'fold',
    gestaltFontMgrAttr = 'font',
    gestaltFPUType = 'fpu ',
    gestaltFSAttr = 'fs  ',
    gestaltFXfrMgrAttr = 'fxfr',
    gestaltHardwareAttr = 'hdwr',
    gestaltHelpMgrAttr = 'help',
    gestaltIconUtilitiesAttr = 'icon',
    gestaltKeyboardType = 'kbd ',
    gestaltLogicalPageSize = 'pgsz',
    gestaltLogicalRAMSize = 'lram',
    gestaltLowMemorySize = 'lmem',
    gestaltMiscAttr = 'misc',
    gestaltMMUType = 'mmu ',
    gestaltNotificatinMgrAttr = 'nmgr',
    gestaltNuBusConnectors = 'sltc',
    gestaltOSAttr = 'os  ',
    gestaltOSTable = 'ostt',
    gestaltParityAttr = 'prty',
    gestaltPopupAttr = 'pop!',
    gestaltPowerMgrAttr = 'powr',
    gestaltPPCToolboxAttr = 'ppc ',
    gestaltProcessorType = 'proc',
    gestaltQuickdrawVersion = 'qd  ',
    gestaltQuickdrawFeatures = 'qdrw',
    gestaltResourceMgrAttr = 'rsrc',
    gestaltScriptCount = 'scr#',
    gestaltScriptMgrVersion = 'scri',
    gestaltSoundAttr = 'snd ',
    gestaltSpeechAttr = 'ttsc',
    gestaltStandardFileAttr = 'stdf',
    gestaltStdNBPAttr = 'nlup',
    gestaltTermMgrAttr = 'term',
    gestaltTextEditVersion = 'te  ',
    gestaltTimeMgrVersion = 'tmgr',
    gestaltToolboxTable = 'tbbt',
    gestaltVersion = 'vers',
    gestaltVMAttr = 'vm  ',
    gestaltMachineIcon = 'micn',
    gestaltMachineType = 'mach',
    gestaltROMSize = 'rom ',
    gestaltROMVersion = 'romv',
    gestaltSystemVersion = 'sysv',
    gestaltNativeCPUtype = 'cput',
    gestaltSysArchitecture = 'sysa',
};

enum {
    gestaltMacQuadra610 = 53,
    gestaltCPU68040 = 4,
    gestaltCPU601 = 257,
    gestaltCPU603 = 259,
    gestaltCPU604 = 260,
    gestaltCPU603e = 262,
    gestaltCPU603ev = 263,
    gestaltCPU750 = 264,
    gestaltCPU604e = 265,
    gestaltCPU604ev = 266,
    gestaltCPUG4 = 268,
    gestaltNoMMU = 0,
    gestalt68k = 1,
    gestaltPowerPC = 2,
};

enum {
    gestalt32BitAddressing = 0,
    gestalt32BitSysZone = 1,
    gestalt32BitCapable = 2,
};

enum {
    gestaltHasVIA1 = 0,
    gestaltHasVIA2 = 1,
    gestaltHasASC = 3,
    gestaltHasSSC = 4,
    gestaltHasSCI = 7,
};

enum {
    gestaltEasyAccessOff = 1 << 0,
    gestalt68881 = 1,
    gestaltMacKbd = 1,
    gestalt68040MMu = 4,
    gestalt68000 = 1,
    gestalt68040 = 5,
};

enum {
    gestaltOriginalQD = 0,
    gestalt8BitQD = 256,
    gestalt32BitQD = 512,
    gestalt32BitQD11 = 528,
    gestalt32BitQD12 = 544,
    gestalt32BitQD13 = 560,
};

enum {
    gestaltHasColor = 0,
    gestaltHasDeepGWorlds = 1,
    gestaltHasDirectPixMaps = 2,
    gestaltHasGrayishTextOr = 3,
};

enum {
    gestaltTE1 = 1,
    gestaltTE2 = 2,
    gestaltTE3 = 3,
    gestaltTE4 = 4,
    gestaltTE5 = 5,
};

enum {
    gestaltDITLExtPresent = 0,
};

enum {
    gestaltStandardTimeMgr = 1,
    gestaltVMPresent = 1 << 0,
};

enum {
    gestaltClassic = 1,
    gestaltMacXL = 2,
    gestaltMac512KE = 3,
    gestaltMacPlus = 4,
    gestaltMacSE = 5,
    gestaltMacII = 6,
    gestaltMacIIx = 7,
    gestaltMacIIcx = 8,
    gestaltMacSE30 = 9,
    gestaltPortable = 10,
    gestaltMacIIci = 11,
    gestaltMacIIfx = 13,
    gestaltMacClassic = 17,
    gestaltMacIIsi = 18,
    gestaltMacLC = 19,
};

enum {
    gestaltHasFSSpecCalls = 1 << 1,
};

enum {
    gestaltStandardFile58 = 1 << 0,
};

enum {
    gestaltSerialAttr = 'ser ',
    gestaltHasGPIaToDCDa = 0,
    gestaltHasGPIaToRTxCa = 1,
    gestaltHasGPIbToDCDb = 2,
    gestaltHidePortA = 3,
    gestaltHidePortB = 4,
    gestaltPortADisabled = 5,
    gestaltPortBDisabled = 6,
};

enum {
    gestaltOpenTpt = 'otan',
};

typedef OSErr (*SelectorFunctionProcPtr)(OSType, SInt32*);
typedef SelectorFunctionProcPtr SelectorFunctionUPP;
extern SelectorFunctionUPP NewSelectorFunctionUPP(SelectorFunctionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSelectorFunctionUPP(SelectorFunctionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeSelectorFunctionUPP(OSType, SInt32*, SelectorFunctionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    _Gestalt = 41389,
};

extern OSErr Gestalt(OSType selector, SInt32 *responsep) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewGestalt(OSType selector, SelectorFunctionUPP selFunc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReplaceGestalt(OSType selector, SelectorFunctionUPP selFunc, SelectorFunctionUPP *oldSelFuncp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewGestaltValue(OSType selector, SInt32 newValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReplaceGestaltValue(OSType selector, SInt32 replacementValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetGestaltValue(OSType selector, SInt32 newValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DeleteGestaltValue(OSType selector) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    gestaltThreadMgrAttr = 'thds',
    gestaltThreadMgrPresent = 0,
    gestaltSpecificMatchSupport = 1,
    gestaltThreadsLibraryPresent = 2,
    gestaltHasHFSPlusAPIs = 12,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __GESTALT__ */
