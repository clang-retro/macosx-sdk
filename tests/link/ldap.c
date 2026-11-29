/*
 * ldap.c: include the LDAP framework headers and open an LDAP session,
 * so that the program links against the stubs of LDAP (Mac OS X 10.2 and
 * later).
 */
#include <stddef.h>
#include <LDAP/ldap.h>
#include <LDAP/lber.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	LDAP *ld = ldap_init("localhost", LDAP_PORT);

	if (ld != NULL)
		ldap_unbind(ld);
	return 0;
}
