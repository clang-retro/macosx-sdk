/*
 * SKDocument.h: the documents of Search Kit. A document has a scheme
 * (such as "file"), a name and a parent document.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Search Kit documentation.
 */
#ifndef __SKDOCUMENT__
#define __SKDOCUMENT__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A document is a Core Foundation object. */
typedef CFTypeRef SKDocumentRef;

extern CFTypeID SKDocumentGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern SKDocumentRef SKDocumentCreateWithURL(CFURLRef inURL) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFURLRef SKDocumentCopyURL(SKDocumentRef inDocument) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKDocumentRef SKDocumentCreate(CFStringRef inScheme, SKDocumentRef inParent, CFStringRef inName) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFStringRef SKDocumentGetSchemeName(SKDocumentRef inDocument) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFStringRef SKDocumentGetName(SKDocumentRef inDocument) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKDocumentRef SKDocumentGetParent(SKDocumentRef inDocument) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif /* __SKDOCUMENT__ */
