/*
 * NSObjCRuntime.h: base types and macros of Foundation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Foundation documentation.
 */
#ifndef _FOUNDATION_NSOBJCRUNTIME_H
#define _FOUNDATION_NSOBJCRUNTIME_H

#include <AvailabilityMacros.h>
#include <TargetConditionals.h>
#include <stdarg.h>
#include <stdint.h>
#include <limits.h>
#include <objc/objc.h>

#if defined(__cplusplus)
#define FOUNDATION_EXPORT extern "C"
#define FOUNDATION_IMPORT extern "C"
#else
#define FOUNDATION_EXPORT extern
#define FOUNDATION_IMPORT extern
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if defined(__cplusplus)
#define FOUNDATION_EXTERN extern "C"
#else
#define FOUNDATION_EXTERN extern
#endif
#endif
#define FOUNDATION_STATIC_INLINE static __inline__
#define FOUNDATION_EXTERN_INLINE extern __inline__
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#define NS_INLINE static __inline__ __attribute__((always_inline))
#endif

#ifndef NS_REQUIRES_NIL_TERMINATION
#define NS_REQUIRES_NIL_TERMINATION __attribute__((sentinel))
#endif
#ifndef NS_FORMAT_FUNCTION
#define NS_FORMAT_FUNCTION(F, A)
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* A function or method that returns a format string from its argument A. */
#ifndef NS_FORMAT_ARGUMENT
#define NS_FORMAT_ARGUMENT(A) __attribute__ ((format_arg(A)))
#endif

/* A function or method that returns an object that the caller owns. */
#ifndef NS_RETURNS_RETAINED
#define NS_RETURNS_RETAINED __attribute__((ns_returns_retained))
#endif

/* Properties that are nonatomic only on iPhone OS. */
#define NS_NONATOMIC_IPHONEONLY

/* Blocks are available when the compiler supports them (-fblocks). */
#if defined(__BLOCKS__) && !defined(NS_BLOCKS_AVAILABLE)
#define NS_BLOCKS_AVAILABLE 1
#endif
#endif

/* The availability macros of Mac OS X 10.7 and later: NS_AVAILABLE(10_7, NA)
 * marks a function that came with Mac OS X 10.7 and that iOS does not have.
 * Availability.h came with 10.5, thus only a 10.7 sysroot includes it. */
#if defined(MAC_OS_X_VERSION_10_7)
#include <Availability.h>
#endif
#if defined(__MAC_10_7) && !defined(NS_AVAILABLE)
#define NS_AVAILABLE(_mac, _ios) __OSX_AVAILABLE_STARTING(__MAC_##_mac, __IPHONE_##_ios)
#define NS_CLASS_AVAILABLE(_mac, _ios) __attribute__((visibility("default"))) NS_AVAILABLE(_mac, _ios)
#endif

/* NSInteger and NSUInteger came with 10.5. On 32-bit Mac OS X they are
 * the int and unsigned int of the older interfaces. */
typedef int NSInteger;
typedef unsigned int NSUInteger;
#define NSINTEGER_DEFINED 1
#define NSIntegerMax INT_MAX
#define NSIntegerMin INT_MIN
#define NSUIntegerMax UINT_MAX

/* The result of a comparison. */
typedef enum _NSComparisonResult {
	NSOrderedAscending = -1,
	NSOrderedSame,
	NSOrderedDescending
} NSComparisonResult;

enum { NSNotFound = NSIntegerMax };

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
/* A block that compares two objects. */
typedef NSComparisonResult (^NSComparator)(id obj1, id obj2);
#endif

/* Options for the methods that enumerate the objects of a collection with a block. */
enum {
	NSEnumerationConcurrent = (1UL << 0),
	NSEnumerationReverse = (1UL << 1)
};
typedef NSUInteger NSEnumerationOptions;

/* Options for the methods that sort with a block. */
enum {
	NSSortConcurrent = (1UL << 0),
	NSSortStable = (1UL << 4)
};
typedef NSUInteger NSSortOptions;
#endif

@class NSString, Protocol;

/* The version number of Foundation. */
FOUNDATION_EXPORT double NSFoundationVersionNumber;

