/*
 * JSBase.h: the basic types of the JavaScriptCore C interface, and the
 * functions that evaluate scripts and collect garbage (Mac OS X 10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published JavaScriptCore documentation.
 */
#ifndef JSBase_h
#define JSBase_h

#ifndef __cplusplus
#include <stdbool.h>
#endif
#include <AvailabilityMacros.h>

/* The JavaScript types. */
typedef const struct OpaqueJSContext *JSContextRef;
typedef struct OpaqueJSContext *JSGlobalContextRef;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef const struct OpaqueJSContextGroup *JSContextGroupRef;
#endif
typedef struct OpaqueJSString *JSStringRef;
typedef struct OpaqueJSClass *JSClassRef;
typedef struct OpaqueJSPropertyNameArray *JSPropertyNameArrayRef;
typedef struct OpaqueJSPropertyNameAccumulator *JSPropertyNameAccumulatorRef;
typedef const struct OpaqueJSValue *JSValueRef;
typedef struct OpaqueJSValue *JSObjectRef;

#define JS_EXPORT __attribute__((visibility("default")))

#ifdef __cplusplus
extern "C" {
#endif

/* Evaluate script and return its result, or NULL with *exception set. */
JS_EXPORT JSValueRef JSEvaluateScript(JSContextRef ctx, JSStringRef script, JSObjectRef thisObject,
    JSStringRef sourceURL, int startingLineNumber, JSValueRef *exception);
/* Return true when script has no syntax error. */
JS_EXPORT bool JSCheckScriptSyntax(JSContextRef ctx, JSStringRef script, JSStringRef sourceURL,
    int startingLineNumber, JSValueRef *exception);
/* Collect the JavaScript values that nothing uses. */
JS_EXPORT void JSGarbageCollect(JSContextRef ctx);

#ifdef __cplusplus
}
#endif

#endif /* JSBase_h */
