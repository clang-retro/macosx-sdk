/*
 * oss105.c: include the headers of the open source libraries of Mac OS X
 * 10.5 (headers/darwin-10.5.manifest) and call a few functions of each,
 * so that the program links against the stubs of libapr, libaprutil,
 * libsvn_subr, libneon, libexpat, libxar, libffi, libfcgi, libwrap and
 * libdtrace. Compile it with -I.../usr/include/apr-1, -DMACOSX (libffi)
 * and -D_LONGLONG_TYPE (dtrace.h).
 */
#include <stdio.h>
#include <apr_general.h>
#include <apr_pools.h>
#include <apr_strings.h>
#include <apu.h>
#include <apr_uri.h>
#include <apr_md5.h>
#include <subversion-1/svn_pools.h>
#include <subversion-1/svn_version.h>
#include <subversion-1/svn_path.h>
#include <neon/ne_utils.h>
#include <neon/ne_uri.h>
#include <expat.h>
#include <xar/xar.h>
#include <ffi/ffi.h>
#include <fcgiapp.h>
#include <tcpd.h>
#include <dtrace.h>

/* tcpd.h leaves these two variables to the program. */
int allow_severity = 0;
int deny_severity = 0;

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	apr_pool_t *pool;
	apr_uri_t uri;
	unsigned char digest[APR_MD5_DIGESTSIZE];
	ne_uri nuri;
	XML_Parser parser;
	ffi_cif cif;
	ffi_type *args[1] = { &ffi_type_sint };
	xar_t x;
	dtrace_hdl_t *dt;
	struct request_info req;
	int err;

	if (apr_initialize() != APR_SUCCESS)
		return 1;
	pool = svn_pool_create(NULL);
	if (apr_uri_parse(pool, "http://example.com/a", &uri) == APR_SUCCESS)
		printf("%s\n", apr_pstrdup(pool, uri.hostname));
	apr_md5(digest, "abc", 3);
	printf("%s\n", svn_path_canonicalize("/a//b", pool));
	printf("%d\n", svn_ver_compatible(svn_subr_version(), svn_subr_version()));
	apr_pool_destroy(pool);
	apr_terminate();

	printf("%s\n", ne_version_string());
	if (ne_uri_parse("http://example.com/", &nuri) == 0)
		ne_uri_free(&nuri);

	parser = XML_ParserCreate(NULL);
	if (parser != NULL)
		XML_ParserFree(parser);

	if (ffi_prep_cif(&cif, FFI_DEFAULT_ABI, 1, &ffi_type_sint, args) != FFI_OK)
		return 2;

	x = xar_open("/nonexistent.xar", READ);
	if (x != NULL)
		xar_close(x);

	if (FCGX_IsCGI())
		printf("CGI\n");

	request_init(&req, RQ_DAEMON, "sshd", RQ_FILE, 0, 0);
	printf("%d\n", hosts_access(&req));

	dt = dtrace_open(DTRACE_VERSION, 0, &err);
	if (dt != NULL)
		dtrace_close(dt);
	return 0;
}
