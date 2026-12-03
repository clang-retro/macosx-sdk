#ifndef __KEXTMANAGER_H__
#define __KEXTMANAGER_H__

#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

CFURLRef KextManagerCreateURLForBundleIdentifier(
    CFAllocatorRef allocator,
    CFStringRef    bundleIdentifier);

/*
 * clang-retro macosx-sdk changed this file on 2026-12-03: it adds
 * the load, unload and information functions of Mac OS X 10.6 and
 * 10.7, which the Mac OS X 10.6 and 10.7 SDKs declare.
 */
#include <AvailabilityMacros.h>
#include <libkern/OSReturn.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* Load the kext with the bundle identifier KEXTIDENTIFIER. */
OSReturn KextManagerLoadKextWithIdentifier(CFStringRef kextIdentifier,
                                           CFArrayRef dependencyKextAndFolderURLs)
    AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Load the kext at the URL KEXTURL. */
OSReturn KextManagerLoadKextWithURL(CFURLRef kextURL, CFArrayRef dependencyKextAndFolderURLs)
    AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 */

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* Unload the kext with the bundle identifier KEXTIDENTIFIER. */
OSReturn KextManagerUnloadKextWithIdentifier(CFStringRef kextIdentifier)
    AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Give information about the loaded kexts with the identifiers in
 * KEXTIDENTIFIERS (all when NULL), with the keys in INFOKEYS. */
CFDictionaryRef KextManagerCopyLoadedKextInfo(CFArrayRef kextIdentifiers, CFArrayRef infoKeys)
    AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#ifdef __cplusplus
}
#endif

#endif __KEXTMANAGER_H__
