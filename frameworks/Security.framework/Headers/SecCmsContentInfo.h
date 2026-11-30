/*
 * SecCmsContentInfo.h: the content of a CMS message and of its inner parts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation and the
 * Mozilla NSS CMS interface that the SecCms functions follow.
 *
 * These functions are in the Security framework of Mac OS X 10.4 and
 * later. Mac OS X 10.3 has an older form of some of them, which this
 * header does not declare.
 */
#ifndef _SECURITY_SECCMSCONTENTINFO_H_
#define _SECURITY_SECCMSCONTENTINFO_H_

#include <Security/SecCmsBase.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
#endif

SecCmsContentInfoRef SecCmsContentInfoGetChildContentInfo(SecCmsContentInfoRef cinfo);
void *SecCmsContentInfoGetContent(SecCmsContentInfoRef cinfo);
CSSM_DATA_PTR SecCmsContentInfoGetInnerContent(SecCmsContentInfoRef cinfo);
SECOidTag SecCmsContentInfoGetContentTypeTag(SecCmsContentInfoRef cinfo);
CSSM_OID *SecCmsContentInfoGetContentTypeOID(SecCmsContentInfoRef cinfo);
SECOidTag SecCmsContentInfoGetContentEncAlgTag(SecCmsContentInfoRef cinfo);
SECAlgorithmID *SecCmsContentInfoGetContentEncAlg(SecCmsContentInfoRef cinfo);

OSStatus SecCmsContentInfoSetContentData(SecCmsMessageRef cmsg,
	SecCmsContentInfoRef cinfo, CSSM_DATA_PTR data, Boolean detached);
OSStatus SecCmsContentInfoSetContentSignedData(SecCmsMessageRef cmsg,
	SecCmsContentInfoRef cinfo, SecCmsSignedDataRef sigd);
OSStatus SecCmsContentInfoSetContentEnvelopedData(SecCmsMessageRef cmsg,
	SecCmsContentInfoRef cinfo, SecCmsEnvelopedDataRef envd);
OSStatus SecCmsContentInfoSetContentDigestedData(SecCmsMessageRef cmsg,
	SecCmsContentInfoRef cinfo, SecCmsDigestedDataRef digd);
OSStatus SecCmsContentInfoSetContentEncryptedData(SecCmsMessageRef cmsg,
	SecCmsContentInfoRef cinfo, SecCmsEncryptedDataRef encd);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
OSStatus SecCmsContentInfoSetContentOther(SecCmsMessageRef cmsg,
	SecCmsContentInfoRef cinfo, CSSM_DATA_PTR data, Boolean detached,
	const CSSM_OID *eContentType);
#endif

OSStatus SecCmsContentInfoSetContentEncAlg(SecArenaPoolRef pool,
	SecCmsContentInfoRef cinfo, SECOidTag bulkalgtag,
	CSSM_DATA_PTR parameters, int keysize);
OSStatus SecCmsContentInfoSetContentEncAlgID(SecArenaPoolRef pool,
	SecCmsContentInfoRef cinfo, SECAlgorithmID *algid, int keysize);
void SecCmsContentInfoSetBulkKey(SecCmsContentInfoRef cinfo, SecSymmetricKeyRef bulkkey);
SecSymmetricKeyRef SecCmsContentInfoGetBulkKey(SecCmsContentInfoRef cinfo);
int SecCmsContentInfoGetBulkKeySize(SecCmsContentInfoRef cinfo);

#ifdef __cplusplus
}
#endif

#endif /* 10.4 */

#endif /* _SECURITY_SECCMSCONTENTINFO_H_ */
