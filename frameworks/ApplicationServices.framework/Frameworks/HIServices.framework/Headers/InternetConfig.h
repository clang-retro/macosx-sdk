/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/InternetConfig*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __INTERNETCONFIG__
#define __INTERNETCONFIG__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <CoreServices/CoreServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ICFontRecord ICFontRecord;
typedef struct ICCharTable ICCharTable;
typedef struct ICAppSpec ICAppSpec;
typedef struct ICAppSpecList ICAppSpecList;
typedef struct ICFileSpec ICFileSpec;
typedef struct ICMapEntry ICMapEntry;
typedef struct ICServiceEntry ICServiceEntry;
typedef struct ICServices ICServices;

typedef UInt32 ICAttr;

enum {
    kICAttrLockedBit = 0,
    kICAttrVolatileBit = 1,
};

enum {
    kICAttrLockedMask = 1,
    kICAttrVolatileMask = 2,
};
#define kICAttrNoChange 0xFFFFFFFFU

typedef UInt8 ICPerm;

enum {
    icNoPerm = 0,
    icReadOnlyPerm = 1,
    icReadWritePerm = 2,
};

typedef SInt32 ICProfileID;

typedef ICProfileID *ICProfileIDPtr;

enum {
    kICNilProfileID = 0,
};

enum {
    kICNoUserInteractionBit = 0,
};

enum {
    kICNoUserInteractionMask = 1,
};

enum {
    kICFileType = 'ICAp',
    kICCreator = 'ICAp',
};

enum {
    kInternetEventClass = 'GURL',
    kAEGetURL = 'GURL',
    kAEFetchURL = 'FURL',
    keyAEAttaching = 'Atch',
};

enum {
    kICEditPreferenceEventClass = 'ICAp',
    kICEditPreferenceEvent = 'ICAp',
    keyICEditPreferenceDestination = 'dest',
};

enum {
    kICComponentVersion = 0,
    kICNumVersion = 1,
};

typedef struct OpaqueICInstance *ICInstance;

struct ICFontRecord {
    SInt16 size;
    Style face;
    char pad;
    Str255 font;
};

typedef ICFontRecord *ICFontRecordPtr;

typedef ICFontRecordPtr *ICFontRecordHandle;

struct ICCharTable {
    unsigned char netToMac[256];
    unsigned char macToNet[256];
};

typedef ICCharTable *ICCharTablePtr;

typedef ICCharTablePtr *ICCharTableHandle;

struct ICAppSpec {
    OSType fCreator;
    Str63 name;
};

typedef ICAppSpec *ICAppSpecPtr;

typedef ICAppSpecPtr *ICAppSpecHandle;

struct ICAppSpecList {
    SInt16 numberOfItems;
    ICAppSpec appSpecs[1];
};

typedef ICAppSpecList *ICAppSpecListPtr;

typedef ICAppSpecListPtr *ICAppSpecListHandle;

struct ICFileSpec {
    Str31 volName;
    long volCreationDate;
    FSSpec fss;
    AliasRecord alias;
};

typedef ICFileSpec *ICFileSpecPtr;

typedef ICFileSpecPtr *ICFileSpecHandle;

enum {
    kICFileSpecHeaderSize = sizeof(ICFileSpec) - sizeof(AliasRecord),
};

typedef long ICMapEntryFlags;

typedef short ICFixedLength;

struct ICMapEntry {
    short totalLength;
    ICFixedLength fixedLength;
    short version;
    OSType fileType;
    OSType fileCreator;
    OSType postCreator;
    ICMapEntryFlags flags;
    Str255 extension;
    Str255 creatorAppName;
    Str255 postAppName;
    Str255 MIMEType;
    Str255 entryName;
};

typedef ICMapEntry *ICMapEntryPtr;

typedef ICMapEntryPtr *ICMapEntryHandle;

enum {
    kICMapFixedLength = 22,
};

enum {
    kICMapBinaryBit = 0,
    kICMapResourceForkBit = 1,
    kICMapDataForkBit = 2,
    kICMapPostBit = 3,
    kICMapNotIncomingBit = 4,
    kICMapNotOutgoingBit = 5,
};

