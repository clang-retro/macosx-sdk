/*
 * CGImageMetadata.h: the XMP metadata of an image (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Image I/O documentation.
 */
#ifndef CGIMAGEMETADATA_H_
#define CGIMAGEMETADATA_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

CG_EXTERN_C_BEGIN

/* A collection of metadata tags; it cannot change. */
typedef const struct CGImageMetadata *CGImageMetadataRef;
/* A collection of metadata tags that can change. */
typedef struct CGImageMetadata *CGMutableImageMetadataRef;
/* One metadata tag. */
typedef struct CGImageMetadataTag *CGImageMetadataTagRef;

/* Return the type identifiers. */
CG_EXTERN CFTypeID CGImageMetadataGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CFTypeID CGImageMetadataTagGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Make an empty collection or a copy that can change. */
CG_EXTERN CGMutableImageMetadataRef CGImageMetadataCreateMutable(void) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CGMutableImageMetadataRef CGImageMetadataCreateMutableCopy(CGImageMetadataRef metadata) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The namespaces of the standard XMP schemas. */
CG_EXTERN const CFStringRef kCGImageMetadataNamespaceExif AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataNamespaceExifAux AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataNamespaceDublinCore AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataNamespaceIPTCCore AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataNamespacePhotoshop AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataNamespaceTIFF AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataNamespaceXMPBasic AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataNamespaceXMPRights AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The prefixes of the standard XMP schemas. */
CG_EXTERN const CFStringRef kCGImageMetadataPrefixExif AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataPrefixExifAux AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataPrefixDublinCore AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataPrefixIPTCCore AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataPrefixPhotoshop AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataPrefixTIFF AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataPrefixXMPBasic AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataPrefixXMPRights AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The types of the value of a tag. */
enum {
	kCGImageMetadataTypeInvalid = -1,
	kCGImageMetadataTypeDefault = 0,
	kCGImageMetadataTypeString = 1,
	kCGImageMetadataTypeArrayUnordered = 2,
	kCGImageMetadataTypeArrayOrdered = 3,
	kCGImageMetadataTypeAlternateArray = 4,
	kCGImageMetadataTypeAlternateText = 5,
	kCGImageMetadataTypeStructure = 6
};
typedef int32_t CGImageMetadataType;

/* Make a tag. */
CG_EXTERN CGImageMetadataTagRef CGImageMetadataTagCreate(CFStringRef xmlns, CFStringRef prefix, CFStringRef name, CGImageMetadataType type, CFTypeRef value) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Return the parts of a tag. */
CG_EXTERN CFStringRef CGImageMetadataTagCopyNamespace(CGImageMetadataTagRef tag) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CFStringRef CGImageMetadataTagCopyPrefix(CGImageMetadataTagRef tag) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CFStringRef CGImageMetadataTagCopyName(CGImageMetadataTagRef tag) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CFTypeRef CGImageMetadataTagCopyValue(CGImageMetadataTagRef tag) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CGImageMetadataType CGImageMetadataTagGetType(CGImageMetadataTagRef tag) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CFArrayRef CGImageMetadataTagCopyQualifiers(CGImageMetadataTagRef tag) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Read the tags of a collection. */
CG_EXTERN CFArrayRef CGImageMetadataCopyTags(CGImageMetadataRef metadata) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CGImageMetadataTagRef CGImageMetadataCopyTagWithPath(CGImageMetadataRef metadata, CGImageMetadataTagRef parent, CFStringRef path) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CFStringRef CGImageMetadataCopyStringValueWithPath(CGImageMetadataRef metadata, CGImageMetadataTagRef parent, CFStringRef path) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Change the tags of a collection. */
CG_EXTERN bool CGImageMetadataRegisterNamespaceForPrefix(CGMutableImageMetadataRef metadata, CFStringRef xmlns, CFStringRef prefix, CFErrorRef *err) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN bool CGImageMetadataSetTagWithPath(CGMutableImageMetadataRef metadata, CGImageMetadataTagRef parent, CFStringRef path, CGImageMetadataTagRef tag) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN bool CGImageMetadataSetValueWithPath(CGMutableImageMetadataRef metadata, CGImageMetadataTagRef parent, CFStringRef path, CFTypeRef value) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN bool CGImageMetadataRemoveTagWithPath(CGMutableImageMetadataRef metadata, CGImageMetadataTagRef parent, CFStringRef path) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The block that receives each tag; return false to stop. */
typedef bool (^CGImageMetadataTagBlock)(CFStringRef path, CGImageMetadataTagRef tag);

/* Enumerate the tags too in the children of the tags. */
CG_EXTERN const CFStringRef kCGImageMetadataEnumerateRecursively AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Call BLOCK for each tag under ROOTPATH. */
CG_EXTERN void CGImageMetadataEnumerateTagsUsingBlock(CGImageMetadataRef metadata, CFStringRef rootPath, CFDictionaryRef options, CGImageMetadataTagBlock block) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Return the tag of an image property (for example kCGImagePropertyExifDictionary). */
CG_EXTERN CGImageMetadataTagRef CGImageMetadataCopyTagMatchingImageProperty(CGImageMetadataRef metadata, CFStringRef dictionaryName, CFStringRef propertyName) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN bool CGImageMetadataSetValueMatchingImageProperty(CGMutableImageMetadataRef metadata, CFStringRef dictionaryName, CFStringRef propertyName, CFTypeRef value) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Convert to and from XMP data. */
CG_EXTERN CFDataRef CGImageMetadataCreateXMPData(CGImageMetadataRef metadata, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CGImageMetadataRef CGImageMetadataCreateFromXMPData(CFDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The domain of the metadata errors. */
CG_EXTERN const CFStringRef kCFErrorDomainCGImageMetadata AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The metadata error codes. */
enum {
	kCGImageMetadataErrorUnknown = 0,
	kCGImageMetadataErrorUnsupportedFormat = 1,
	kCGImageMetadataErrorBadArgument = 2,
	kCGImageMetadataErrorConflictingArguments = 3,
	kCGImageMetadataErrorPrefixConflict = 4
};
typedef int32_t CGImageMetadataErrors;

CG_EXTERN_C_END

#endif

#endif