#define NSFoundationVersionNumber10_0 397.40
#define NSFoundationVersionNumber10_1 425.00
#define NSFoundationVersionNumber10_1_1 425.00
#define NSFoundationVersionNumber10_1_2 425.00
#define NSFoundationVersionNumber10_1_3 425.00
#define NSFoundationVersionNumber10_1_4 425.00
#define NSFoundationVersionNumber10_2 462.00
#define NSFoundationVersionNumber10_2_1 462.00
#define NSFoundationVersionNumber10_2_2 462.00
#define NSFoundationVersionNumber10_2_3 462.00
#define NSFoundationVersionNumber10_2_4 462.00
#define NSFoundationVersionNumber10_2_5 462.00
#define NSFoundationVersionNumber10_2_6 462.00
#define NSFoundationVersionNumber10_2_7 462.70
#define NSFoundationVersionNumber10_2_8 462.70
#define NSFoundationVersionNumber10_3 500.00
#define NSFoundationVersionNumber10_3_1 500.00
#define NSFoundationVersionNumber10_3_2 500.30
#define NSFoundationVersionNumber10_3_3 500.54
#define NSFoundationVersionNumber10_3_4 500.56
#define NSFoundationVersionNumber10_3_5 500.56
#define NSFoundationVersionNumber10_3_6 500.56
#define NSFoundationVersionNumber10_3_7 500.56
#define NSFoundationVersionNumber10_3_8 500.56
#define NSFoundationVersionNumber10_3_9 500.58
#define NSFoundationVersionNumber10_4 567.00
#define NSFoundationVersionNumber10_4_1 567.00
#define NSFoundationVersionNumber10_4_2 567.12
#define NSFoundationVersionNumber10_4_3 567.21
#define NSFoundationVersionNumber10_4_4_Intel 567.23
#define NSFoundationVersionNumber10_4_4_PowerPC 567.21
#define NSFoundationVersionNumber10_4_5 567.25
#define NSFoundationVersionNumber10_4_6 567.26
#define NSFoundationVersionNumber10_4_7 567.27
#define NSFoundationVersionNumber10_4_8 567.28
#define NSFoundationVersionNumber10_4_9 567.29
#define NSFoundationVersionNumber10_4_10 567.29
#define NSFoundationVersionNumber10_4_11 567.36
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#define NSFoundationVersionNumber10_5 677.00
#define NSFoundationVersionNumber10_5_1 677.10
#define NSFoundationVersionNumber10_5_2 677.15
#define NSFoundationVersionNumber10_5_3 677.19
#define NSFoundationVersionNumber10_5_4 677.19
#define NSFoundationVersionNumber10_5_5 677.21
#define NSFoundationVersionNumber10_5_6 677.22
#endif

FOUNDATION_EXPORT NSString *NSStringFromSelector(SEL aSelector);
FOUNDATION_EXPORT SEL NSSelectorFromString(NSString *aSelectorName);
FOUNDATION_EXPORT NSString *NSStringFromClass(Class aClass);
FOUNDATION_EXPORT Class NSClassFromString(NSString *aClassName);
FOUNDATION_EXPORT NSString *NSStringFromProtocol(Protocol *proto) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
FOUNDATION_EXPORT Protocol *NSProtocolFromString(NSString *namestr) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
FOUNDATION_EXPORT const char *NSGetSizeAndAlignment(const char *typePtr, unsigned int *sizep, unsigned int *alignp);

FOUNDATION_EXPORT void NSLog(NSString *format, ...);
FOUNDATION_EXPORT void NSLogv(NSString *format, va_list args);

#if !defined(YES)
#define YES (BOOL)1
#endif
#if !defined(NO)
#define NO (BOOL)0
#endif

#if !defined(MIN)
#define MIN(A, B) ({ __typeof__(A) __a = (A); __typeof__(B) __b = (B); __a < __b ? __a : __b; })
#endif
#if !defined(MAX)
#define MAX(A, B) ({ __typeof__(A) __a = (A); __typeof__(B) __b = (B); __a < __b ? __b : __a; })
#endif
#if !defined(ABS)
#define ABS(A) ({ __typeof__(A) __a = (A); __a < 0 ? -__a : __a; })
#endif

#endif
