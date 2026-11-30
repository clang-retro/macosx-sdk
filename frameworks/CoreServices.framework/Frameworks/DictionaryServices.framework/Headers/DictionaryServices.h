/*
 * DictionaryServices.h: the Dictionary Services of Mac OS X 10.5: find
 * the definition of a word in the dictionaries of the system.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Dictionary Services documentation.
 */
#ifndef __DICTIONARYSERVICES__
#define __DICTIONARYSERVICES__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A dictionary. Give NULL to use the dictionaries of the user. */
typedef const struct __DCSDictionary *DCSDictionaryRef;

/* Return the range of the word or phrase at OFFSET in TEXTSTRING, or
   (kCFNotFound, 0) if no dictionary has it. */
extern CFRange DCSGetTermRangeInString(DCSDictionaryRef dictionary, CFStringRef textString, CFIndex offset) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Return the definition of the text in RANGE of TEXTSTRING as plain
   text, or NULL. */
extern CFStringRef DCSCopyTextDefinition(DCSDictionaryRef dictionary, CFStringRef textString, CFRange range) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif /* __DICTIONARYSERVICES__ */
