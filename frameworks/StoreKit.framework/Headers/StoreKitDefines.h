/*
 * StoreKitDefines.h: the export macros of Store Kit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Store Kit documentation.
 */
#ifndef STOREKITDEFINES_H
#define STOREKITDEFINES_H

#import <Foundation/NSObjCRuntime.h>

/* Declare a variable or a function of Store Kit (Mac OS X 10.7 and later). */
#ifdef __cplusplus
#define SK_EXTERN extern "C" __attribute__((visibility ("default"))) NS_AVAILABLE(10_7, NA)
#else
#define SK_EXTERN extern __attribute__((visibility ("default"))) NS_AVAILABLE(10_7, NA)
#endif

/* Declare a class of Store Kit (Mac OS X 10.7 and later). */
#define SK_EXTERN_CLASS __attribute__((visibility("default"))) NS_CLASS_AVAILABLE(10_7, NA)

#endif /* STOREKITDEFINES_H */
