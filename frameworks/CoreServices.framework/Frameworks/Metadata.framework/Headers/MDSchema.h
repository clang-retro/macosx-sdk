/*
 * MDSchema.h: the metadata schema: the attributes that the system knows,
 * their types and their display names.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Spotlight documentation.
 */
#ifndef __MDSCHEMA__
#define __MDSCHEMA__

#include <Metadata/MDItem.h>

MD_BEGIN_C_DECLS

/* Return a dictionary with the keys kMDAttributeDisplayValues and
   kMDAttributeAllValues (and kMDAttributeReadOnlyValues from 10.5). */
MD_EXPORT CFDictionaryRef MDSchemaCopyAttributesForContentType(CFStringRef contentTypeUTI) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return a dictionary with the keys kMDAttributeName, kMDAttributeType
   and kMDAttributeMultiValued. */
MD_EXPORT CFDictionaryRef MDSchemaCopyMetaAttributesForAttribute(CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT CFArrayRef MDSchemaCopyAllAttributes(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT CFStringRef MDSchemaCopyDisplayNameForAttribute(CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT CFStringRef MDSchemaCopyDisplayDescriptionForAttribute(CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

MD_EXPORT const CFStringRef kMDAttributeDisplayValues AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDAttributeAllValues AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDAttributeName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDAttributeType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDAttributeMultiValued AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
MD_EXPORT const CFStringRef kMDAttributeReadOnlyValues AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
/* The spelling is the spelling of the exported name. */
MD_EXPORT const CFStringRef kMDExporterAvaliable AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

MD_END_C_DECLS

#endif /* __MDSCHEMA__ */
