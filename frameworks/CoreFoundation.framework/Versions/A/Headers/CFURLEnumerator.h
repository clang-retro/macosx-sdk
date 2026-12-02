/*
 * CFURLEnumerator.h: enumerate the contents of a directory or the
 * mounted volumes. Mac OS X 10.6 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Foundation documentation.
 */
#if !defined(__COREFOUNDATION_CFURLENUMERATOR__)
#define __COREFOUNDATION_CFURLENUMERATOR__ 1

#include <CoreFoundation/CFBase.h>
#include <CoreFoundation/CFArray.h>
#include <CoreFoundation/CFError.h>
#include <CoreFoundation/CFURL.h>

CF_EXTERN_C_BEGIN

/* The opaque reference to a URL enumerator. */
typedef const struct __CFURLEnumerator *CFURLEnumeratorRef;

/* Return the Core Foundation type identifier of CFURLEnumeratorRef. */
CF_EXPORT CFTypeID CFURLEnumeratorGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The options that control an enumeration. */
enum {
    kCFURLEnumeratorDefaultBehavior = 0,
    kCFURLEnumeratorDescendRecursively = 1UL << 0,
    kCFURLEnumeratorSkipInvisibles = 1UL << 1,
    kCFURLEnumeratorGenerateFileReferenceURLs = 1UL << 2,
    kCFURLEnumeratorSkipPackageContents = 1UL << 3,
    kCFURLEnumeratorIncludeDirectoriesPreOrder = 1UL << 4,
    kCFURLEnumeratorIncludeDirectoriesPostOrder = 1UL << 5
};
typedef CFOptionFlags CFURLEnumeratorOptions;

/* Make an enumerator for the contents of DIRECTORYURL. PROPERTYKEYS are
   the resource properties to get in advance for each URL. */
CF_EXPORT CFURLEnumeratorRef CFURLEnumeratorCreateForDirectoryURL(CFAllocatorRef alloc, CFURLRef directoryURL, CFURLEnumeratorOptions option, CFArrayRef propertyKeys) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Make an enumerator for the mounted volumes. */
CF_EXPORT CFURLEnumeratorRef CFURLEnumeratorCreateForMountedVolumes(CFAllocatorRef alloc, CFURLEnumeratorOptions option, CFArrayRef propertyKeys) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The results of CFURLEnumeratorGetNextURL. */
enum {
    kCFURLEnumeratorSuccess = 1,
    kCFURLEnumeratorEnd = 2,
    kCFURLEnumeratorError = 3
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
    , kCFURLEnumeratorDirectoryPostOrderSuccess = 4
#endif
};
typedef CFIndex CFURLEnumeratorResult;

/* Get the next URL of ENUMERATOR. On an error, ERROR gets the error. */
CF_EXPORT CFURLEnumeratorResult CFURLEnumeratorGetNextURL(CFURLEnumeratorRef enumerator, CFURLRef *url, CFErrorRef *error) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Do not go into the directory of the last URL that ENUMERATOR gave. */
CF_EXPORT void CFURLEnumeratorSkipDescendents(CFURLEnumeratorRef enumerator) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the depth of the last URL that ENUMERATOR gave, from the start directory. */
CF_EXPORT CFIndex CFURLEnumeratorGetDescendentLevel(CFURLEnumeratorRef enumerator) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return true when the source of ENUMERATOR changed during the enumeration. */
CF_EXPORT Boolean CFURLEnumeratorGetSourceDidChange(CFURLEnumeratorRef enumerator) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

CF_EXTERN_C_END

#endif /* ! __COREFOUNDATION_CFURLENUMERATOR__ */
