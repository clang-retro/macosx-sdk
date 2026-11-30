/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/PrintCore/PMTemplate*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PMTEMPLATE__
#define __PMTEMPLATE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <PrintCore/PMDefinitions.h>
#include <PrintCore/PMTicket.h>
#include <CoreFoundation/CoreFoundation.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef UInt16 PMValueType;

enum {
    kPMValueUndefined = 0,
    kPMValueBoolean = 1,
    kPMValueData = 2,
    kPMValueString = 3,
    kPMValueSInt32 = 4,
    kPMValueSInt32Range = 5,
    kPMValueDouble = 6,
    kPMValueDoubleRange = 7,
    kPMValuePMRect = 8,
    kPMValueDate = 9,
    kPMValueArray = 10,
    kPMValueDict = 11,
    kPMValueTicket = 12,
};

typedef UInt16 PMConstraintType;

enum {
    kPMConstraintUndefined = 0,
    kPMConstraintRange = 1,
    kPMConstraintList = 2,
    kPMConstraintPrivate = 3,
};

extern OSStatus PMTemplateCreate(PMTemplateRef *newTemplate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateDelete(PMTemplateRef *oldTemplate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateMergeTemplates(PMTemplateRef sourceTemplate, PMTemplateRef destTemplate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateIsLocked(PMTemplateRef srcTemplate, Boolean *isLocked) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateCreateXML(PMTemplateRef srcTemplate, CFDataRef *xmlData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateLoadFromXML(CFDataRef srcData, PMTemplateRef *destTemplate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateWriteXML(PMTemplateRef srcTemplate, FILE *xmlFile) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus PMTemplateMakeEntry(PMTemplateRef pmTemplate, CFStringRef key, PMValueType valueType, PMConstraintType constraintType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateRemoveEntry(PMTemplateRef pmTemplate, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetValueType(PMTemplateRef pmTemplate, CFStringRef key, PMValueType *valueType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetConstraintType(PMTemplateRef pmTemplate, CFStringRef key, PMConstraintType *constraintType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateValidateItem(PMTemplateRef pmTemplate, CFStringRef key, CFTypeRef item, Boolean *validationResults) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetCFDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, CFTypeRef defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetSInt32DefaultValue(PMTemplateRef pmTemplate, CFStringRef key, SInt32 defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetBooleanDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, Boolean defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetDoubleDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, double defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetPMRectDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, PMRect *defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetCFDataDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, CFDataRef defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetPMTicketDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, PMTicketRef defaultTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetSInt32RangeDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, SInt32 min, SInt32 max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetDoubleRangeDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, double min, double max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetCFDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, CFTypeRef *defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetSInt32DefaultValue(PMTemplateRef pmTemplate, CFStringRef key, SInt32 *defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetBooleanDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, Boolean *defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetDoubleDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, double *defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetPMRectDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, PMRect *defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetCFDataDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, CFDataRef *defaultValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetPMTicketDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, PMTicketRef *defaultTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetSInt32RangeDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, SInt32 *min, SInt32 *max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetDoubleRangeDefaultValue(PMTemplateRef pmTemplate, CFStringRef key, double *min, double *max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetCFArrayConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, CFArrayRef constraintValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetCFRangeConstraint(PMTemplateRef pmTemplate, CFStringRef key, CFTypeRef min, CFTypeRef max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetSInt32RangeConstraint(PMTemplateRef pmTemplate, CFStringRef key, SInt32 min, SInt32 max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetSInt32RangesConstraint(PMTemplateRef pmTemplate, CFStringRef key, SInt32 minForMin, SInt32 maxForMin, SInt32 minForMax, SInt32 maxForMax) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetDoubleRangeConstraint(PMTemplateRef pmTemplate, CFStringRef key, double min, double max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetDoubleRangesConstraint(PMTemplateRef pmTemplate, CFStringRef key, double minForMin, double maxForMin, double minForMax, double maxForMax) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetSInt32ListConstraint(PMTemplateRef pmTemplate, CFStringRef key, int listSize, SInt32 *sint32List) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetDoubleListConstraint(PMTemplateRef pmTemplate, CFStringRef key, int listSize, double *doubleList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetPMRectListConstraint(PMTemplateRef pmTemplate, CFStringRef key, int listSize, PMRect *rectList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateSetPMTicketListConstraint(PMTemplateRef pmTemplate, CFStringRef key, PMTicketRef listTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetCFArrayConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, CFArrayRef *constraintValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetCFRangeConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, CFTypeRef *min, CFTypeRef *max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetSInt32RangeConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, SInt32 *min, SInt32 *max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetSInt32RangesConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, SInt32 *minForMin, SInt32 *maxForMin, SInt32 *minForMax, SInt32 *maxForMax) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetDoubleRangeConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, double *min, double *max) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetDoubleRangesConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, double *minForMin, double *maxForMin, double *minForMax, double *maxForMax) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetSInt32ListConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, int *listSize, SInt32 *sint32List) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetDoubleListConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, int *listSize, double *doubleList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetPMRectListConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, int *listSize, PMRect *rectList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PMTemplateGetListTicketConstraintValue(PMTemplateRef pmTemplate, CFStringRef key, PMTicketRef *listTicket) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PMTEMPLATE__ */
