/*
 * SMLoginItem.h: the login items of an application that are inside its
 * bundle (Mac OS X 10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Service Management documentation.
 */
#ifndef __SMLOGINITEM_H__
#define __SMLOGINITEM_H__

#include <CoreFoundation/CoreFoundation.h>
#include <AvailabilityMacros.h>

#if defined(__cplusplus)
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Enable or disable the login item with the bundle identifier
 * IDENTIFIER, which is in Contents/Library/LoginItems of the
 * application. */
CF_EXPORT Boolean SMLoginItemSetEnabled(CFStringRef identifier, Boolean enabled)
    AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if defined(__cplusplus)
}
#endif

#endif /* __SMLOGINITEM_H__ */
