/*
 * runtime.h: the Objective-C 2.0 runtime functions of Mac OS X 10.5
 * (classes, methods, instance variables, properties and protocols).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Objective-C 2.0 Runtime Reference. The
 * structures of the runtime are the ones of objc-class.h, which are
 * the same for the 32-bit runtime of Mac OS X 10.5.
 */
#ifndef _OBJC_RUNTIME_H
#define _OBJC_RUNTIME_H

#import <AvailabilityMacros.h>
#import <objc/objc.h>
#import <objc/objc-class.h>

#include <stddef.h>
#include <stdint.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The description of a method (also in objc/Protocol.h). */
#ifndef _OBJC_METHOD_DESCRIPTION_DEFINED
#define _OBJC_METHOD_DESCRIPTION_DEFINED
struct objc_method_description {
	SEL name;
	char *types;
};
#endif

/* An Objective-C 2.0 declared property. */
typedef struct objc_property *objc_property_t;

/* Instances. */
OBJC_EXPORT id object_copy(id obj, size_t size);
OBJC_EXPORT id object_dispose(id obj);
OBJC_EXPORT Class object_getClass(id obj);
OBJC_EXPORT Class object_setClass(id obj, Class cls);
OBJC_EXPORT id object_getIvar(id obj, Ivar ivar);
OBJC_EXPORT void object_setIvar(id obj, Ivar ivar, id value);

/* Class lists and images. */
OBJC_EXPORT id objc_getFutureClass(const char *name);
OBJC_EXPORT void objc_setFutureClass(Class cls, const char *name);
OBJC_EXPORT Protocol *objc_getProtocol(const char *name);
OBJC_EXPORT Protocol **objc_copyProtocolList(unsigned int *outCount);
OBJC_EXPORT const char **objc_copyImageNames(unsigned int *outCount);
OBJC_EXPORT const char *class_getImageName(Class cls);
OBJC_EXPORT const char **objc_copyClassNamesForImage(const char *image,
                                                     unsigned int *outCount);

/* Classes. */
OBJC_EXPORT const char *class_getName(Class cls);
OBJC_EXPORT BOOL class_isMetaClass(Class cls);
OBJC_EXPORT Class class_getSuperclass(Class cls);
OBJC_EXPORT Class class_setSuperclass(Class cls, Class newSuper);
OBJC_EXPORT size_t class_getInstanceSize(Class cls);
OBJC_EXPORT Ivar class_getClassVariable(Class cls, const char *name);
OBJC_EXPORT Ivar *class_copyIvarList(Class cls, unsigned int *outCount);
OBJC_EXPORT IMP class_getMethodImplementation(Class cls, SEL name);
OBJC_EXPORT IMP class_getMethodImplementation_stret(Class cls, SEL name);
OBJC_EXPORT BOOL class_respondsToSelector(Class cls, SEL sel);
OBJC_EXPORT Method *class_copyMethodList(Class cls, unsigned int *outCount);
OBJC_EXPORT BOOL class_conformsToProtocol(Class cls, Protocol *protocol);
OBJC_EXPORT Protocol **class_copyProtocolList(Class cls, unsigned int *outCount);
OBJC_EXPORT objc_property_t class_getProperty(Class cls, const char *name);
OBJC_EXPORT objc_property_t *class_copyPropertyList(Class cls, unsigned int *outCount);
OBJC_EXPORT const char *class_getIvarLayout(Class cls);
OBJC_EXPORT const char *class_getWeakIvarLayout(Class cls);

/* Making classes at run time. */
OBJC_EXPORT Class objc_allocateClassPair(Class superclass, const char *name,
                                         size_t extraBytes);
OBJC_EXPORT void objc_registerClassPair(Class cls);
OBJC_EXPORT Class objc_duplicateClass(Class original, const char *name,
                                      size_t extraBytes);
