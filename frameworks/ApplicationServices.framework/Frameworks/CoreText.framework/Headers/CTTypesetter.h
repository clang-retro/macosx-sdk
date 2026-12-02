/*
 * CTTypesetter.h: typesetters: make lines and find line breaks.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTTYPESETTER_H_
#define CTTYPESETTER_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CTLine.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTTypesetter *CTTypesetterRef;

CG_EXTERN CFTypeID CTTypesetterGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the options dictionary. */
CG_EXTERN const CFStringRef kCTTypesetterOptionDisableBidiProcessing AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTTypesetterOptionForcedEmbeddingLevel AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CTTypesetterRef CTTypesetterCreateWithAttributedString(CFAttributedStringRef string) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTTypesetterRef CTTypesetterCreateWithAttributedStringAndOptions(CFAttributedStringRef string, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTLineRef CTTypesetterCreateLine(CTTypesetterRef typesetter, CFRange stringRange) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFIndex CTTypesetterSuggestLineBreak(CTTypesetterRef typesetter, CFIndex startIndex, double width) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFIndex CTTypesetterSuggestClusterBreak(CTTypesetterRef typesetter, CFIndex startIndex, double width) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Make a line from STRINGRANGE, with its first glyph at the pen offset OFFSET. */
CG_EXTERN CTLineRef CTTypesetterCreateLineWithOffset(CTTypesetterRef typesetter, CFRange stringRange, double offset) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the end of the line that starts at STARTINDEX and fits WIDTH, from the pen offset OFFSET. */
CG_EXTERN CFIndex CTTypesetterSuggestLineBreakWithOffset(CTTypesetterRef typesetter, CFIndex startIndex, double width, double offset) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the end of the cluster break that starts at STARTINDEX and fits WIDTH, from the pen offset OFFSET. */
CG_EXTERN CFIndex CTTypesetterSuggestClusterBreakWithOffset(CTTypesetterRef typesetter, CFIndex startIndex, double width, double offset) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
