/*
 * CTTextTab.h: text tabs: the tab stops of a paragraph.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTTEXTTAB_H_
#define CTTEXTTAB_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CTParagraphStyle.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTTextTab *CTTextTabRef;

CG_EXTERN CFTypeID CTTextTabGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the options dictionary. */
CG_EXTERN const CFStringRef kCTTabColumnTerminatorsAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CTTextTabRef CTTextTabCreate(CTTextAlignment alignment, double location, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTTextAlignment CTTextTabGetAlignment(CTTextTabRef tab) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN double CTTextTabGetLocation(CTTextTabRef tab) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFDictionaryRef CTTextTabGetOptions(CTTextTabRef tab) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN_C_END

#endif
