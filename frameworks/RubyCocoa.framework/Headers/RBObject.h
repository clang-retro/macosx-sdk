/*
 * RBObject.h: an Objective-C proxy of a Ruby object (Mac OS X 10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published RubyCocoa documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The proxy. RBOBJ is a Ruby VALUE. Do not make a subclass of it on i386
   or ppc. */
@interface RBObject : NSProxy {
	void *_retro_RBObject_reserved[3];
}
+ (id)RBObjectWithRubyScriptCString:(const char *)cstr;
+ (id)RBObjectWithRubyScriptString:(NSString *)str;
- (id)initWithRubyObject:(unsigned long)rbobj;
- (id)initWithRubyScriptCString:(const char *)cstr;
- (id)initWithRubyScriptString:(NSString *)str;
- (unsigned long)__rbobj__;
- (BOOL)isKindOfClass:(Class)klass;
- (BOOL)isRBObject;
@end
#endif
