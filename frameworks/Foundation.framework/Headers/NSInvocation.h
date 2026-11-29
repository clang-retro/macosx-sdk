/*
 * NSInvocation.h: a message as an object, which can be sent later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSMethodSignature;

/* A message: its target, its selector, its arguments and its return
 * value. Argument 0 is the target and argument 1 is the selector. */
@interface NSInvocation : NSObject <NSCoding> {
@private
	void *_frame;
	void *_retdata;
	id _signature;
	id _container;
	unsigned char _retainedArgs;
	unsigned char _reserved[15];
}
+ (NSInvocation *)invocationWithMethodSignature:(NSMethodSignature *)sig;
- (NSMethodSignature *)methodSignature;
- (void)retainArguments;
- (BOOL)argumentsRetained;
- (id)target;
- (void)setTarget:(id)target;
- (SEL)selector;
- (void)setSelector:(SEL)selector;
- (void)getReturnValue:(void *)retLoc;
- (void)setReturnValue:(void *)retLoc;
- (void)getArgument:(void *)argumentLocation atIndex:(int)idx;
- (void)setArgument:(void *)argumentLocation atIndex:(int)idx;
- (void)invoke;
- (void)invokeWithTarget:(id)target;
@end
