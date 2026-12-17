/*
 * TKError.h: the linkage macro, the error domain and the error codes
 * of CryptoTokenKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CryptoTokenKit documentation.
 */
#ifndef TKError_h
#define TKError_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define TK_EXTERN extern "C"
#else
#define TK_EXTERN extern
#endif

TK_EXTERN NSString * const TKErrorDomain;

/* The error codes in TKErrorDomain. */
enum {
	TKErrorCodeNotImplemented = -1,
	TKErrorCodeCommunicationError = -2,
	TKErrorCodeCorruptedData = -3,
	TKErrorCodeCanceledByUser = -4,
	TKErrorCodeAuthenticationFailed = -5,
	TKErrorCodeObjectNotFound = -6,
	TKErrorCodeTokenNotFound = -7,
	TKErrorCodeBadParameter = -8,
	TKErrorCodeAuthenticationNeeded = -9
};
typedef NSInteger TKErrorCode;

#endif
