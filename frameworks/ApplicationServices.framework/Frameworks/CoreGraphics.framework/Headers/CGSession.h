/*
 * CGSession.h: the login session of the window server (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Display Services and Quartz Event Services documentation.
 */
#ifndef CGSESSION_H_
#define CGSESSION_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

/* The keys of the session dictionary. */
#define kCGSessionUserIDKey CFSTR("kCGSSessionUserIDKey")
#define kCGSessionUserNameKey CFSTR("kCGSSessionUserNameKey")
#define kCGSessionConsoleSetKey CFSTR("kCGSSessionConsoleSetKey")
#define kCGSessionOnConsoleKey CFSTR("kCGSSessionOnConsoleKey")
#define kCGSessionLoginDoneKey CFSTR("kCGSessionLoginDoneKey")

/* The notifications of notify(3) when the console session changes. */
#define kCGNotifyGUIConsoleSessionChanged "com.apple.coregraphics.GUIConsoleSessionChanged"
#define kCGNotifyGUISessionUserChanged "com.apple.coregraphics.GUISessionUserChanged"

CG_EXTERN CFDictionaryRef CGSessionCopyCurrentDictionary(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

CG_EXTERN_C_END

#endif
