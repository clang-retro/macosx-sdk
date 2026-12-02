/*
 * libsystem107.c: use the libSystem interfaces of Mac OS X 10.7 (XPC,
 * the key derivation of CommonCrypto, libcache, libunwind, libproc and
 * notify), so that the program links against the stubs of libSystem.
 */
#include <xpc/xpc.h>
#include <CommonCrypto/CommonKeyDerivation.h>
#include <CommonCrypto/CommonSymmetricKeywrap.h>
#include <cache.h>
#include <cache_callbacks.h>
#include <libunwind.h>
#include <libproc.h>
#include <notify.h>
#include <mach-o/getsect.h>
#include <string.h>

/* Send a message to a service, and use the other interfaces once. */
int main(void)
{
	xpc_connection_t conn = xpc_connection_create("org.example.service", NULL);
	xpc_object_t msg = xpc_dictionary_create(NULL, NULL, 0);
	unsigned char key[16];
	cache_attributes_t attrs;
	cache_t *cache = NULL;
	unw_context_t context;
	unw_cursor_t cursor;
	int pids[16];
	int token = 0;

	xpc_connection_set_event_handler(conn, ^(xpc_object_t event) {
		(void)xpc_get_type(event);
	});
	xpc_connection_resume(conn);
	xpc_dictionary_set_string(msg, "name", "value");
	xpc_connection_send_message(conn, msg);
	xpc_release(msg);

	CCKeyDerivationPBKDF(kCCPBKDF2, "password", 8, (const uint8_t *)"salt", 4,
	    kCCPRFHmacAlgSHA1, 1000, key, sizeof(key));

	memset(&attrs, 0, sizeof(attrs));
	attrs.version = CACHE_ATTRIBUTES_VERSION_1;
	attrs.key_hash_cb = cache_key_hash_cb_cstring;
	attrs.key_is_equal_cb = cache_key_is_equal_cb_cstring;
	cache_create("example", &attrs, &cache);

	unw_getcontext(&context);
	unw_init_local(&cursor, &context);

	proc_listallpids(pids, sizeof(pids));
	notify_register_dispatch("org.example.note", &token, dispatch_get_main_queue(), ^(int t) {
		(void)t;
	});
	return 0;
}