OBJC_EXPORT void objc_disposeClassPair(Class cls);
OBJC_EXPORT BOOL class_addMethod(Class cls, SEL name, IMP imp, const char *types);
OBJC_EXPORT IMP class_replaceMethod(Class cls, SEL name, IMP imp, const char *types);
OBJC_EXPORT BOOL class_addIvar(Class cls, const char *name, size_t size,
                               uint8_t alignment, const char *types);
OBJC_EXPORT BOOL class_addProtocol(Class cls, Protocol *protocol);
OBJC_EXPORT void class_setIvarLayout(Class cls, const char *layout);
OBJC_EXPORT void class_setWeakIvarLayout(Class cls, const char *layout);

/* Methods. */
OBJC_EXPORT SEL method_getName(Method m);
OBJC_EXPORT IMP method_getImplementation(Method m);
OBJC_EXPORT const char *method_getTypeEncoding(Method m);
OBJC_EXPORT char *method_copyReturnType(Method m);
OBJC_EXPORT char *method_copyArgumentType(Method m, unsigned int index);
OBJC_EXPORT void method_getReturnType(Method m, char *dst, size_t dst_len);
OBJC_EXPORT void method_getArgumentType(Method m, unsigned int index,
                                        char *dst, size_t dst_len);
OBJC_EXPORT struct objc_method_description *method_getDescription(Method m);
OBJC_EXPORT IMP method_setImplementation(Method m, IMP imp);
OBJC_EXPORT void method_exchangeImplementations(Method m1, Method m2);

/* Instance variables. */
OBJC_EXPORT const char *ivar_getName(Ivar v);
OBJC_EXPORT const char *ivar_getTypeEncoding(Ivar v);
OBJC_EXPORT ptrdiff_t ivar_getOffset(Ivar v);

/* Properties. */
OBJC_EXPORT const char *property_getName(objc_property_t property);
OBJC_EXPORT const char *property_getAttributes(objc_property_t property);

/* Protocols. */
OBJC_EXPORT BOOL protocol_conformsToProtocol(Protocol *proto, Protocol *other);
OBJC_EXPORT BOOL protocol_isEqual(Protocol *proto, Protocol *other);
OBJC_EXPORT const char *protocol_getName(Protocol *p);
OBJC_EXPORT struct objc_method_description protocol_getMethodDescription(
    Protocol *p, SEL aSel, BOOL isRequiredMethod, BOOL isInstanceMethod);
OBJC_EXPORT struct objc_method_description *protocol_copyMethodDescriptionList(
    Protocol *p, BOOL isRequiredMethod, BOOL isInstanceMethod,
    unsigned int *outCount);
OBJC_EXPORT objc_property_t protocol_getProperty(Protocol *proto, const char *name,
    BOOL isRequiredProperty, BOOL isInstanceProperty);
OBJC_EXPORT objc_property_t *protocol_copyPropertyList(Protocol *proto,
                                                       unsigned int *outCount);
OBJC_EXPORT Protocol **protocol_copyProtocolList(Protocol *proto,
                                                 unsigned int *outCount);

/* Selectors. */
OBJC_EXPORT BOOL sel_isEqual(SEL lhs, SEL rhs);

/* Fast enumeration and forwarding. */
OBJC_EXPORT void objc_enumerationMutation(id obj);
OBJC_EXPORT void objc_setEnumerationMutationHandler(void (*handler)(id));
OBJC_EXPORT void objc_setForwardHandler(void *fwd, void *fwd_stret);

/* Functions of Mac OS X 10.4 and earlier that this header also declares. */
OBJC_EXPORT id object_copyFromZone(id anObject, size_t nBytes, void *z);
OBJC_EXPORT id object_realloc(id anObject, size_t nBytes);
OBJC_EXPORT id object_reallocFromZone(id anObject, size_t nBytes, void *z);
OBJC_EXPORT IMP class_lookupMethod(Class cls, SEL sel);
OBJC_EXPORT BOOL class_respondsToMethod(Class cls, SEL sel);

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _OBJC_RUNTIME_H */
