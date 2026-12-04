/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/CodeFragments*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __CODEFRAGMENTS__
#define __CODEFRAGMENTS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CFragCFBundleLocator CFragCFBundleLocator;
typedef struct CFragSystem7Locator CFragSystem7Locator;
typedef struct cfrg_resource_t cfrg_resource_t;
typedef struct cfir_t cfir_t;
typedef struct MemFragment MemFragment;
typedef struct DiskFragment DiskFragment;
typedef struct SegmentedFragment SegmentedFragment;
typedef struct FragmentLocator FragmentLocator;
typedef struct InitBlock InitBlock;
typedef struct CFragConnection CFragConnection;
typedef struct CFragClosure CFragClosure;

struct CFragCFBundleLocator {
    CFBundleRef fragmentBundle;
    UInt32 offset;
    UInt32 length;
};

#if !__LP64__
struct DiskFragment {
    FSSpecPtr fileSpec;
    UInt32 offset;
    UInt32 length;
};
#endif

#if !__LP64__
struct MemFragment {
    Ptr address;
    UInt32 length;
    Boolean inPlace;
    UInt8 reservedA;
    UInt16 reservedB;
};
#endif

#if !__LP64__
struct SegmentedFragment {
    FSSpecPtr fileSpec;
    OSType rsrcType;
    SInt16 rsrcID;
    UInt16 reservedA;
};
#endif

#if !__LP64__
struct CFragSystem7Locator {
    SInt32 where;
    union {
        DiskFragment onDisk;
        MemFragment inMemory;
        SegmentedFragment inSegs;
        CFragCFBundleLocator inBundle;
    } u;
};
#endif

typedef CFragSystem7Locator *CFragSystem7LocatorPtr;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010
extern OSErr ConvertBundlePreLocator(CFragSystem7LocatorPtr initBlockLocator) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
#endif

#if !__LP64__
struct cfrg_resource_t {
    UInt32 reserved0;
    UInt32 reserved1;
    UInt32 version;
    UInt32 reserved2;
    UInt32 reserved3;
    UInt32 reserved4;
    UInt32 reserved5;
    SInt32 n_descripts;
};
#endif

#if !__LP64__
struct cfir_t {
    OSType isa;
    UInt32 update_level;
    UInt32 current_version;
    UInt32 oldest_definition_version;
    UInt32 stack_size;
    SInt16 appl_library_dir;
    UInt8 fragment_type;
    UInt8 fragment_location;
    SInt32 offset_to_fragment;
    SInt32 fragment_length;
    UInt32 reserved0;
    UInt32 reserved1;
    UInt16 cfir_length;
    UInt8 name[1];
};
#endif

enum {
    kImportLibraryCFrag,
    kApplicationCFrag,
    kDropInAdditionCFrag,
    kStubLibraryCFrag,
    kWeakStubLibraryCFrag,
};

enum {
    kWholeFork = 0,
};

enum {
    kInMem,
    kOnDiskFlat,
    kOnDiskSegmented,
};

enum {
    kPowerPCArch = 'pwpc',
    kMotorola68KArch = 'm68k',
};

enum {
    kLoadLib = 1,
    kReferenceCFrag = 1,
    kFindLib = 2,
    kLoadNewCopy = 5,
};

enum {
    kUnresolvedCFragSymbolAddress = 0,
};

typedef UInt32 LoadFlags;

#if !__LP64__
struct FragmentLocator {
    UInt32 where;
    union {
        MemFragment inMem;
        DiskFragment onDisk;
        SegmentedFragment inSegs;
    } u;
};
#endif

#if !__LP64__
struct InitBlock {
    UInt32 contextID;
    UInt32 closureID;
    UInt32 connectionID;
    FragmentLocator fragLocator;
    StringPtr libName;
    UInt32 reserved4;
};
#endif

typedef CFragConnection *ConnectionID;

typedef CFragClosure *CFragClosureID;

extern OSErr GetDiskFragment(const FSSpec *fsp, SInt32 offset, SInt32 length, ConstStr63Param fragname, LoadFlags flags, ConnectionID *connp, Ptr *mainAddrp, Str255 errname) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt8 SymClass;

extern OSErr FindSymbol(ConnectionID connID, ConstStr255Param symName, Ptr *symAddr, SymClass *symClass) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CloseConnection(ConnectionID *cidp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSharedLibrary(ConstStr63Param library, OSType arch, LoadFlags loadflags, ConnectionID *cidp, Ptr *mainaddrp, Str255 errName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMemFragment(void *addr, UInt32 length, ConstStr63Param fragname, LoadFlags flags, ConnectionID *connp, Ptr *mainAddrp, Str255 errname) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CountSymbols(ConnectionID id, SInt32 *countp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIndSymbol(ConnectionID id, SInt32 index, Str255 name, Ptr *addrp, SymClass *classp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CODEFRAGMENTS__ */