enum {
    kICMapBinaryMask = 1,
    kICMapResourceForkMask = 2,
    kICMapDataForkMask = 4,
    kICMapPostMask = 8,
    kICMapNotIncomingMask = 16,
    kICMapNotOutgoingMask = 32,
};

typedef short ICServiceEntryFlags;

struct ICServiceEntry {
    Str255 name;
    short port;
    ICServiceEntryFlags flags;
};

typedef ICServiceEntry *ICServiceEntryPtr;

typedef ICServiceEntryPtr *ICServiceEntryHandle;

enum {
    kICServicesTCPBit = 0,
    kICServicesUDPBit = 1,
};

enum {
    kICServicesTCPMask = 1,
    kICServicesUDPMask = 2,
};

struct ICServices {
    short count;
    ICServiceEntry services[1];
};

typedef ICServices *ICServicesPtr;

typedef ICServicesPtr *ICServicesHandle;

extern OSStatus ICStart(ICInstance *inst, OSType signature) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICStop(ICInstance inst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetVersion(ICInstance inst, long whichVersion, UInt32 *version) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetConfigName(ICInstance inst, Boolean longname, Str255 name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetSeed(ICInstance inst, long *seed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetPerm(ICInstance inst, ICPerm *perm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICBegin(ICInstance inst, ICPerm perm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetPref(ICInstance inst, ConstStr255Param key, ICAttr *attr, void *buf, long *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICSetPref(ICInstance inst, ConstStr255Param key, ICAttr attr, const void *buf, long size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICFindPrefHandle(ICInstance inst, ConstStr255Param key, ICAttr *attr, Handle prefh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetPrefHandle(ICInstance inst, ConstStr255Param key, ICAttr *attr, Handle *prefh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICSetPrefHandle(ICInstance inst, ConstStr255Param key, ICAttr attr, Handle prefh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICCountPref(ICInstance inst, long *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetIndPref(ICInstance inst, long index, Str255 key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICDeletePref(ICInstance inst, ConstStr255Param key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICEnd(ICInstance inst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetDefaultPref(ICInstance inst, ConstStr255Param key, Handle prefH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICEditPreferences(ICInstance inst, ConstStr255Param key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICLaunchURL(ICInstance inst, ConstStr255Param hint, const void *data, long len, long *selStart, long *selEnd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICParseURL(ICInstance inst, ConstStr255Param hint, const void *data, long len, long *selStart, long *selEnd, Handle url) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICCreateGURLEvent(ICInstance inst, OSType helperCreator, Handle urlH, AppleEvent *theEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICSendGURLEvent(ICInstance inst, AppleEvent *theEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICMapFilename(ICInstance inst, ConstStr255Param filename, ICMapEntry *entry) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICMapTypeCreator(ICInstance inst, OSType fType, OSType fCreator, ConstStr255Param filename, ICMapEntry *entry) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICMapEntriesFilename(ICInstance inst, Handle entries, ConstStr255Param filename, ICMapEntry *entry) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICMapEntriesTypeCreator(ICInstance inst, Handle entries, OSType fType, OSType fCreator, ConstStr255Param filename, ICMapEntry *entry) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICCountMapEntries(ICInstance inst, Handle entries, long *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetIndMapEntry(ICInstance inst, Handle entries, long index, long *pos, ICMapEntry *entry) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetMapEntry(ICInstance inst, Handle entries, long pos, ICMapEntry *entry) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICSetMapEntry(ICInstance inst, Handle entries, long pos, const ICMapEntry *entry) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICDeleteMapEntry(ICInstance inst, Handle entries, long pos) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICAddMapEntry(ICInstance inst, Handle entries, const ICMapEntry *entry) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetCurrentProfile(ICInstance inst, ICProfileID *currentID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICSetCurrentProfile(ICInstance inst, ICProfileID newID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICCountProfiles(ICInstance inst, long *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetIndProfile(ICInstance inst, long index, ICProfileID *thisID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICGetProfileName(ICInstance inst, ICProfileID thisID, Str255 name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICSetProfileName(ICInstance inst, ICProfileID thisID, ConstStr255Param name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICAddProfile(ICInstance inst, ICProfileID prototypeID, ICProfileID *newID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ICDeleteProfile(ICInstance inst, ICProfileID thisID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __INTERNETCONFIG__ */
