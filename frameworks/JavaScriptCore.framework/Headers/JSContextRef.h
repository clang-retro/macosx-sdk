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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Make a context group. The contexts of a group can share their JavaScript objects. */
JS_EXPORT JSContextGroupRef JSContextGroupCreate() AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Add 1 to the reference count of the group. */
JS_EXPORT JSContextGroupRef JSContextGroupRetain(JSContextGroupRef group) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Subtract 1 from the reference count of the group. */
JS_EXPORT void JSContextGroupRelease(JSContextGroupRef group) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Make a global context in the group. globalObjectClass can be NULL. */
JS_EXPORT JSGlobalContextRef JSGlobalContextCreateInGroup(JSContextGroupRef group, JSClassRef globalObjectClass) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Return the group of the context. */
JS_EXPORT JSContextGroupRef JSContextGetGroup(JSContextRef ctx) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* JSContextRef_h */
