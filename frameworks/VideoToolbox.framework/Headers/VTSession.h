/*
 * VTSession.h: the properties of the Video Toolbox sessions.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Toolbox documentation.
 */
#ifndef VTSESSION_H
#define VTSESSION_H

#include <VideoToolbox/VTBase.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A compression, decompression or pixel transfer session. */
typedef CFTypeRef VTSessionRef;

/* The keys of the dictionary that describes a property. */
VT_EXPORT const CFStringRef kVTPropertyDocumentationKey VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertyReadWriteStatusKey VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertyReadWriteStatus_ReadOnly VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertyReadWriteStatus_ReadWrite VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertyShouldBeSerializedKey VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertySupportedValueListKey VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertySupportedValueMaximumKey VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertySupportedValueMinimumKey VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertyTypeKey VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertyType_Boolean VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertyType_Enumeration VT_AVAILABLE_10_8;
VT_EXPORT const CFStringRef kVTPropertyType_Number VT_AVAILABLE_10_8;

/* Return the properties that SESSION supports. */
VT_EXPORT OSStatus VTSessionCopySupportedPropertyDictionary(VTSessionRef session, CFDictionaryRef *supportedPropertyDictionaryOut) VT_AVAILABLE_10_8;
/* Set a property or a dictionary of properties of SESSION. */
VT_EXPORT OSStatus VTSessionSetProperty(VTSessionRef session, CFStringRef propertyKey, CFTypeRef propertyValue) VT_AVAILABLE_10_8;
VT_EXPORT OSStatus VTSessionSetProperties(VTSessionRef session, CFDictionaryRef propertyDictionary) VT_AVAILABLE_10_8;
/* Copy a property of SESSION. */
VT_EXPORT OSStatus VTSessionCopyProperty(VTSessionRef session, CFStringRef propertyKey, CFAllocatorRef allocator, void *propertyValueOut) VT_AVAILABLE_10_8;
/* Copy the properties of SESSION that can be serialized. */
VT_EXPORT OSStatus VTSessionCopySerializableProperties(VTSessionRef session, CFAllocatorRef allocator, CFDictionaryRef *dictionaryOut) VT_AVAILABLE_10_8;

#ifdef __cplusplus
}
#endif

#endif
