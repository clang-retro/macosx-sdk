/*
 * JSContextRef.h: the global execution contexts of JavaScriptCore
 * (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published JavaScriptCore documentation.
 */
#ifndef JSContextRef_h
#define JSContextRef_h

#include <JavaScriptCore/JSObjectRef.h>
#include <JavaScriptCore/JSValueRef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Make a global context. globalObjectClass can be NULL. */
JS_EXPORT JSGlobalContextRef JSGlobalContextCreate(JSClassRef globalObjectClass);
JS_EXPORT JSGlobalContextRef JSGlobalContextRetain(JSGlobalContextRef ctx);
JS_EXPORT void JSGlobalContextRelease(JSGlobalContextRef ctx);
/* Return the global object of the context. */
JS_EXPORT JSObjectRef JSContextGetGlobalObject(JSContextRef ctx);

#ifdef __cplusplus
}
#endif

#endif /* JSContextRef_h */
