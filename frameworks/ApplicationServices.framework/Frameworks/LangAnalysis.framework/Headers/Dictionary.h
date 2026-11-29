/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/LangAnalysis/Dictionary*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __DICTIONARY__
#define __DICTIONARY__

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


typedef UInt32 DCMObjectID;

typedef DCMObjectID DCMAccessMethodID;

typedef DCMObjectID DCMDictionaryID;

typedef struct OpaqueDCMObjectRef *DCMObjectRef;

typedef DCMObjectRef DCMDictionaryRef;

typedef struct OpaqueDCMObjectIterator *DCMObjectIterator;

typedef DCMObjectIterator DCMAccessMethodIterator;

typedef DCMObjectIterator DCMDictionaryIterator;

typedef struct OpaqueDCMFoundRecordIterator *DCMFoundRecordIterator;

typedef DescType DCMFieldTag;

typedef DescType DCMFieldType;

typedef UInt32 DCMUniqueID;

typedef OSType DCMFindMethod;

enum {
    kDCMFindMethodExactMatch = '=   ',
    kDCMFindMethodBeginningMatch = 'bgwt',
    kDCMFindMethodContainsMatch = 'cont',
    kDCMFindMethodEndingMatch = 'ends',
    kDCMFindMethodForwardTrie = 'ftri',
    kDCMFindMethodBackwardTrie = 'btri',
};

typedef OptionBits DCMFieldAttributes;

enum {
    kDCMIndexedFieldMask = 1,
    kDCMRequiredFieldMask = 2,
    kDCMIdentifyFieldMask = 4,
    kDCMFixedSizeFieldMask = 8,
};
#define kDCMHiddenFieldMask 0x80000000U

typedef Boolean (*DCMProgressFilterProcPtr)(Boolean determinateProcess, UInt16 percentageComplete, UInt32 callbackUD);
typedef DCMProgressFilterProcPtr DCMProgressFilterUPP;

