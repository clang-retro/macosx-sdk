/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ATS/ATSFont*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ATSFONT__
#define __ATSFONT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ATS/ATSTypes.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ATSFontFilter ATSFontFilter;
typedef struct ATSFontQuerySourceContext ATSFontQuerySourceContext;

enum {
    kATSOptionFlagsDefault = kNilOptions,
    kATSOptionFlagsComposeFontPostScriptName = 1 << 0,
    kATSOptionFlagsUseDataForkAsResourceFork = 1 << 8,
    kATSOptionFlagsUseResourceFork = 2 << 8,
    kATSOptionFlagsUseDataFork = 3 << 8,
};

enum {
    kATSIterationCompleted = -980,
    kATSInvalidFontFamilyAccess = -981,
    kATSInvalidFontAccess = -982,
    kATSIterationScopeModified = -983,
    kATSInvalidFontTableAccess = -984,
    kATSInvalidFontContainerAccess = -985,
    kATSInvalidGlyphAccess = -986,
};

typedef UInt32 ATSFontContext;

enum {
    kATSFontContextUnspecified = 0,
    kATSFontContextGlobal = 1,
    kATSFontContextLocal = 2,
};

enum {
    kATSOptionFlagsActivateDisabled = 0x00000001 << 5,
    kATSOptionFlagsProcessSubdirectories = 0x00000001 << 6,
    kATSOptionFlagsDoNotNotify = 0x00000001 << 7,
};

enum {
    kATSOptionFlagsIterateByPrecedenceMask = 0x00000001 << 5,
    kATSOptionFlagsIncludeDisabledMask = 0x00000001 << 7,
    kATSOptionFlagsIterationScopeMask = 0x00000007 << 12,
    kATSOptionFlagsDefaultScope = 0x00000000 << 12,
    kATSOptionFlagsUnRestrictedScope = 0x00000001 << 12,
    kATSOptionFlagsRestrictedScope = 0x00000002 << 12,
};

typedef UInt32 ATSFontFormat;

enum {
    kATSFontFormatUnspecified = 0,
};

typedef OSStatus (*ATSFontFamilyApplierFunction)(ATSFontFamilyRef iFamily, void *iRefCon);

typedef OSStatus (*ATSFontApplierFunction)(ATSFontRef iFont, void *iRefCon);

typedef struct ATSFontFamilyIterator_ *ATSFontFamilyIterator;

typedef struct ATSFontIterator_ *ATSFontIterator;

enum {
    kATSFontFilterCurrentVersion = 0,
};

typedef UInt32 ATSFontFilterSelector;

enum {
    kATSFontFilterSelectorUnspecified = 0,
    kATSFontFilterSelectorGeneration = 3,
    kATSFontFilterSelectorFontFamily = 7,
    kATSFontFilterSelectorFontFamilyApplierFunction = 8,
    kATSFontFilterSelectorFontApplierFunction = 9,
    kATSFileReferenceFilterSelector = 10,
};

struct ATSFontFilter {
    UInt32 version;
    ATSFontFilterSelector filterSelector;
    union {
        ATSGeneration generationFilter;
        ATSFontFamilyRef fontFamilyFilter;
        ATSFontFamilyApplierFunction fontFamilyApplierFunctionFilter;
        ATSFontApplierFunction fontApplierFunctionFilter;
        const FSRef *fontFileRefFilter;
    } filter;
};

typedef struct ATSFontNotificationRefPrivate *ATSFontNotificationRef;

typedef struct ATSFontNotificationInfoRefPrivate *ATSFontNotificationInfoRef;

typedef UInt32 ATSFontNotifyOption;

enum {
    kATSFontNotifyOptionDefault = 0,
    kATSFontNotifyOptionReceiveWhileSuspended = 1 << 0,
};

typedef UInt32 ATSFontNotifyAction;

enum {
    kATSFontNotifyActionFontsChanged = 1,
    kATSFontNotifyActionDirectoriesChanged = 2,
};

typedef void (*ATSNotificationCallback)(ATSFontNotificationInfoRef info, void *refCon);

typedef UInt32 ATSFontAutoActivationSetting;

enum {
    kATSFontAutoActivationDefault = 0,
    kATSFontAutoActivationDisabled = 1,
    kATSFontAutoActivationEnabled = 2,
    kATSFontAutoActivationAsk = 4,
};

