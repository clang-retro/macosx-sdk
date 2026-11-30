/*
 * CMSDecoder.h: decode a CMS message (PKCS #7) and verify its signers
 * (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation (CMS
 * Services Reference).
 */
#ifndef _SECURITY_CMSDECODER_H_
#define _SECURITY_CMSDECODER_H_

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <Security/SecBase.h>
#include <Security/SecTrust.h>
#include <Security/cssmtype.h>
#include <stdint.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

#ifdef __cplusplus
extern "C" {
#endif

/* A CMS decoder. It is a CoreFoundation object: release it with CFRelease. */
typedef struct _CMSDecoder *CMSDecoderRef;

CFTypeID CMSDecoderGetTypeID(void);

/* The state of one signer of a message. */
typedef enum {
	kCMSSignerUnsigned = 0,
	kCMSSignerValid,
	kCMSSignerNeedsDetachedContent,
	kCMSSignerInvalidSignature,
	kCMSSignerInvalidCert,
	kCMSSignerInvalidIndex
} CMSSignerStatus;

OSStatus CMSDecoderCreate(CMSDecoderRef *cmsDecoderOut);
OSStatus CMSDecoderUpdateMessage(CMSDecoderRef cmsDecoder, const void *msgBytes,
	size_t msgBytesLen);
OSStatus CMSDecoderFinalizeMessage(CMSDecoderRef cmsDecoder);
OSStatus CMSDecoderSetDetachedContent(CMSDecoderRef cmsDecoder, CFDataRef detachedContent);
OSStatus CMSDecoderCopyDetachedContent(CMSDecoderRef cmsDecoder,
	CFDataRef *detachedContentOut);
OSStatus CMSDecoderSetSearchKeychain(CMSDecoderRef cmsDecoder, CFTypeRef keychainOrArray);
OSStatus CMSDecoderGetNumSigners(CMSDecoderRef cmsDecoder, size_t *numSignersOut);
OSStatus CMSDecoderCopySignerStatus(CMSDecoderRef cmsDecoder, size_t signerIndex,
	CFTypeRef policyOrArray, Boolean evaluateSecTrust,
	CMSSignerStatus *signerStatusOut, SecTrustRef *secTrustOut,
	OSStatus *certVerifyResultCodeOut);
OSStatus CMSDecoderCopySignerEmailAddress(CMSDecoderRef cmsDecoder, size_t signerIndex,
	CFStringRef *signerEmailAddressOut);
OSStatus CMSDecoderCopySignerCert(CMSDecoderRef cmsDecoder, size_t signerIndex,
	SecCertificateRef *signerCertOut);
OSStatus CMSDecoderIsContentEncrypted(CMSDecoderRef cmsDecoder, Boolean *isEncryptedOut);
OSStatus CMSDecoderCopyEncapsulatedContentType(CMSDecoderRef cmsDecoder,
	CFDataRef *eContentTypeOut);
OSStatus CMSDecoderCopyAllCerts(CMSDecoderRef cmsDecoder, CFArrayRef *certsOut);
OSStatus CMSDecoderCopyContent(CMSDecoderRef cmsDecoder, CFDataRef *contentOut);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _SECURITY_CMSDECODER_H_ */