extern UInt32 DCMLibraryVersion(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMNewDictionary(DCMAccessMethodID accessMethodID, const FSSpec *newDictionaryFile, ScriptCode scriptTag, const AEDesc *listOfFieldInfoRecords, Boolean invisible, ItemCount recordCapacity, DCMDictionaryID *newDictionary) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMDeriveNewDictionary(DCMDictionaryID srcDictionary, const FSSpec *newDictionaryFile, ScriptCode scriptTag, Boolean invisible, ItemCount recordCapacity, DCMDictionaryID *newDictionary) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMDeleteDictionary(DCMDictionaryID dictionaryID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMRegisterDictionaryFile(const FSSpec *dictionaryFile, DCMDictionaryID *dictionaryID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMUnregisterDictionary(DCMDictionaryID dictionaryID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMOpenDictionary(DCMDictionaryID dictionaryID, ByteCount protectKeySize, ConstLogicalAddress protectKey, DCMDictionaryRef *dictionaryRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMCloseDictionary(DCMDictionaryRef dictionaryRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetDictionaryWriteAccess(DCMDictionaryRef dictionaryRef, Duration timeOutDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMReleaseDictionaryWriteAccess(DCMDictionaryRef dictionaryRef, Boolean commitTransaction) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMFindRecords(DCMDictionaryRef dictionaryRef, DCMFieldTag keyFieldTag, ByteCount keySize, ConstLogicalAddress keyData, DCMFindMethod findMethod, ItemCount preFetchedDataNum, DCMFieldTag preFetchedData[], ItemCount skipCount, ItemCount maxRecordCount, DCMFoundRecordIterator *recordIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount DCMCountRecordIterator(DCMFoundRecordIterator recordIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMIterateFoundRecord(DCMFoundRecordIterator recordIterator, ByteCount maxKeySize, ByteCount *actualKeySize, LogicalAddress keyData, DCMUniqueID *uniqueID, AEDesc *dataList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMDisposeRecordIterator(DCMFoundRecordIterator recordIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMCountRecord(DCMDictionaryID dictionaryID, ItemCount *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetRecordSequenceNumber(DCMDictionaryRef dictionaryRef, DCMFieldTag keyFieldTag, ByteCount keySize, ConstLogicalAddress keyData, DCMUniqueID uniqueID, ItemCount *sequenceNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetNthRecord(DCMDictionaryRef dictionaryRef, DCMFieldTag keyFieldTag, ItemCount serialNum, ByteCount maxKeySize, ByteCount *keySize, LogicalAddress keyData, DCMUniqueID *uniqueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetNextRecord(DCMDictionaryRef dictionaryRef, DCMFieldTag keyFieldTag, ByteCount keySize, ConstLogicalAddress keyData, DCMUniqueID uniqueID, ByteCount maxKeySize, ByteCount *nextKeySize, LogicalAddress nextKeyData, DCMUniqueID *nextUniqueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetPrevRecord(DCMDictionaryRef dictionaryRef, DCMFieldTag keyFieldTag, ByteCount keySize, ConstLogicalAddress keyData, DCMUniqueID uniqueID, ByteCount maxKeySize, ByteCount *prevKeySize, LogicalAddress prevKeyData, DCMUniqueID *prevUniqueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetFieldData(DCMDictionaryRef dictionaryRef, DCMFieldTag keyFieldTag, ByteCount keySize, ConstLogicalAddress keyData, DCMUniqueID uniqueID, ItemCount numOfData, const DCMFieldTag dataTag[], AEDesc *dataList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMSetFieldData(DCMDictionaryRef dictionaryRef, DCMFieldTag keyFieldTag, ByteCount keySize, ConstLogicalAddress keyData, DCMUniqueID uniqueID, const AEDesc *dataList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMAddRecord(DCMDictionaryRef dictionaryRef, DCMFieldTag keyFieldTag, ByteCount keySize, ConstLogicalAddress keyData, Boolean checkOnly, const AEDesc *dataList, DCMUniqueID *newUniqueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMDeleteRecord(DCMDictionaryRef dictionaryRef, DCMFieldTag keyFieldTag, ByteCount keySize, ConstLogicalAddress keyData, DCMUniqueID uniqueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMReorganizeDictionary(DCMDictionaryID dictionaryID, ItemCount extraCapacity, DCMProgressFilterUPP progressProc, UInt32 userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMCompactDictionary(DCMDictionaryID dictionaryID, DCMProgressFilterUPP progressProc, UInt32 userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetFileFromDictionaryID(DCMDictionaryID dictionaryID, FSSpec *fileRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetDictionaryIDFromFile(const FSSpec *fileRef, DCMDictionaryID *dictionaryID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DCMDictionaryID DCMGetDictionaryIDFromRef(DCMDictionaryRef dictionaryRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetDictionaryFieldInfo(DCMDictionaryID dictionaryID, DCMFieldTag fieldTag, AEDesc *fieldInfoRecord) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetFieldTagAndType(const AEDesc *fieldInfoRecord, DCMFieldTag *fieldTag, DCMFieldType *fieldType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetFieldMaxRecordSize(const AEDesc *fieldInfoRecord, ByteCount *maxRecordSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetFieldAttributes(const AEDesc *fieldInfoRecord, DCMFieldAttributes *attributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetFieldDefaultData(const AEDesc *fieldInfoRecord, DescType desiredType, AEDesc *fieldDefaultData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetFieldFindMethods(const AEDesc *fieldInfoRecord, ItemCount findMethodsArrayMaxSize, DCMFindMethod findMethodsArray[], ItemCount *actualNumberOfFindMethods) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMCreateFieldInfoRecord(DescType fieldTag, DescType fieldType, ByteCount maxRecordSize, DCMFieldAttributes fieldAttributes, AEDesc *fieldDefaultData, ItemCount numberOfFindMethods, DCMFindMethod findMethods[], AEDesc *fieldInfoRecord) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetDictionaryProperty(DCMDictionaryID dictionaryID, DCMFieldTag propertyTag, ByteCount maxPropertySize, ByteCount *actualSize, LogicalAddress propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMSetDictionaryProperty(DCMDictionaryID dictionaryID, DCMFieldTag propertyTag, ByteCount propertySize, ConstLogicalAddress propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetDictionaryPropertyList(DCMDictionaryID dictionaryID, ItemCount maxPropertyNum, ItemCount *numProperties, DCMFieldTag propertyTag[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMCreateDictionaryIterator(DCMDictionaryIterator *dictionaryIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMCreateAccessMethodIterator(DCMAccessMethodIterator *accessMethodIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount DCMCountObjectIterator(DCMObjectIterator iterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMIterateObject(DCMObjectIterator iterator, DCMObjectID *objectID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMResetObjectIterator(DCMObjectIterator iterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMDisposeObjectIterator(DCMObjectIterator iterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DCMGetAccessMethodIDFromName(ConstStr63Param accessMethodName, DCMAccessMethodID *accessMethodID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DICTIONARY__ */
