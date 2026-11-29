/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CommonPanels/NSL*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __NSL__
#define __NSL__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Events.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct NSLDialogOptions NSLDialogOptions;

typedef UInt32 NSLDialogOptionFlags;

enum {
    kNSLDefaultNSLDlogOptions = 0,
    kNSLNoURLTEField = 1,
    kNSLAddServiceTypes = 2,
    kNSLClientHandlesRecents = 4,
};

struct NSLDialogOptions {
    UInt16 version;
    NSLDialogOptionFlags dialogOptionFlags;
    Str255 windowTitle;
    Str255 actionButtonLabel;
    Str255 cancelButtonLabel;
    Str255 message;
};

typedef void (*NSLEventProcPtr)(EventRecord *newEvent, void *userContext);
typedef NSLEventProcPtr NSLEventUPP;
extern NSLEventUPP NewNSLEventUPP(NSLEventProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNSLEventUPP(NSLEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeNSLEventUPP(EventRecord *newEvent, void *userContext, NSLEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*NSLURLFilterProcPtr)(char *url, Str255 displayString);
typedef NSLURLFilterProcPtr NSLURLFilterUPP;
extern NSLURLFilterUPP NewNSLURLFilterUPP(NSLURLFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNSLURLFilterUPP(NSLURLFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeNSLURLFilterUPP(char *url, Str255 displayString, NSLURLFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLGetDefaultDialogOptions(NSLDialogOptions *dialogOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern char * NSLFreeURL(char *url) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLStandardGetURL(NSLDialogOptions *dialogOptions, NSLEventUPP eventProc, void *eventProcContextPtr, NSLURLFilterUPP filterProc, char *serviceTypeList, char **userSelectedURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NSLSaveURLAliasToFolder(OSType folderSelectorType, const char *url, const char *userFriendlyName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __NSL__ */
