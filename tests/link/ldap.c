/*
 * ldap.c: include the LDAP framework headers and open an LDAP session,
 * so that the program links against the stubs of LDAP (Mac OS X 10.2 and
 * later). The schema and UTF-8 functions of the framework are only called
 * for 10.5.
 */
#include <stddef.h>
#include <LDAP/ldap.h>
#include <LDAP/lber.h>
#include <LDAP/ldap_schema.h>
#include <LDAP/ldap_utf8.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	LDAP *ld = ldap_init("localhost", LDAP_PORT);

	if (ld != NULL)
		ldap_unbind(ld);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		int code;
		const char *errp;
		LDAPObjectClass *oc = ldap_str2objectclass("( 2.5.6.0 NAME 'top' )", &code, &errp, 0);

		if (oc == NULL)
			return 1;
		ldap_objectclass_free(oc);
		if (ldap_x_utf8_to_ucs4("a") != 'a')
			return 1;
	}
#endif
	return 0;
}
