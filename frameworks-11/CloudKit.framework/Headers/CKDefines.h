/*
 * CKDefines.h: the linkage macro of CloudKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef CKDefines_h
#define CKDefines_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define CK_EXTERN extern "C"
#else
#define CK_EXTERN extern
#endif

#endif
