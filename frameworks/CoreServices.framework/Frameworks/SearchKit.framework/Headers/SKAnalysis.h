/*
 * SKAnalysis.h: the keys of the text analysis properties of an index.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Search Kit documentation.
 */
#ifndef __SKANALYSIS__
#define __SKANALYSIS__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The keys of the analysis properties dictionary of SKIndexCreateWithURL
   and SKIndexCreateWithMutableData. */
extern const CFStringRef kSKMinTermLength AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern const CFStringRef kSKSubstitutions AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern const CFStringRef kSKStopWords AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern const CFStringRef kSKProximityIndexing AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kSKMaximumTerms AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kSKTermChars AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kSKStartTermChars AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kSKEndTermChars AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Not used from Mac OS X 10.4. */
extern const CFStringRef kSKLanguageTypes AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif /* __SKANALYSIS__ */
