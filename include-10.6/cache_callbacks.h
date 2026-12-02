/*
 * cache_callbacks.h: the standard functions of a cache (libcache) of
 * Mac OS X 10.6 and later, for the fields of cache_attributes_t.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published cache_callbacks(3) documentation.
 */
#ifndef _CACHE_CALLBACKS_H_
#define _CACHE_CALLBACKS_H_

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/cdefs.h>
#include <Availability.h>

__BEGIN_DECLS

/* Return the hash of a key that is a C string. */
uintptr_t cache_key_hash_cb_cstring(void *key, void *unused)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Return the hash of a key that is an integer. */
uintptr_t cache_key_hash_cb_integer(void *key, void *unused)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Return true when two keys that are C strings are equal. */
bool cache_key_is_equal_cb_cstring(void *key1, void *key2, void *unused)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Return true when two keys that are integers are equal. */
bool cache_key_is_equal_cb_integer(void *key1, void *key2, void *unused)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Release a key or a value with free(). */
void cache_release_cb_free(void *key_or_value, void *unused)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Make a value of purgeable memory purgeable. */
void cache_value_make_purgeable_cb(void *value, void *unused)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Make a value of purgeable memory not purgeable. Return false when the system purged it. */
bool cache_value_make_nonpurgeable_cb(void *value, void *unused)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Return the hash of BYTES bytes at DATA. */
uintptr_t cache_hash_byte_string(const char *data, size_t bytes)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);

__END_DECLS

#endif /* _CACHE_CALLBACKS_H_ */
