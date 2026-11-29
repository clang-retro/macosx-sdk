/*
 * CTFontCollection.h: font collections: groups of font descriptors.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTFONTCOLLECTION_H_
#define CTFONTCOLLECTION_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CTFontDescriptor.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTFontCollection *CTFontCollectionRef;

/* Compares two font descriptors, to sort a collection. */
typedef CFComparisonResult (*CTFontCollectionSortDescriptorsCallback)(CTFontDescriptorRef first, CTFontDescriptorRef second, void *refCon);

CG_EXTERN CFTypeID CTFontCollectionGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the options dictionary. */
CG_EXTERN const CFStringRef kCTFontCollectionRemoveDuplicatesOption AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CTFontCollectionRef CTFontCollectionCreateFromAvailableFonts(CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontCollectionRef CTFontCollectionCreateWithFontDescriptors(CFArrayRef descriptors, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontCollectionRef CTFontCollectionCreateCopyWithFontDescriptors(CTFontCollectionRef original, CFArrayRef descriptors, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CTFontCollectionCreateMatchingFontDescriptors(CTFontCollectionRef collection) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CTFontCollectionCreateMatchingFontDescriptorsSortedWithCallback(CTFontCollectionRef collection, CTFontCollectionSortDescriptorsCallback sortCallback, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN_C_END

#endif