extern ATSGeneration ATSGetGeneration(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontActivateFromFileSpecification(const FSSpec *iFile, ATSFontContext iContext, ATSFontFormat iFormat, void *iReserved, ATSOptionFlags iOptions, ATSFontContainerRef *oContainer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontActivateFromFileReference(const FSRef *iFile, ATSFontContext iContext, ATSFontFormat iFormat, void *iRefCon, ATSOptionFlags iOptions, ATSFontContainerRef *oContainer) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus ATSFontActivateFromMemory(LogicalAddress iData, ByteCount iLength, ATSFontContext iContext, ATSFontFormat iFormat, void *iReserved, ATSOptionFlags iOptions, ATSFontContainerRef *oContainer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontDeactivate(ATSFontContainerRef iContainer, void *iRefCon, ATSOptionFlags iOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontGetContainerFromFileReference(const FSRef *iFile, ATSFontContext iContext, ATSOptionFlags iOptions, ATSFontContainerRef *oContainer) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus ATSFontGetContainer(ATSFontRef iFont, ATSOptionFlags iOptions, ATSFontContainerRef *oContainer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus ATSFontSetEnabled(ATSFontRef iFont, ATSOptionFlags iOptions, Boolean iEnabled) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean ATSFontIsEnabled(ATSFontRef iFont) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus ATSFontFamilyApplyFunction(ATSFontFamilyApplierFunction iFunction, void *iRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontFamilyIteratorCreate(ATSFontContext iContext, const ATSFontFilter *iFilter, void *iRefCon, ATSOptionFlags iOptions, ATSFontFamilyIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontFamilyIteratorRelease(ATSFontFamilyIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontFamilyIteratorReset(ATSFontContext iContext, const ATSFontFilter *iFilter, void *iRefCon, ATSOptionFlags iOptions, ATSFontFamilyIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontFamilyIteratorNext(ATSFontFamilyIterator iIterator, ATSFontFamilyRef *oFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ATSFontFamilyRef ATSFontFamilyFindFromName(CFStringRef iName, ATSOptionFlags iOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ATSGeneration ATSFontFamilyGetGeneration(ATSFontFamilyRef iFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontFamilyGetName(ATSFontFamilyRef iFamily, ATSOptionFlags iOptions, CFStringRef *oName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TextEncoding ATSFontFamilyGetEncoding(ATSFontFamilyRef iFamily) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontApplyFunction(ATSFontApplierFunction iFunction, void *iRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontIteratorCreate(ATSFontContext iContext, const ATSFontFilter *iFilter, void *iRefCon, ATSOptionFlags iOptions, ATSFontIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontIteratorRelease(ATSFontIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontIteratorReset(ATSFontContext iContext, const ATSFontFilter *iFilter, void *iRefCon, ATSOptionFlags iOptions, ATSFontIterator *ioIterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontIteratorNext(ATSFontIterator iIterator, ATSFontRef *oFont) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ATSFontRef ATSFontFindFromName(CFStringRef iName, ATSOptionFlags iOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ATSFontRef ATSFontFindFromPostScriptName(CFStringRef iName, ATSOptionFlags iOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontFindFromContainer(ATSFontContainerRef iContainer, ATSOptionFlags iOptions, ItemCount iCount, ATSFontRef *ioArray, ItemCount *oCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ATSGeneration ATSFontGetGeneration(ATSFontRef iFont) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontGetName(ATSFontRef iFont, ATSOptionFlags iOptions, CFStringRef *oName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontGetPostScriptName(ATSFontRef iFont, ATSOptionFlags iOptions, CFStringRef *oName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontGetTableDirectory(ATSFontRef iFont, ByteCount iBufferSize, void *ioBuffer, ByteCount *oSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontGetTable(ATSFontRef iFont, FourCharCode iTag, ByteOffset iOffset, ByteCount iBufferSize, void *ioBuffer, ByteCount *oSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontGetHorizontalMetrics(ATSFontRef iFont, ATSOptionFlags iOptions, ATSFontMetrics *oMetrics) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontGetVerticalMetrics(ATSFontRef iFont, ATSOptionFlags iOptions, ATSFontMetrics *oMetrics) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ATSFontFamilyRef ATSFontFamilyFindFromQuickDrawName(ConstStr255Param iName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontFamilyGetQuickDrawName(ATSFontFamilyRef iFamily, Str255 oName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontGetFileSpecification(ATSFontRef iFont, FSSpec *oFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontGetFileReference(ATSFontRef iFont, FSRef *oFile) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus ATSFontGetFontFamilyResource(ATSFontRef iFont, ByteCount iBufferSize, void *ioBuffer, ByteCount *oSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ATSFontNotify(ATSFontNotifyAction action, void *info) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ATSFontNotificationSubscribe(ATSNotificationCallback callback, ATSFontNotifyOption options, void *iRefcon, ATSFontNotificationRef *oNotificationRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ATSFontNotificationUnsubscribe(ATSFontNotificationRef notificationRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ATSFontAutoActivationSetting ATSFontGetAutoActivationSettingForApplication(CFURLRef iApplicationFileURL) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus ATSFontSetAutoActivationSettingForApplication(ATSFontAutoActivationSetting iSetting, CFURLRef iApplicationFileURL) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern ATSFontAutoActivationSetting ATSFontGetGlobalAutoActivationSetting(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus ATSFontSetGlobalAutoActivationSetting(ATSFontAutoActivationSetting iSetting) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

typedef enum {
    kATSQueryActivateFontMessage = 'atsa',
} ATSFontQueryMessageID;

typedef CFPropertyListRef (*ATSFontQueryCallback)(ATSFontQueryMessageID msgid, CFPropertyListRef data, void *refCon);

struct ATSFontQuerySourceContext {
    UInt32 version;
    void *refCon;
    CFAllocatorRetainCallBack retain;
    CFAllocatorReleaseCallBack release;
};

extern CFRunLoopSourceRef ATSCreateFontQueryRunLoopSource(CFIndex queryOrder, CFIndex sourceOrder, ATSFontQueryCallback callout, const ATSFontQuerySourceContext *context) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSFONT__ */
