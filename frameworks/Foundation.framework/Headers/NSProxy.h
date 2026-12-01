/*
 * NSProxy.h: the root class of the objects that stand in for other
 * objects.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSMethodSignature, NSInvocation;

/* A root class: a stand-in that forwards messages to another object. */
@interface NSProxy <NSObject> {
	Class isa;
}
+ (id)alloc;
+ (id)allocWithZone:(NSZone *)zone;
+ (Class)class;
- (void)forwardInvocation:(NSInvocation *)invocation;
- (NSMethodSignature *)methodSignatureForSelector:(SEL)sel;
- (void)dealloc;
- (void)finalize AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)description;
+ (BOOL)respondsToSelector:(SEL)aSelector;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (BOOL)allowsWeakReference UNAVAILABLE_ATTRIBUTE;
- (BOOL)retainWeakReference UNAVAILABLE_ATTRIBUTE;
#endif
@end
