/*
 * JSObjectRef.h: the JavaScript objects and classes of JavaScriptCore
 * (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published JavaScriptCore documentation.
 */
#ifndef JSObjectRef_h
#define JSObjectRef_h

#include <JavaScriptCore/JSBase.h>
#include <JavaScriptCore/JSValueRef.h>
#include <stddef.h>

/* The attributes of a property. */
enum {
	kJSPropertyAttributeNone = 0,
	kJSPropertyAttributeReadOnly = 1 << 1,
	kJSPropertyAttributeDontEnum = 1 << 2,
	kJSPropertyAttributeDontDelete = 1 << 3
};
typedef unsigned JSPropertyAttributes;

/* The attributes of a class. */
enum {
	kJSClassAttributeNone = 0,
	kJSClassAttributeNoAutomaticPrototype = 1 << 1
};
typedef unsigned JSClassAttributes;

/* The callbacks of a class. */
typedef void (*JSObjectInitializeCallback)(JSContextRef ctx, JSObjectRef object);
typedef void (*JSObjectFinalizeCallback)(JSObjectRef object);
typedef bool (*JSObjectHasPropertyCallback)(JSContextRef ctx, JSObjectRef object, JSStringRef propertyName);
typedef JSValueRef (*JSObjectGetPropertyCallback)(JSContextRef ctx, JSObjectRef object,
    JSStringRef propertyName, JSValueRef *exception);
typedef bool (*JSObjectSetPropertyCallback)(JSContextRef ctx, JSObjectRef object,
    JSStringRef propertyName, JSValueRef value, JSValueRef *exception);
typedef bool (*JSObjectDeletePropertyCallback)(JSContextRef ctx, JSObjectRef object,
    JSStringRef propertyName, JSValueRef *exception);
typedef void (*JSObjectGetPropertyNamesCallback)(JSContextRef ctx, JSObjectRef object,
    JSPropertyNameAccumulatorRef propertyNames);
typedef JSValueRef (*JSObjectCallAsFunctionCallback)(JSContextRef ctx, JSObjectRef function,
    JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef *exception);
typedef JSObjectRef (*JSObjectCallAsConstructorCallback)(JSContextRef ctx, JSObjectRef constructor,
    size_t argumentCount, const JSValueRef arguments[], JSValueRef *exception);
typedef bool (*JSObjectHasInstanceCallback)(JSContextRef ctx, JSObjectRef constructor,
    JSValueRef possibleInstance, JSValueRef *exception);
typedef JSValueRef (*JSObjectConvertToTypeCallback)(JSContextRef ctx, JSObjectRef object,
    JSType type, JSValueRef *exception);

/* A property that the class gives with get and set callbacks. */
typedef struct {
	const char *const name;
	JSObjectGetPropertyCallback getProperty;
	JSObjectSetPropertyCallback setProperty;
	JSPropertyAttributes attributes;
} JSStaticValue;

/* A function property that the class gives. */
typedef struct {
	const char *const name;
	JSObjectCallAsFunctionCallback callAsFunction;
	JSPropertyAttributes attributes;
} JSStaticFunction;

/* The definition of a class. The version is 0. */
typedef struct {
	int version;
	JSClassAttributes attributes;
	const char *className;
	JSClassRef parentClass;
	const JSStaticValue *staticValues;
	const JSStaticFunction *staticFunctions;
	JSObjectInitializeCallback initialize;
	JSObjectFinalizeCallback finalize;
	JSObjectHasPropertyCallback hasProperty;
	JSObjectGetPropertyCallback getProperty;
	JSObjectSetPropertyCallback setProperty;
	JSObjectDeletePropertyCallback deleteProperty;
	JSObjectGetPropertyNamesCallback getPropertyNames;
	JSObjectCallAsFunctionCallback callAsFunction;
	JSObjectCallAsConstructorCallback callAsConstructor;
	JSObjectHasInstanceCallback hasInstance;
	JSObjectConvertToTypeCallback convertToType;
} JSClassDefinition;

