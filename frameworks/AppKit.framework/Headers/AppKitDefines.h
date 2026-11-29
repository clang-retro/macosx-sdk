/*
 * AppKitDefines.h: the export macros of AppKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef _APPKITDEFINES_H
#define _APPKITDEFINES_H

#ifdef __cplusplus
#define APPKIT_EXTERN extern "C"
#define APPKIT_PRIVATE_EXTERN __private_extern__
#else
#define APPKIT_EXTERN extern
#define APPKIT_PRIVATE_EXTERN __private_extern__
#endif

/*
 * About the instance variables in these headers: on Mac OS X 10.0 to
 * 10.5 for 32-bit processors, the compiler puts the instance variables
 * of a subclass after those of its superclass, at offsets that it
 * computes from the superclass in the header. So each class that a
 * program can subclass has the instance size of Mac OS X 10.4 here, as
 * reserved words. The program must not use them.
 */

#endif
