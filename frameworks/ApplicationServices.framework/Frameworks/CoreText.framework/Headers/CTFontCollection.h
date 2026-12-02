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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* A font collection that can change. */
typedef struct __CTFontCollection *CTMutableFontCollectionRef;

/* The option keys of 10.7: include the disabled fonts, and do not activate fonts automatically. */
CG_EXTERN const CFStringRef kCTFontCollectionIncludeDisabledFontsOption AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
CG_EXTERN const CFStringRef kCTFontCollectionDisallowAutoActivationOption AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return a mutable copy of ORIGINAL. */
CG_EXTERN CTMutableFontCollectionRef CTFontCollectionCreateMutableCopy(CTFontCollectionRef original) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the query descriptors of COLLECTION. */
CG_EXTERN CFArrayRef CTFontCollectionCopyQueryDescriptors(CTFontCollectionRef collection) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Set the query descriptors of COLLECTION to DESCRIPTORS. */
CG_EXTERN void CTFontCollectionSetQueryDescriptors(CTMutableFontCollectionRef collection, CFArrayRef descriptors) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the exclusion descriptors of COLLECTION. */
CG_EXTERN CFArrayRef CTFontCollectionCopyExclusionDescriptors(CTFontCollectionRef collection) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Set the exclusion descriptors of COLLECTION to DESCRIPTORS. */
CG_EXTERN void CTFontCollectionSetExclusionDescriptors(CTMutableFontCollectionRef collection, CFArrayRef descriptors) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the font descriptors that match COLLECTION, with OPTIONS. */
CG_EXTERN CFArrayRef CTFontCollectionCreateMatchingFontDescriptorsWithOptions(CTFontCollectionRef collection, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the font descriptors of the family FAMILYNAME that match COLLECTION, with OPTIONS. */
CG_EXTERN CFArrayRef CTFontCollectionCreateMatchingFontDescriptorsForFamily(CTFontCollectionRef collection, CFStringRef familyName, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The options of CTFontCollectionCopyFontAttribute and CTFontCollectionCopyFontAttributes. */
enum {
	kCTFontCollectionCopyDefaultOptions = 0,
	kCTFontCollectionCopyUnique = 1 << 0,
	kCTFontCollectionCopyStandardSort = 1 << 1
};
typedef uint32_t CTFontCollectionCopyOptions;

/* Return the values of the attribute ATTRIBUTENAME of the fonts of COLLECTION. */
CG_EXTERN CFArrayRef CTFontCollectionCopyFontAttribute(CTFontCollectionRef collection, CFStringRef attributeName, CTFontCollectionCopyOptions options) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the values of the attributes ATTRIBUTENAMES of the fonts of COLLECTION. */
CG_EXTERN CFArrayRef CTFontCollectionCopyFontAttributes(CTFontCollectionRef collection, CFSetRef attributeNames, CTFontCollectionCopyOptions options) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
