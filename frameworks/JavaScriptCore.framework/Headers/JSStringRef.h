/*
 * JSStringRef.h: the UTF-16 strings of JavaScriptCore (Mac OS X 10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published JavaScriptCore documentation.
 */
#ifndef JSStringRef_h
#define JSStringRef_h

#include <JavaScriptCore/JSBase.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A UTF-16 code unit. */
typedef unsigned short JSChar;

JS_EXPORT JSStringRef JSStringCreateWithCharacters(const JSChar *chars, size_t numChars);
JS_EXPORT JSStringRef JSStringCreateWithUTF8CString(const char *string);
JS_EXPORT JSStringRef JSStringRetain(JSStringRef string);
JS_EXPORT void JSStringRelease(JSStringRef string);
JS_EXPORT size_t JSStringGetLength(JSStringRef string);
JS_EXPORT const JSChar *JSStringGetCharactersPtr(JSStringRef string);
/* Return the largest number of bytes that the UTF-8 form of string can
   need, with the terminating null byte. */
JS_EXPORT size_t JSStringGetMaximumUTF8CStringSize(JSStringRef string);
/* Copy string as a null-terminated UTF-8 string into buffer. Return the
   number of bytes written, with the null byte. */
JS_EXPORT size_t JSStringGetUTF8CString(JSStringRef string, char *buffer, size_t bufferSize);
JS_EXPORT bool JSStringIsEqual(JSStringRef a, JSStringRef b);
JS_EXPORT bool JSStringIsEqualToUTF8CString(JSStringRef a, const char *b);

#ifdef __cplusplus
}
#endif

#endif /* JSStringRef_h */
