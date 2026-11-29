/*
 * kerberos.c: include the Kerberos framework headers and call the
 * Kerberos 5, GSS-API, Kerberos Login and com_err functions, so that the
 * program links against the stubs of Kerberos (Mac OS X 10.2 and later).
 */
#include <Kerberos/Kerberos.h>
#include <Kerberos/gssapi.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	krb5_context context;
	gss_buffer_desc buffer = {0, NULL};
	OM_uint32 minor;

	if (krb5_init_context(&context) == 0)
		krb5_free_context(context);
	gss_release_buffer(&minor, &buffer);
	KLCountKerberosRealms();
	return error_message(0) == NULL;
}
