/*
 * resolv.c: include the libresolv headers and call the resolver and the
 * DNS functions, so that the program links against the stubs of
 * libresolv (Mac OS X 10.3 and later).
 */
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/nameser.h>
#include <resolv.h>
#include <dns.h>
#include <dns_util.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	unsigned char answer[512];
	dns_handle_t dns;

	if (res_init() == 0)
		res_query("localhost", ns_c_in, ns_t_a, answer, sizeof answer);
	dns = dns_open(NULL);
	if (dns != NULL)
		dns_free(dns);
	return 0;
}
