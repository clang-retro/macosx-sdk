/*
 * CTFontManagerErrors.h: the errors of the font manager. Mac OS X 10.6
 * and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTFONTMANAGERERRORS_H_
#define CTFONTMANAGERERRORS_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>

CG_EXTERN_C_BEGIN

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The error domain of the font manager. */
CG_EXTERN const CFStringRef kCTFontManagerErrorDomain AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The key of the user info of an error: the array of the font URLs that caused it. */
CG_EXTERN const CFStringRef kCTFontManagerErrorFontURLsKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The error codes of the font manager. */
enum {
	kCTFontManagerErrorFileNotFound = 101,
	kCTFontManagerErrorInsufficientPermissions = 102,
	kCTFontManagerErrorUnrecognizedFormat = 103,
	kCTFontManagerErrorInvalidFontData = 104,
	kCTFontManagerErrorAlreadyRegistered = 105,
	kCTFontManagerErrorNotRegistered = 201,
	kCTFontManagerErrorInUse = 202,
	kCTFontManagerErrorSystemRequired = 203
};
typedef CFIndex CTFontManagerError;
#endif

CG_EXTERN_C_END

#endif
