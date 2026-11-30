/*
 * SecureDownload.h: check a download against a signed download ticket
 * (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation (Secure
 * Download Services Reference).
 */
#ifndef _SECURITY_SECUREDOWNLOAD_H_
#define _SECURITY_SECUREDOWNLOAD_H_

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <Security/SecBase.h>
#include <Security/SecTrust.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

#ifdef __cplusplus
extern "C" {
#endif

/* A secure download object. Release it with SecureDownloadRelease. */
typedef struct OpaqueSecureDownload *SecureDownloadRef;

/* The errors of the secure download functions. */
enum {
	errSecureDownloadInvalidTicket = -20052,
	errSecureDownloadInvalidDownload = -20053
};

/* The values that the trust callbacks return. */
enum {
	kSecureDownloadDoNotEvaluateSigner = 0,
	kSecureDownloadEvaluateSigner = 1,
	kSecureDownloadFailEvaluation = 2
};
typedef int SecureDownloadTrustCallbackResult;

typedef SecureDownloadTrustCallbackResult (*SecureDownloadTrustSetupCallback)(
	SecTrustRef trustRef, void *setupContext);
typedef SecureDownloadTrustCallbackResult (*SecureDownloadTrustEvaluateCallback)(
	SecTrustRef trustRef, SecTrustResultType result, void *evaluateContext);

OSStatus SecureDownloadCreateWithTicket(CFDataRef ticket,
	SecureDownloadTrustSetupCallback setup, void *setupContext,
	SecureDownloadTrustEvaluateCallback evaluate, void *evaluateContext,
	SecureDownloadRef *downloadRef);
OSStatus SecureDownloadCopyURLs(SecureDownloadRef downloadRef, CFArrayRef *urls);
OSStatus SecureDownloadCopyName(SecureDownloadRef downloadRef, CFStringRef *name);
OSStatus SecureDownloadCopyCreationDate(SecureDownloadRef downloadRef, CFDateRef *date);
OSStatus SecureDownloadGetDownloadSize(SecureDownloadRef downloadRef, SInt64 *downloadSize);
OSStatus SecureDownloadUpdateWithData(SecureDownloadRef downloadRef, CFDataRef data);
OSStatus SecureDownloadFinished(SecureDownloadRef downloadRef);
OSStatus SecureDownloadRelease(SecureDownloadRef downloadRef);
OSStatus SecureDownloadCopyTicketLocation(CFURLRef url, CFURLRef *ticketLocation);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _SECURITY_SECUREDOWNLOAD_H_ */
