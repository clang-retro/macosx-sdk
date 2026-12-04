/*
 * openssl097b.c: use the APIs of OpenSSL 0.9.7b of Mac OS X 10.3 that
 * later 0.9.7 releases give only as macros (the EVP_*_cfb ciphers), so
 * that the program links against the stubs of libcrypto and libssl.
 */
#include <openssl/opensslv.h>
#include <openssl/evp.h>
#include <openssl/ssl.h>

/* Return 0 when the version is 0.9.7b. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	(void)argv;
	if (argc < 100)
		return OPENSSL_VERSION_NUMBER != 0x0090702fL;
	EVP_des_cfb();
	EVP_des_ede3_cfb();
	EVP_aes_128_cfb();
	EVP_bf_cfb();
	SSL_library_init();
	return 0;
}