#ifdef __cplusplus
extern "C" {
#endif

/* A class definition with all fields zero. */
JS_EXPORT extern const JSClassDefinition kJSClassDefinitionEmpty;

JS_EXPORT JSClassRef JSClassCreate(const JSClassDefinition *definition);
JS_EXPORT JSClassRef JSClassRetain(JSClassRef jsClass);
JS_EXPORT void JSClassRelease(JSClassRef jsClass);

JS_EXPORT JSObjectRef JSObjectMake(JSContextRef ctx, JSClassRef jsClass, void *data);
JS_EXPORT JSObjectRef JSObjectMakeFunctionWithCallback(JSContextRef ctx, JSStringRef name,
    JSObjectCallAsFunctionCallback callAsFunction);
JS_EXPORT JSObjectRef JSObjectMakeConstructor(JSContextRef ctx, JSClassRef jsClass,
    JSObjectCallAsConstructorCallback callAsConstructor);
JS_EXPORT JSObjectRef JSObjectMakeFunction(JSContextRef ctx, JSStringRef name, unsigned parameterCount,
    const JSStringRef parameterNames[], JSStringRef body, JSStringRef sourceURL,
    int startingLineNumber, JSValueRef *exception);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Make an Array, a Date, an Error or a RegExp object, as the constructor does with the arguments. */
JS_EXPORT JSObjectRef JSObjectMakeArray(JSContextRef ctx, size_t argumentCount, const JSValueRef arguments[], JSValueRef *exception) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
JS_EXPORT JSObjectRef JSObjectMakeDate(JSContextRef ctx, size_t argumentCount, const JSValueRef arguments[], JSValueRef *exception) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
JS_EXPORT JSObjectRef JSObjectMakeError(JSContextRef ctx, size_t argumentCount, const JSValueRef arguments[], JSValueRef *exception) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
JS_EXPORT JSObjectRef JSObjectMakeRegExp(JSContextRef ctx, size_t argumentCount, const JSValueRef arguments[], JSValueRef *exception) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

JS_EXPORT JSValueRef JSObjectGetPrototype(JSContextRef ctx, JSObjectRef object);
JS_EXPORT void JSObjectSetPrototype(JSContextRef ctx, JSObjectRef object, JSValueRef value);
JS_EXPORT bool JSObjectHasProperty(JSContextRef ctx, JSObjectRef object, JSStringRef propertyName);
JS_EXPORT JSValueRef JSObjectGetProperty(JSContextRef ctx, JSObjectRef object, JSStringRef propertyName,
    JSValueRef *exception);
JS_EXPORT void JSObjectSetProperty(JSContextRef ctx, JSObjectRef object, JSStringRef propertyName,
    JSValueRef value, JSPropertyAttributes attributes, JSValueRef *exception);
JS_EXPORT bool JSObjectDeleteProperty(JSContextRef ctx, JSObjectRef object, JSStringRef propertyName,
    JSValueRef *exception);
JS_EXPORT JSValueRef JSObjectGetPropertyAtIndex(JSContextRef ctx, JSObjectRef object,
    unsigned propertyIndex, JSValueRef *exception);
JS_EXPORT void JSObjectSetPropertyAtIndex(JSContextRef ctx, JSObjectRef object, unsigned propertyIndex,
    JSValueRef value, JSValueRef *exception);

/* The private data of an object of a class with callbacks. */
JS_EXPORT void *JSObjectGetPrivate(JSObjectRef object);
JS_EXPORT bool JSObjectSetPrivate(JSObjectRef object, void *data);

JS_EXPORT bool JSObjectIsFunction(JSContextRef ctx, JSObjectRef object);
JS_EXPORT JSValueRef JSObjectCallAsFunction(JSContextRef ctx, JSObjectRef object, JSObjectRef thisObject,
    size_t argumentCount, const JSValueRef arguments[], JSValueRef *exception);
JS_EXPORT bool JSObjectIsConstructor(JSContextRef ctx, JSObjectRef object);
JS_EXPORT JSObjectRef JSObjectCallAsConstructor(JSContextRef ctx, JSObjectRef object,
    size_t argumentCount, const JSValueRef arguments[], JSValueRef *exception);

/* The names of the enumerable properties of an object. */
JS_EXPORT JSPropertyNameArrayRef JSObjectCopyPropertyNames(JSContextRef ctx, JSObjectRef object);
JS_EXPORT JSPropertyNameArrayRef JSPropertyNameArrayRetain(JSPropertyNameArrayRef array);
JS_EXPORT void JSPropertyNameArrayRelease(JSPropertyNameArrayRef array);
JS_EXPORT size_t JSPropertyNameArrayGetCount(JSPropertyNameArrayRef array);
JS_EXPORT JSStringRef JSPropertyNameArrayGetNameAtIndex(JSPropertyNameArrayRef array, size_t index);
JS_EXPORT void JSPropertyNameAccumulatorAddName(JSPropertyNameAccumulatorRef accumulator,
    JSStringRef propertyName);

#ifdef __cplusplus
}
#endif

#endif /* JSObjectRef_h */
