/*
 * libsystem.c: include the NetInfo, RPC, notify, CommonCrypto, cache
 * control, malloc and membership headers and call some of their
 * functions, so that the program links against the stubs of libSystem.
 * The calls of the later releases are only made for those releases.
 */
#include <AvailabilityMacros.h>
/* From 10.15, the CC_MD5 functions are deprecated. */
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#include <string.h>
#include <malloc/malloc.h>
#include <membership.h>
#include <rpc/rpc.h>
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090
/* Mac OS X 10.9 does not have the NetInfo headers. */
#include <netinfo/ni.h>
#endif
#include <notify.h>
#include <notify_keys.h>
#include <libkern/OSCacheControl.h>
#include <CommonCrypto/CommonDigest.h>
#include <CommonCrypto/CommonHMAC.h>
#include <CommonCrypto/CommonCryptor.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090
	void *domain = NULL;
	ni_id dir;
	ni_namelist names;
#endif
	XDR xdrs;
	char buf[64];
	struct opaque_auth auth;
	int fails = 0;

	if (malloc_good_size(1) < 1)
		fails++;

#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090
	/* NetInfo: open the local domain and read the name of the root. */
	if (ni_open(NULL, ".", &domain) == NI_OK) {
		if (ni_root(domain, &dir) == NI_OK) {
			NI_INIT(&names);
			if (ni_lookupprop(domain, &dir, "name", &names) == NI_OK)
				ni_namelist_free(&names);
		}
		ni_free(domain);
	}
	if (strcmp(ni_error(NI_OK), "") == 0)
		fails++;
#endif

	/* RPC: encode an empty authenticator. */
	xdrmem_create(&xdrs, buf, sizeof buf, XDR_ENCODE);
	auth.oa_flavor = AUTH_NONE;
	auth.oa_base = NULL;
	auth.oa_length = 0;
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090
	if (!xdr_opaque_auth(&xdrs, &auth))
		fails++;
#else
	/* The rpc headers of 10.9 do not declare xdr_opaque_auth. */
	{
		int v = (int)auth.oa_length;
		if (!xdr_int(&xdrs, &v))
			fails++;
	}
#endif

#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	{
		int token, check;
		if (notify_register_check(kNotifyTimeZoneChange, &token) == NOTIFY_STATUS_OK) {
			notify_check(token, &check);
			notify_cancel(token);
		}
		sys_icache_invalidate(buf, sizeof buf);
	}
#endif

#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		CC_MD5_CTX md5;
		CC_SHA1_CTX sha1;
		unsigned char md[CC_SHA1_DIGEST_LENGTH];
		CC_MD5_Init(&md5);
		CC_MD5_Update(&md5, "abc", 3);
		CC_MD5_Final(md, &md5);
		if (md[0] != 0x90)	/* MD5("abc") = 900150983cd24fb0... */
			fails++;
		CC_SHA1_Init(&sha1);
		CC_SHA1_Update(&sha1, "abc", 3);
		CC_SHA1_Final(md, &sha1);
		if (md[0] != 0xa9)	/* SHA1("abc") = a9993e36... */
			fails++;
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090
		if (xdr_sizeof((xdrproc_t)xdr_opaque_auth, &auth) == 0)
			fails++;
#endif
	}
#endif

#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		unsigned char md[CC_SHA256_DIGEST_LENGTH];
		char out[32];
		size_t moved;
		CC_SHA256("abc", 3, md);
		CCHmac(kCCHmacAlgSHA1, "key", 3, "abc", 3, md);
		if (CCCrypt(kCCEncrypt, kCCAlgorithmAES128, kCCOptionPKCS7Padding,
		            "0123456789abcdef", kCCKeySizeAES128, NULL, "abc", 3,
		            out, sizeof out, &moved) != kCCSuccess)
			fails++;
		sys_dcache_flush(buf, sizeof buf);
	}
#endif
	return fails;
}
