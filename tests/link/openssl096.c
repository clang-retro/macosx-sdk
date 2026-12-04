/*
 * openssl096.c: use the APIs of OpenSSL 0.9.6e of Mac OS X 10.2 that
 * OpenSSL 0.9.7 removed (the IDEA cipher and the stack functions), so
 * that the program links against the stubs of libcrypto and libssl.
 */
#include <openssl/opensslv.h>
#include <openssl/evp.h>
#include <openssl/idea.h>
#include <openssl/comp.h>
#include <openssl/stack.h>
#include <openssl/ssl.h>

/* Return 0 when the version is 0.9.6. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	IDEA_KEY_SCHEDULE ks;
	STACK *st;

	(void)argv;
	if (argc < 100)
		return OPENSSL_VERSION_NUMBER >= 0x00907000L;
	idea_set_encrypt_key((const unsigned char *)"0123456789abcdef", &ks);
	EVP_idea_cbc();
	COMP_zlib();
	st = sk_new_null();
	sk_free(st);
	SSL_library_init();
	return 0;
}
