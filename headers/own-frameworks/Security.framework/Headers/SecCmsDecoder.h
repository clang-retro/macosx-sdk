/*
 * SecCmsDecoder.h: decode a CMS message in parts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Security framework documentation and the
 * Mozilla NSS CMS interface that the SecCms functions follow.
 *
 * These functions are in the Security framework of Mac OS X 10.4 and
 * later. Mac OS X 10.3 has an older form of some of them, which this
 * header does not declare.
 */
#ifndef _SECURITY_SECCMSDECODER_H_
#define _SECURITY_SECCMSDECODER_H_

#include <Security/SecCmsBase.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

#ifdef __cplusplus
extern "C" {
#endif

OSStatus SecCmsDecoderCreate(SecArenaPoolRef arena,
	SecCmsContentCallback cb, void *cb_arg,
	PK11PasswordFunc pwfn, void *pwfn_arg,
	SecCmsGetDecryptKeyCallback decrypt_key_cb, void *decrypt_key_cb_arg,
	SecCmsDecoderRef *outDecoder);
OSStatus SecCmsDecoderUpdate(SecCmsDecoderRef p7dcx, const void *buf, CFIndex len);
void SecCmsDecoderDestroy(SecCmsDecoderRef p7dcx);
OSStatus SecCmsDecoderFinish(SecCmsDecoderRef p7dcx, SecCmsMessageRef *outMessage);

#ifdef __cplusplus
}
#endif

#endif /* 10.4 */

#endif /* _SECURITY_SECCMSDECODER_H_ */
