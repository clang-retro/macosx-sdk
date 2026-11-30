/*
 * SecCmsSignerInfo.h: a signer of a signed CMS message.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation and the
 * Mozilla NSS CMS interface that the SecCms functions follow.
 *
 * These functions are in the Security framework of Mac OS X 10.4 and
 * later. Mac OS X 10.3 has an older form of some of them, which this
 * header does not declare.
 */
#ifndef _SECURITY_SECCMSSIGNERINFO_H_
#define _SECURITY_SECCMSSIGNERINFO_H_

#include <Security/SecCmsBase.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
#endif

SecCmsSignerInfoRef SecCmsSignerInfoCreate(SecCmsMessageRef cmsg,
	SecIdentityRef identity, SECOidTag digestalgtag);
SecCmsSignerInfoRef SecCmsSignerInfoCreateWithSubjKeyID(SecCmsMessageRef cmsg,
	CSSM_DATA_PTR subjKeyID, SecPublicKeyRef pubKey, SecPrivateKeyRef signingKey,
	SECOidTag digestalgtag);
void SecCmsSignerInfoDestroy(SecCmsSignerInfoRef si);

SecCmsVerificationStatus SecCmsSignerInfoGetVerificationStatus(SecCmsSignerInfoRef signerinfo);
SECAlgorithmID *SecCmsSignerInfoGetDigestAlg(SecCmsSignerInfoRef signerinfo);
SECOidTag SecCmsSignerInfoGetDigestAlgTag(SecCmsSignerInfoRef signerinfo);
CFArrayRef SecCmsSignerInfoGetCertList(SecCmsSignerInfoRef signerinfo);
OSStatus SecCmsSignerInfoGetSigningTime(SecCmsSignerInfoRef sinfo, CFAbsoluteTime *stime);
SecCertificateRef SecCmsSignerInfoGetSigningCertificate(SecCmsSignerInfoRef signerinfo,
	CFTypeRef keychainOrArray);
CFStringRef SecCmsSignerInfoGetSignerCommonName(SecCmsSignerInfoRef sinfo);
CFStringRef SecCmsSignerInfoGetSignerEmailAddress(SecCmsSignerInfoRef sinfo);

OSStatus SecCmsSignerInfoAddSigningTime(SecCmsSignerInfoRef signerinfo, CFAbsoluteTime t);
OSStatus SecCmsSignerInfoAddSMIMECaps(SecCmsSignerInfoRef signerinfo);
OSStatus SecCmsSignerInfoAddSMIMEEncKeyPrefs(SecCmsSignerInfoRef signerinfo,
	SecCertificateRef cert, CFTypeRef keychainOrArray);
OSStatus SecCmsSignerInfoAddMSSMIMEEncKeyPrefs(SecCmsSignerInfoRef signerinfo,
	SecCertificateRef cert, CFTypeRef keychainOrArray);
OSStatus SecCmsSignerInfoAddCounterSignature(SecCmsSignerInfoRef signerinfo,
	SECOidTag digestalg, SecIdentityRef identity);
OSStatus SecCmsSignerInfoSaveSMIMEProfile(SecCmsSignerInfoRef signerinfo);
OSStatus SecCmsSignerInfoIncludeCerts(SecCmsSignerInfoRef signerinfo,
	SecCmsCertChainMode cm, SECCertUsage usage);

#ifdef __cplusplus
}
#endif

#endif /* 10.4 */

#endif /* _SECURITY_SECCMSSIGNERINFO_H_ */
