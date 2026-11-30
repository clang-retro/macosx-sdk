/*
 * message.h: the messaging functions of the Objective-C runtime and the
 * method_invoke functions of Mac OS X 10.5.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Objective-C 2.0 Runtime Reference. The
 * objc_msgSend functions themselves are in objc-runtime.h.
 */
#ifndef __OBJC_MESSAGE_H__
#define __OBJC_MESSAGE_H__

#import <AvailabilityMacros.h>
#import <objc/objc.h>
#import <objc/objc-runtime.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* Call the implementation of method M on RECEIVER. */
OBJC_EXPORT id method_invoke(id receiver, Method m, ...);
OBJC_EXPORT void method_invoke_stret(id receiver, Method m, ...);

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* __OBJC_MESSAGE_H__ */
