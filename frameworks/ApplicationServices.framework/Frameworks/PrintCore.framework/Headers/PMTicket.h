/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/PrintCore/PMTicket*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PMTICKET__
#define __PMTICKET__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <PrintCore/PMDefinitions.h>
#include <CoreFoundation/CoreFoundation.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct OpaquePMTicketRef *PMTicketRef;

typedef struct OpaquePMTemplateRef *PMTemplateRef;

#define kPMLocked true

#define kPMUnlocked false

#define kPMJobTicket CFSTR("com.apple.print.JobTicket")

#define kPMDocumentTicket CFSTR("com.apple.print.DocumentTicket")

#define kPMPageTicket CFSTR("com.apple.print.PageTicket")

#define kPMPageFormatTicket CFSTR("com.apple.print.PageFormatTicket")

#define kPMPrintSettingsTicket CFSTR("com.apple.print.PrintSettingsTicket")

#define kPMPrinterInfoTicket CFSTR("com.apple.print.PrinterInfoTicket")

#define kPMPaperInfoTicket CFSTR("com.apple.print.PaperInfoTicket")

extern OSStatus PMTicketCreate(CFAllocatorRef allocator, CFStringRef ticketType, PMTicketRef *newTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketCopy(CFAllocatorRef allocator, PMTicketRef sourceTicket, PMTicketRef *destinationTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketRetain(PMTicketRef ticket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketRelease(PMTicketRef ticket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketReleaseAndClear(PMTicketRef *ticket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetRetainCount(PMTicketRef ticket, CFIndex *retainCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetLockedState(PMTicketRef ticket, Boolean *lockedState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketValidate(PMTicketRef ticket, PMTemplateRef verifyTemplate, Boolean *validTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetAPIVersion(PMTicketRef ticket, CFStringRef *apiVersion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetAllocator(PMTicketRef ticket, CFAllocatorRef *allocator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetType(PMTicketRef ticket, CFStringRef *ticketType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetTicket(PMTicketRef ticket, PMTicketRef ticketToAdd, CFIndex index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketContainsTicket(PMTicketRef ticket, CFStringRef requestedType, CFIndex index, Boolean *exists) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetTicket(PMTicketRef ticket, CFStringRef requestedType, CFIndex index, PMTicketRef *retrievedTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketRemoveTicket(PMTicketRef ticket, CFStringRef typeToRemove, CFIndex index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketToXML(PMTicketRef ticket, CFDataRef *xmlData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMXMLToTicket(CFAllocatorRef allocator, CFDataRef xmlData, PMTicketRef *ticket, CFStringRef *errorString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketReadXMLFromFile(CFAllocatorRef allocator, const char *path, PMTicketRef *ticket, CFStringRef *errorString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketWriteXMLToFile(PMTicketRef ticket, const char *path) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketWriteXML(PMTicketRef ticket, FILE *xmlFile) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus PMTicketSetItem(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFTypeRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetItem(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFTypeRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketContainsItem(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, Boolean *exists) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketCopyItem(PMTicketRef sourceTicket, PMTicketRef destTicket, CFStringRef clientID, CFStringRef key, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketDeleteItem(PMTicketRef ticket, CFStringRef clientID, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketLockItem(PMTicketRef ticket, CFStringRef clientID, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketUnlockItem(PMTicketRef ticket, CFStringRef clientID, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetCFString(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFStringRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetCFString(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFStringRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetCFArray(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFArrayRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetCFArray(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFArrayRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetCFDictionary(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFDictionaryRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetCFDictionary(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFDictionaryRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetCFData(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFDataRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetCFData(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFDataRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetCFDate(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFDateRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetCFDate(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFDateRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetCFNumber(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFNumberRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetCFNumber(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFNumberRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetCFBoolean(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, CFBooleanRef item, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetCFBoolean(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, CFBooleanRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetBoolean(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, Boolean value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetBoolean(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, Boolean *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetSInt32(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, SInt32 value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetSInt32(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, SInt32 *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetUInt32(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, UInt32 value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetUInt32(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, UInt32 *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetDouble(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, double value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetDouble(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, double *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetPMRect(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const PMRect *value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetPMRect(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, PMRect *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetPMResolution(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const PMResolution *value, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketGetPMResolution(PMTicketRef ticket, UInt32 nodeIndex1, UInt32 nodeIndex2, CFStringRef key, PMResolution *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetSInt32Array(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const SInt32 *values, UInt32 arraySize, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetUInt32Array(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const UInt32 *values, UInt32 arraySize, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetDoubleArray(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const double *values, UInt32 arraySize, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetPMRectArray(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const PMRect *values, UInt32 arraySize, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTicketSetPMResolutionArray(PMTicketRef ticket, CFStringRef clientID, CFStringRef key, const PMResolution *values, UInt32 arraySize, Boolean locked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PMTICKET__ */
