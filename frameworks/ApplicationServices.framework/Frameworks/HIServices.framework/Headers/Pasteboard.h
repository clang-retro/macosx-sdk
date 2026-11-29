/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/Pasteboard*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PASTEBOARD__
#define __PASTEBOARD__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct OpaquePasteboardRef *PasteboardRef;

typedef void *PasteboardItemID;

typedef OptionBits PasteboardSyncFlags;

enum {
    kPasteboardModified = 1 << 0,
    kPasteboardClientIsOwner = 1 << 1,
};

typedef OptionBits PasteboardFlavorFlags;

enum {
    kPasteboardFlavorNoFlags = 0,
    kPasteboardFlavorSenderOnly = 1 << 0,
    kPasteboardFlavorSenderTranslated = 1 << 1,
    kPasteboardFlavorNotSaved = 1 << 2,
    kPasteboardFlavorRequestOnly = 1 << 3,
    kPasteboardFlavorSystemTranslated = 1 << 8,
    kPasteboardFlavorPromised = 1 << 9,
};

typedef OSType PasteboardStandardLocation;

enum {
    kPasteboardStandardLocationTrash = 'trsh',
    kPasteboardStandardLocationUnknown = 'unkn',
};

#define kPasteboardClipboard CFSTR("com.apple.pasteboard.clipboard")

#define kPasteboardFind CFSTR("com.apple.pasteboard.find")

#define kPasteboardUniqueName ((CFStringRef)NULL)

#define kPasteboardResolveAllPromises ((PasteboardRef)NULL)

extern CFTypeID PasteboardGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardCreate(CFStringRef inName, PasteboardRef *outPasteboard) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern PasteboardSyncFlags PasteboardSynchronize(PasteboardRef inPasteboard) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardClear(PasteboardRef inPasteboard) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardCopyName(PasteboardRef inPasteboard, CFStringRef *outName) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus PasteboardGetItemCount(PasteboardRef inPasteboard, ItemCount *outItemCount) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardGetItemIdentifier(PasteboardRef inPasteboard, CFIndex inIndex, PasteboardItemID *outItem) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardCopyItemFlavors(PasteboardRef inPasteboard, PasteboardItemID inItem, CFArrayRef *outFlavorTypes) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardGetItemFlavorFlags(PasteboardRef inPasteboard, PasteboardItemID inItem, CFStringRef inFlavorType, PasteboardFlavorFlags *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardCopyItemFlavorData(PasteboardRef inPasteboard, PasteboardItemID inItem, CFStringRef inFlavorType, CFDataRef *outData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardPutItemFlavor(PasteboardRef inPasteboard, PasteboardItemID inItem, CFStringRef inFlavorType, CFDataRef inData, PasteboardFlavorFlags inFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardCopyPasteLocation(PasteboardRef inPasteboard, CFURLRef *outPasteLocation) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardSetPasteLocation(PasteboardRef inPasteboard, CFURLRef inPasteLocation) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef OSStatus (*PasteboardPromiseKeeperProcPtr)(PasteboardRef pasteboard, PasteboardItemID item, CFStringRef flavorType, void *context);
typedef PasteboardPromiseKeeperProcPtr PasteboardPromiseKeeperUPP;

extern OSStatus PasteboardSetPromiseKeeper(PasteboardRef inPasteboard, PasteboardPromiseKeeperProcPtr inPromiseKeeper, void *inContext) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus PasteboardResolvePromises(PasteboardRef inPasteboard) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PASTEBOARD__ */
