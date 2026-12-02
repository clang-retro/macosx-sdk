/*
 * openssl098.c: use the APIs that OpenSSL 0.9.8 of Mac OS X 10.6 and
 * 10.7 adds to 0.9.7 (SHA-256, DTLS and elliptic curves), so that the
 * program links against the stubs of libcrypto and libssl.
 */
#include <openssl/opensslv.h>
#include <openssl/evp.h>
#include <openssl/sha.h>
#include <openssl/ssl.h>
#include <openssl/dtls1.h>
#include <openssl/ec.h>
#include <openssl/ecdsa.h>
#include <openssl/objects.h>

/* Return 0 when the version is 0.9.8 and the new APIs are present. */
int main(void)
{
	unsigned char md[SHA256_DIGEST_LENGTH];
	EC_KEY *key;
	SSL_CTX *ctx;
	int ok;

#if OPENSSL_VERSION_NUMBER < 0x00908000L
#error OpenSSL 0.9.8 expected
#endif
	SSL_library_init();
	SHA256((const unsigned char *)"abc", 3, md);
	ok = EVP_MD_size(EVP_sha256()) == SHA256_DIGEST_LENGTH;
	ctx = SSL_CTX_new(DTLSv1_client_method());
	key = EC_KEY_new_by_curve_name(NID_X9_62_prime256v1);
	if (key != NULL && EC_KEY_generate_key(key))
		ok = ok && ECDSA_size(key) > 0;
	EC_KEY_free(key);
	SSL_CTX_free(ctx);
	return ok ? 0 : 1;
}
