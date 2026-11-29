/*
 * libs.c: include the headers of the /usr/lib libraries and call one
 * function of each, so that the program links against their stubs.
 */
#include <stdio.h>
#include <zlib.h>
#include <bzlib.h>
#include <iconv.h>
#include <libxml/parser.h>
#include <libxml/xmlwriter.h>
#include <libxslt/xslt.h>
#include <libxslt/transform.h>
#include <libxslt/extensions.h>
#include <libexslt/exslt.h>
#include <openssl/ssl.h>
#include <openssl/evp.h>
#include <curl/curl.h>
#include <ncurses.h>
#include <form.h>
#include <menu.h>
#include <panel.h>
#include <histedit.h>
#include <pcap.h>
#include <pam/pam_appl.h>
#include <tidy/tidy.h>
#include <sql.h>
#include <sqlext.h>
#include <cups/cups.h>
#include <bsm/libbsm.h>
#include <sqlite3.h>

/* Return 0 when the libraries give the expected versions. */
int main(void)
{
	iconv_t cd;
	TidyDoc doc;

	if (zlibVersion()[0] != ZLIB_VERSION[0])
		return 1;
	printf("%s %s\n", BZ2_bzlibVersion(), sqlite3_libversion());
	xmlInitParser();
	xsltRegisterTestModule();
	exsltRegisterAll();
	SSL_library_init();
	OpenSSL_add_all_digests();
	if (curl_global_init(CURL_GLOBAL_NOTHING) != CURLE_OK)
		return 2;
	printf("%s %s %s\n", curl_version(), curses_version(), pcap_lib_version());
	cd = iconv_open("UTF-8", "ISO-8859-1");
	if (cd != (iconv_t)-1)
		iconv_close(cd);
	doc = tidyCreate();
	tidyRelease(doc);
	printf("%s %s\n", pam_strerror(NULL, PAM_SUCCESS), cupsServer());
	/* Take the address of one function of each other library. */
	{
		void (*volatile fns[])(void) = {
			(void (*)(void))new_panel, (void (*)(void))new_form,
			(void (*)(void))new_menu, (void (*)(void))el_init,
			(void (*)(void))au_open, (void (*)(void))SQLAllocHandle,
		};
		unsigned i;
		for (i = 0; i < sizeof fns / sizeof fns[0]; i++)
			if (fns[i] == NULL)
				return 3;
	}
	return 0;
}
