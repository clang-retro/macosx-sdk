/*
 * NSMethodSignature.h: the types of the arguments and of the return
 * value of a method.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Foundation documentation.
 */
#import <Foundation/NSObject.h>

/* The argument and return types of a method, as @encode strings. */
@interface NSMethodSignature : NSObject {
@private
	const char *_types;
	int _nargs;
	unsigned _sizeofParams;
	unsigned _returnValueLength;
	void *_parmInfoP;
	int *_fixup;
	void *_reserved;
}
+ (NSMethodSignature *)signatureWithObjCTypes:(const char *)types AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (unsigned)numberOfArguments;
- (const char *)getArgumentTypeAtIndex:(unsigned)index;
- (unsigned)frameLength;
- (BOOL)isOneway;
- (const char *)methodReturnType;
- (unsigned)methodReturnLength;
@end
