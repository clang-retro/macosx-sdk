/*
 * MDLineage.h: the lineage of a file. A lineage is a dictionary that
 * records the files that a file came from, so that a program can find
 * the copies and versions of a file (Mac OS X 10.5 only).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Spotlight documentation.
 */
#ifndef __MDLINEAGE__
#define __MDLINEAGE__

#include <Metadata/MDItem.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
MD_BEGIN_C_DECLS

/* Make a new lineage. */
MD_EXPORT CFDictionaryRef MDLineageCreate(CFAllocatorRef allocator) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Read the lineage of the file at fileURL. */
MD_EXPORT CFDictionaryRef MDLineageCreateFromFile(CFAllocatorRef allocator, CFURLRef fileURL) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Make a new lineage that branches from the lineage of the file at fileURL. */
MD_EXPORT CFDictionaryRef MDLineageCreateBranchFromFile(CFAllocatorRef allocator, CFURLRef fileURL) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Write the lineage to the file at fileURL. Return true on success. */
MD_EXPORT Boolean MDLineageSetOnFile(CFDictionaryRef lineage, CFURLRef fileURL) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Remove the lineage from the file at fileURL. Return true on success. */
MD_EXPORT Boolean MDLineageRemoveFromFile(CFURLRef fileURL) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Return a query string that finds the items with the lineage of item. */
MD_EXPORT CFStringRef MDLineageCreateQueryString(MDItemRef item) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Return the items of family that descend from item and have no descendants. */
MD_EXPORT CFArrayRef MDLineageCopyLeafDescendants(MDItemRef item, CFArrayRef family) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

MD_END_C_DECLS
#endif

#endif /* __MDLINEAGE__ */
