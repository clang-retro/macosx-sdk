/*
 * CMSEncoder.h: make a signed or encrypted CMS message (PKCS #7)
 * (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation (CMS
 * Services Reference).
 */
#ifndef _SECURITY_CMSENCODER_H_
#define _SECURITY_CMSENCODER_H_

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <Security/SecBase.h>
#include <Security/cssmtype.h>
#include <stdint.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

#ifdef __cplusplus
extern "C" {
#endif

/* A CMS encoder. It is a CoreFoundation object: release it with CFRelease. */
typedef struct _CMSEncoder *CMSEncoderRef;

CFTypeID CMSEncoderGetTypeID(void);

OSStatus CMSEncoderCreate(CMSEncoderRef *cmsEncoderOut);
OSStatus CMSEncoderAddSigners(CMSEncoderRef cmsEncoder, CFTypeRef signerOrArray);
OSStatus CMSEncoderCopySigners(CMSEncoderRef cmsEncoder, CFArrayRef *signersOut);
OSStatus CMSEncoderAddRecipients(CMSEncoderRef cmsEncoder, CFTypeRef recipientOrArray);
OSStatus CMSEncoderCopyRecipients(CMSEncoderRef cmsEncoder, CFArrayRef *recipientsOut);
OSStatus CMSEncoderSetHasDetachedContent(CMSEncoderRef cmsEncoder, Boolean detachedContent);
OSStatus CMSEncoderGetHasDetachedContent(CMSEncoderRef cmsEncoder,
	Boolean *detachedContentOut);
OSStatus CMSEncoderSetEncapsulatedContentType(CMSEncoderRef cmsEncoder,
	const CSSM_OID *eContentType);
OSStatus CMSEncoderCopyEncapsulatedContentType(CMSEncoderRef cmsEncoder,
	CFDataRef *eContentTypeOut);
OSStatus CMSEncoderAddSupportingCerts(CMSEncoderRef cmsEncoder, CFTypeRef certOrArray);
OSStatus CMSEncoderCopySupportingCerts(CMSEncoderRef cmsEncoder, CFArrayRef *certsOut);

/* The signed attributes to add to each signer. */
enum {
	kCMSAttrNone = 0x0000,
	kCMSAttrSmimeCapabilities = 0x0001,
	kCMSAttrSmimeEncryptionKeyPrefs = 0x0002,
	kCMSAttrSmimeMSEncryptionKeyPrefs = 0x0004,
	kCMSAttrSigningTime = 0x0008
};
typedef uint32_t CMSSignedAttributes;

OSStatus CMSEncoderAddSignedAttributes(CMSEncoderRef cmsEncoder,
	CMSSignedAttributes signedAttributes);
OSStatus CMSEncoderSetSigningTime(CMSEncoderRef cmsEncoder, CFAbsoluteTime time);

/* The certificates that go in the message with each signer. */
typedef enum {
	kCMSCertificateNone = 0,
	kCMSCertificateSignerOnly,
	kCMSCertificateChain,
	kCMSCertificateChainWithRoot
} CMSCertificateChainMode;

OSStatus CMSEncoderSetCertificateChainMode(CMSEncoderRef cmsEncoder,
	CMSCertificateChainMode chainMode);
OSStatus CMSEncoderGetCertificateChainMode(CMSEncoderRef cmsEncoder,
	CMSCertificateChainMode *chainModeOut);
OSStatus CMSEncoderUpdateContent(CMSEncoderRef cmsEncoder, const void *content,
	size_t contentLen);
OSStatus CMSEncoderCopyEncodedContent(CMSEncoderRef cmsEncoder,
	CFDataRef *encodedContentOut);

/* Make a message in one call. */
OSStatus CMSEncode(CFTypeRef signers, CFTypeRef recipients, const CSSM_OID *eContentType,
	Boolean detachedContent, CMSSignedAttributes signedAttributes,
	const void *content, size_t contentLen, CFDataRef *encodedContentOut);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#endif /* _SECURITY_CMSENCODER_H_ */
