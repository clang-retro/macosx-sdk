/*
 * SecCmsSignedData.h: the signed-data content of a CMS message.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation and the
 * Mozilla NSS CMS interface that the SecCms functions follow.
 *
 * These functions are in the Security framework of Mac OS X 10.4 and
 * later. Mac OS X 10.3 has an older form of some of them, which this
 * header does not declare.
 */
#ifndef _SECURITY_SECCMSSIGNEDDATA_H_
#define _SECURITY_SECCMSSIGNEDDATA_H_

#include <Security/SecCmsBase.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
#endif

SecCmsSignedDataRef SecCmsSignedDataCreate(SecCmsMessageRef cmsg);
SecCmsSignedDataRef SecCmsSignedDataCreateCertsOnly(SecCmsMessageRef cmsg,
	SecCertificateRef cert, Boolean include_chain);
void SecCmsSignedDataDestroy(SecCmsSignedDataRef sigd);

OSStatus SecCmsSignedDataSetDigests(SecCmsSignedDataRef sigd,
	SECAlgorithmID **digestalgs, CSSM_DATA_PTR *digests);
Boolean SecCmsSignedDataHasDigests(SecCmsSignedDataRef sigd);
SECAlgorithmID **SecCmsSignedDataGetDigestAlgs(SecCmsSignedDataRef sigd);
SecCmsContentInfoRef SecCmsSignedDataGetContentInfo(SecCmsSignedDataRef sigd);

OSStatus SecCmsSignedDataAddCertificate(SecCmsSignedDataRef sigd, SecCertificateRef cert);
OSStatus SecCmsSignedDataAddCertChain(SecCmsSignedDataRef sigd, SecCertificateRef cert);
OSStatus SecCmsSignedDataAddCertList(SecCmsSignedDataRef sigd, CFArrayRef certlist);
CFArrayRef SecCmsSignedDataGetCertificateList(SecCmsSignedDataRef sigd);
Boolean SecCmsSignedDataContainsCertsOrCrls(SecCmsSignedDataRef sigd);
OSStatus SecCmsSignedDataImportCerts(SecCmsSignedDataRef sigd,
	SecKeychainRef keychain, SECCertUsage certusage, Boolean keepcerts);

OSStatus SecCmsSignedDataAddSignerInfo(SecCmsSignedDataRef sigd,
	SecCmsSignerInfoRef signerinfo);
SecCmsSignerInfoRef *SecCmsSignedDataGetSignerInfos(SecCmsSignedDataRef sigd);
int SecCmsSignedDataSignerInfoCount(SecCmsSignedDataRef sigd);
SecCmsSignerInfoRef SecCmsSignedDataGetSignerInfo(SecCmsSignedDataRef sigd, int i);

/* Verify signer I. KEYCHAINORARRAY is a keychain or an array of keychains. */
OSStatus SecCmsSignedDataVerifySignerInfo(SecCmsSignedDataRef sigd, int i,
	CFTypeRef keychainOrArray, CFTypeRef policies, SecTrustRef *trustRef);
OSStatus SecCmsSignedDataVerifyCertsOnly(SecCmsSignedDataRef sigd,
	CFTypeRef keychainOrArray, CFTypeRef policies);

#ifdef __cplusplus
}
#endif

#endif /* 10.4 */

#endif /* _SECURITY_SECCMSSIGNEDDATA_H_ */
