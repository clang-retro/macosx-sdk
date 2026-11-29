/*
 * sasl.c: include the Cyrus SASL headers and start the client library,
 * so that the program links against the stubs of libsasl2 (Mac OS X 10.2
 * and later).
 */
#include <stddef.h>
#include <sasl/sasl.h>
#include <sasl/saslutil.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	if (sasl_client_init(NULL) == SASL_OK)
		sasl_done();
	return 0;
}
