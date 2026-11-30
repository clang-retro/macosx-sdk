/*
 * kerberos.c: include the Kerberos framework headers and call the
 * Kerberos 5, GSS-API, Kerberos Login and com_err functions, so that the
 * program links against the stubs of Kerberos (Mac OS X 10.2 and later).
 * The calls of Kerberos for Macintosh 6.0 are only made for 10.5.
 */
#include <Kerberos/Kerberos.h>
#include <Kerberos/CredentialsCache2.h>
#include <Kerberos/gssapi.h>
#include <Kerberos/gssapi_krb5.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	krb5_context context;
	gss_buffer_desc buffer = {0, NULL};
	OM_uint32 minor;

	if (krb5_init_context(&context) == 0) {
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
		krb5_get_init_creds_opt *opt;
		krb5_cccol_cursor cursor;

		if (krb5_get_init_creds_opt_alloc(context, &opt) == 0)
			krb5_get_init_creds_opt_free(context, opt);
		if (krb5_cccol_cursor_new(context, &cursor) == 0)
			krb5_cccol_cursor_free(context, &cursor);
		krb5_free_error_message(context, krb5_get_error_message(context, 0));
		krb5_clear_error_message(context);
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1060
		/* 10.6 does not export gss_mech_krb5_wrong. */
		if (gss_mech_krb5_wrong == NULL)
			return 1;
#endif
#endif
		krb5_free_context(context);
	}
	gss_release_buffer(&minor, &buffer);
	KLCountKerberosRealms();
	return error_message(0) == NULL;
}
