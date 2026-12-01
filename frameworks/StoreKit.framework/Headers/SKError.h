/*
 * SKError.h: the error domain and the error codes of Store Kit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Store Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <StoreKit/StoreKitDefines.h>

/* The error domain of Store Kit. */
SK_EXTERN NSString * const SKErrorDomain AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The error codes of SKErrorDomain. */
enum {
	SKErrorUnknown,
	SKErrorClientInvalid,
	SKErrorPaymentCancelled,
	SKErrorPaymentInvalid,
	SKErrorPaymentNotAllowed
};
