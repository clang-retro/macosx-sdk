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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* From 10.6, FOUNDATION_EXPORT and FOUNDATION_IMPORT are FOUNDATION_EXTERN. */
#if defined(__cplusplus)
#define FOUNDATION_EXTERN extern "C"
#else
#define FOUNDATION_EXTERN extern
#endif
#define FOUNDATION_EXPORT FOUNDATION_EXTERN
#define FOUNDATION_IMPORT FOUNDATION_EXTERN
#else
#if defined(__cplusplus)
#define FOUNDATION_EXPORT extern "C"
#define FOUNDATION_IMPORT extern "C"
#else
#define FOUNDATION_EXPORT extern
#define FOUNDATION_IMPORT extern
#endif
#endif
#define FOUNDATION_STATIC_INLINE static __inline__
#define FOUNDATION_EXTERN_INLINE extern __inline__
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#define NS_INLINE static __inline__ __attribute__((always_inline))
#endif

/* A method or function whose last argument must be nil. From 10.6 the
 * nil is the last of the variable arguments, also for a method. */
#ifndef NS_REQUIRES_NIL_TERMINATION
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#define NS_REQUIRES_NIL_TERMINATION __attribute__((sentinel(0,1)))
#else
#define NS_REQUIRES_NIL_TERMINATION __attribute__((sentinel))
#endif
#endif
/* A function or method whose argument F is an NSString format, with the
 * arguments from A. */
#ifndef NS_FORMAT_FUNCTION
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#define NS_FORMAT_FUNCTION(F,A) __attribute__((format(__NSString__, F, A)))
#else
#define NS_FORMAT_FUNCTION(F, A)
#endif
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

/* Properties that are nonatomic only on iPhone OS. From 10.7 the name
 * is NS_NONATOMIC_IOSONLY. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define NS_NONATOMIC_IPHONEONLY NS_NONATOMIC_IOSONLY
#else
#define NS_NONATOMIC_IPHONEONLY
#endif

/* Blocks are available when the compiler supports them (-fblocks). */
#if defined(__BLOCKS__) && !defined(NS_BLOCKS_AVAILABLE)
#define NS_BLOCKS_AVAILABLE 1
#endif
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* A method that returns a pointer into the memory of its object. */
#ifndef NS_RETURNS_INNER_POINTER
#define NS_RETURNS_INNER_POINTER __attribute__((objc_returns_inner_pointer))
#endif

/* A function or method that returns an object that the caller does not own. */
#ifndef NS_RETURNS_NOT_RETAINED
#define NS_RETURNS_NOT_RETAINED __attribute__((ns_returns_not_retained))
#endif

/* A class or a method that automatic reference counting cannot use. */
#ifndef NS_AUTOMATED_REFCOUNT_UNAVAILABLE
#define NS_AUTOMATED_REFCOUNT_UNAVAILABLE
#endif

/* A class that a weak reference cannot refer to. */
#ifndef NS_AUTOMATED_REFCOUNT_WEAK_UNAVAILABLE
#define NS_AUTOMATED_REFCOUNT_WEAK_UNAVAILABLE __attribute__((objc_arc_weak_reference_unavailable))
#endif

/* Properties that are nonatomic only on iOS. */
#define NS_NONATOMIC_IOSONLY

/* An interface that no release of Mac OS X deprecates. */
#define AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_NA AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_NA AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_NA AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_NA AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_NA AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_NA AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_NA AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_NA AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_NA_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_NA UNAVAILABLE_ATTRIBUTE

/* Availability of an interface on Mac OS X and on iOS. Mac OS X ignores
 * the iOS versions; NA is "not available". */
#define NS_AVAILABLE_MAC(_mac) AVAILABLE_MAC_OS_X_VERSION_##_mac##_AND_LATER
#define NS_AVAILABLE_IOS(_ios) UNAVAILABLE_ATTRIBUTE
#define NS_DEPRECATED(_macIntro,_macDep,_iosIntro,_iosDep) AVAILABLE_MAC_OS_X_VERSION_##_macIntro##_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_##_macDep
#define NS_DEPRECATED_MAC(_macIntro,_macDep) AVAILABLE_MAC_OS_X_VERSION_##_macIntro##_AND_LATER_BUT_DEPRECATED_IN_MAC_OS_X_VERSION_##_macDep
#define NS_DEPRECATED_IOS(_iosIntro,_iosDep) UNAVAILABLE_ATTRIBUTE
#define NS_AVAILABLE_IPHONE(_ios) NS_AVAILABLE_IOS(_ios)
#define NS_DEPRECATED_IPHONE(_iosIntro,_iosDep) NS_DEPRECATED_IOS(_iosIntro, _iosDep)

/* An interface that the compiler does not let a program use. */
#define NS_UNAVAILABLE UNAVAILABLE_ATTRIBUTE
#endif

/* The availability macros of Mac OS X 10.7 and later: NS_AVAILABLE(10_7, NA)
 * marks a function that came with Mac OS X 10.7 and that iOS does not have.
 * Availability.h came with 10.5, thus only a 10.7 sysroot includes it. */
#if defined(MAC_OS_X_VERSION_10_7)
#include <Availability.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 && !defined(NS_AVAILABLE)
#define NS_AVAILABLE(_mac,_ios) AVAILABLE_MAC_OS_X_VERSION_##_mac##_AND_LATER
#define NS_CLASS_AVAILABLE(_mac,_ios) __OSX_AVAILABLE_STARTING(__MAC_##_mac, __IPHONE_##_ios)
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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define NSFoundationVersionNumber10_5_7 677.24
#define NSFoundationVersionNumber10_5_8 677.26
#define NSFoundationVersionNumber10_6 751.00
#define NSFoundationVersionNumber10_6_1 751.00
#define NSFoundationVersionNumber10_6_2 751.14
#define NSFoundationVersionNumber10_6_3 751.21
#define NSFoundationVersionNumber10_6_4 751.29
#define NSFoundationVersionNumber10_6_5 751.42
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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
/* The quality of service of work: how important it is to the user
 * (10.10). */
enum {
	NSQualityOfServiceUserInteractive = 0x21,
	NSQualityOfServiceUserInitiated = 0x19,
	NSQualityOfServiceUtility = 0x11,
	NSQualityOfServiceBackground = 0x09,
	NSQualityOfServiceDefault = -1
};
typedef NSInteger NSQualityOfService;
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
