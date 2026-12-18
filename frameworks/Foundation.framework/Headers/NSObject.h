/*
 * NSObject.h: the root class NSObject, the NSObject protocol and the
 * copying and coding protocols.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObjCRuntime.h>
#import <Foundation/NSZone.h>

@class NSInvocation, NSMethodSignature, NSCoder, NSString, NSEnumerator, Protocol;

/* From 10.9, the Objective-C runtime declares the NSObject protocol
   and the root class (objc/NSObject.h of objc4), and Foundation uses
   them. A sysroot without objc/NSObject.h uses the declarations below. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090 && defined(__has_include)
#if __has_include(<objc/NSObject.h>)
#define __NS_ROOT_CLASS_FROM_OBJC 1
#endif
#endif

#ifdef __NS_ROOT_CLASS_FROM_OBJC
#import <objc/NSObject.h>
#else
/* The methods that every object answers. */
@protocol NSObject
- (BOOL)isEqual:(id)object;
- (unsigned)hash;
- (Class)superclass;
- (Class)class;
- (id)self;
- (NSZone *)zone;
- (id)performSelector:(SEL)aSelector;
- (id)performSelector:(SEL)aSelector withObject:(id)object;
- (id)performSelector:(SEL)aSelector withObject:(id)object1 withObject:(id)object2;
- (BOOL)isProxy;
- (BOOL)isKindOfClass:(Class)aClass;
- (BOOL)isMemberOfClass:(Class)aClass;
- (BOOL)conformsToProtocol:(Protocol *)aProtocol;
- (BOOL)respondsToSelector:(SEL)aSelector;
- (id)retain;
- (oneway void)release;
- (id)autorelease;
- (unsigned)retainCount;
- (NSString *)description;
@end
#endif /* __NS_ROOT_CLASS_FROM_OBJC */

@protocol NSCopying
- (id)copyWithZone:(NSZone *)zone;
@end

@protocol NSMutableCopying
- (id)mutableCopyWithZone:(NSZone *)zone;
@end

@protocol NSCoding
- (void)encodeWithCoder:(NSCoder *)aCoder;
- (id)initWithCoder:(NSCoder *)aDecoder;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* A class that decodes its objects only with the classes it expects
   (10.8 and later). */
@protocol NSSecureCoding <NSCoding>
@required
+ (BOOL)supportsSecureCoding;
@end
#endif

#ifndef __NS_ROOT_CLASS_FROM_OBJC
/* The root class of most classes. Its only instance variable is isa. */
@interface NSObject <NSObject> {
	Class isa;
}
+ (void)load;
+ (void)initialize;
- (id)init;
+ (id)new;
+ (id)allocWithZone:(NSZone *)zone;
+ (id)alloc;
- (void)dealloc;
- (id)copy;
- (id)mutableCopy;
+ (id)copyWithZone:(NSZone *)zone;
+ (id)mutableCopyWithZone:(NSZone *)zone;
+ (Class)superclass;
+ (Class)class;
+ (BOOL)instancesRespondToSelector:(SEL)aSelector;
+ (BOOL)conformsToProtocol:(Protocol *)protocol;
- (IMP)methodForSelector:(SEL)aSelector;
+ (IMP)instanceMethodForSelector:(SEL)aSelector;
- (void)doesNotRecognizeSelector:(SEL)aSelector;
- (void)forwardInvocation:(NSInvocation *)anInvocation;
- (NSMethodSignature *)methodSignatureForSelector:(SEL)aSelector;
+ (NSMethodSignature *)instanceMethodSignatureForSelector:(SEL)aSelector;
+ (NSString *)description;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (BOOL)isSubclassOfClass:(Class)aClass;
+ (BOOL)resolveClassMethod:(SEL)sel;
+ (BOOL)resolveInstanceMethod:(SEL)sel;
- (void)finalize;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (BOOL)allowsWeakReference UNAVAILABLE_ATTRIBUTE;
- (BOOL)retainWeakReference UNAVAILABLE_ATTRIBUTE;
#endif
@end
#endif /* __NS_ROOT_CLASS_FROM_OBJC */

/* The methods that the archivers call. */
@interface NSObject (NSCoderMethods)
+ (int)version;
+ (void)setVersion:(int)aVersion;
- (Class)classForCoder;
- (id)replacementObjectForCoder:(NSCoder *)aCoder;
- (id)awakeAfterUsingCoder:(NSCoder *)aDecoder;
@end

/* The deprecated methods of NSObject. */
@interface NSObject (NSDeprecatedMethods)
+ (void)poseAsClass:(Class)aClass;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* An object whose content the system can discard when memory is low.
 * A client calls beginContentAccess before it uses the content, and
 * endContentAccess after. */
@protocol NSDiscardableContent
@required
- (BOOL)beginContentAccess;
- (void)endContentAccess;
- (void)discardContentIfPossible;
- (BOOL)isContentDiscarded;
@end

@interface NSObject (NSDiscardableContentProxy)
- (id)autoContentAccessingProxy;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (id)forwardingTargetForSelector:(SEL)selector;
#endif
@end
#endif

FOUNDATION_EXPORT id NSAllocateObject(Class aClass, unsigned extraBytes, NSZone *zone);
FOUNDATION_EXPORT void NSDeallocateObject(id object);
FOUNDATION_EXPORT id NSCopyObject(id object, unsigned extraBytes, NSZone *zone);
FOUNDATION_EXPORT BOOL NSShouldRetainWithZone(id anObject, NSZone *requestedZone);
FOUNDATION_EXPORT void NSIncrementExtraRefCount(id object);
FOUNDATION_EXPORT BOOL NSDecrementExtraRefCountWasZero(id object);
FOUNDATION_EXPORT unsigned NSExtraRefCount(id object);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#include <CoreFoundation/CFBase.h>

/* NSMakeCollectable: give a Core Foundation object to the garbage
   collector and return it as an Objective-C object (10.5 and later).
   It returns nil for NULL. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
NS_INLINE NS_RETURNS_RETAINED id NSMakeCollectable(CFTypeRef __attribute__((cf_consumed)) cf)
#else
static __inline__ __attribute__((always_inline)) id NSMakeCollectable(CFTypeRef cf)
#endif
{
	return cf ? (id)CFMakeCollectable(cf) : nil;
}
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#include <CoreFoundation/CFBase.h>

/* Move an Objective-C object to Core Foundation: the result is a
 * CFTypeRef that the caller must release with CFRelease. */
NS_INLINE CFTypeRef CFBridgingRetain(id X) {
#if __has_feature(objc_arc)
	return (__bridge_retained CFTypeRef)X;
#else
	return X ? CFRetain((CFTypeRef)X) : NULL;
#endif
}

/* Move a Core Foundation object that the caller owns to Objective-C:
 * the result is an autoreleased object. */
NS_INLINE id CFBridgingRelease(CFTypeRef X) {
#if __has_feature(objc_arc)
	return (__bridge_transfer id)X;
#else
	return [(id)CFMakeCollectable(X) autorelease];
#endif
}
#endif
