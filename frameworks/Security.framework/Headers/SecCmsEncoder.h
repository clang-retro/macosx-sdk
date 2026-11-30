/*
 * SecCmsEncoder.h: encode a CMS message in parts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation and the
 * Mozilla NSS CMS interface that the SecCms functions follow.
 *
 * These functions are in the Security framework of Mac OS X 10.4 and
 * later. Mac OS X 10.3 has an older form of some of them, which this
 * header does not declare.
 */
#ifndef _SECURITY_SECCMSENCODER_H_
#define _SECURITY_SECCMSENCODER_H_

#include <Security/SecCmsBase.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
#endif

OSStatus SecCmsEncoderCreate(SecCmsMessageRef cmsg,
	SecCmsContentCallback outputfn, void *outputarg,
	CSSM_DATA_PTR dest, SecArenaPoolRef destpoolp,
	PK11PasswordFunc pwfn, void *pwfn_arg,
	SecCmsGetDecryptKeyCallback encrypt_key_cb, void *encrypt_key_cb_arg,
	SECAlgorithmID **detached_digestalgs, CSSM_DATA_PTR *detached_digests,
	SecCmsEncoderRef *outEncoder);
OSStatus SecCmsEncoderUpdate(SecCmsEncoderRef p7ecx, const void *data, CFIndex len);
void SecCmsEncoderDestroy(SecCmsEncoderRef p7ecx);
OSStatus SecCmsEncoderFinish(SecCmsEncoderRef p7ecx);

#ifdef __cplusplus
}
#endif

#endif /* 10.4 */

#endif /* _SECURITY_SECCMSENCODER_H_ */
