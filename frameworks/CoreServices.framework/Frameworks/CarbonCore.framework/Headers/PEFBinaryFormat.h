/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/PEFBinaryFormat*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __PEFBINARYFORMAT__
#define __PEFBINARYFORMAT__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct PEFContainerHeader PEFContainerHeader;
typedef struct PEFSectionHeader PEFSectionHeader;
typedef struct PEFLoaderInfoHeader PEFLoaderInfoHeader;
typedef struct PEFImportedLibrary PEFImportedLibrary;
typedef struct PEFLoaderRelocationHeader PEFLoaderRelocationHeader;
typedef struct PEFExportedSymbol PEFExportedSymbol;
typedef struct PEFImportedSymbol PEFImportedSymbol;

enum {
    kPEFTag1 = 'Joy!',
    kPEFTag2 = 'peff',
    kPEFVersion = 1,
};

enum {
    kPEFProcessShare = 1,
    kPEFGlobalShare = 4,
    kPEFProtectedShare = 5,
};

enum {
    kPEFCodeSection = 0,
    kPEFUnpackedDataSection,
    kPEFPatternDataSection,
    kPEFConstantSection,
    kPEFLoaderSection,
    kPEFDebugSection,
    kPEFExecutableDataSection,
    kPEFExceptionSection,
    kPEFTracebackSection,
};

enum {
    kPEFCodeSymbol,
    kPEFDataSymbol,
    kPEFTVectorSymbol,
    kPEFTOCSymbol,
    kPEFGlueSymbol,
};

enum {
    kPEFWeakImportLibMask = 64,
    kPEFInitLibBeforeMask = 128,
};

struct PEFContainerHeader {
    OSType tag1;
    OSType tag2;
    OSType architecture;
    UInt32 formatVersion;
    UInt32 dateTimeStamp;
    UInt32 oldDefVersion;
    UInt32 oldImpVersion;
    UInt32 currentVersion;
    UInt16 sectionCount;
    UInt16 instSectionCount;
    UInt32 reservedA;
};

enum {
    kPEFFirstSectionHeaderOffset = sizeof(PEFContainerHeader),
};

struct PEFSectionHeader {
    SInt32 nameOffset;
    UInt32 defaultAddress;
    UInt32 totalLength;
    UInt32 unpackedLength;
    UInt32 containerLength;
    UInt32 containerOffset;
    UInt8 sectionKind;
    UInt8 shareKind;
    UInt8 alignment;
    UInt8 reservedA;
};

struct PEFLoaderInfoHeader {
    SInt32 mainSection;
    UInt32 mainOffset;
    SInt32 initSection;
    UInt32 initOffset;
    SInt32 termSection;
    UInt32 termOffset;
    UInt32 importedLibraryCount;
    UInt32 totalImportedSymbolCount;
    UInt32 relocSectionCount;
    UInt32 relocInstrOffset;
    UInt32 loaderStringsOffset;
    UInt32 exportHashOffset;
    UInt32 exportHashTablePower;
    UInt32 exportedSymbolCount;
};

struct PEFImportedLibrary {
    UInt32 nameOffset;
    UInt32 oldImpVersion;
    UInt32 currentVersion;
    UInt32 importedSymbolCount;
    UInt32 firstImportedSymbol;
    UInt8 options;
    UInt8 reservedA;
    UInt16 reservedB;
};

struct PEFLoaderRelocationHeader {
    UInt16 sectionIndex;
    UInt16 reservedA;
    UInt32 relocCount;
    UInt32 firstRelocOffset;
};

enum {
    kExponentLimit = 16,
    kAverageChainLimit = 10,
};

enum {
    kPEFHashLengthShift = 16,
    kPEFHashValueMask = 65535,
};

enum {
    FIRST_INDEX_SHIFT = 0,
    FIRST_INDEX_MASK = 262143,
    CHAIN_COUNT_SHIFT = 18,
    CHAIN_COUNT_MASK = 16383,
};

struct PEFExportedSymbol {
    UInt32 classAndName;
    UInt32 symbolValue;
    SInt16 sectionIndex;
};

struct PEFImportedSymbol {
    UInt32 classAndName;
};

typedef UInt32 PEFExportedSymbolKey;

typedef UInt32 PEFExportedSymbolHashSlot;

enum {
    NAME_MASK = 16777215,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PEFBINARYFORMAT__ */
