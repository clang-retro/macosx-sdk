/*
 * cache.h: the in-memory cache of Mac OS X 10.6 and later (libcache).
 * A cache keeps values by key. The system can remove values when it
 * needs memory, from the values that no program has retained.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published cache(3) documentation.
 */
#ifndef _CACHE_H_
#define _CACHE_H_

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/cdefs.h>
#include <Availability.h>

__BEGIN_DECLS

/* A cache. */
typedef struct cache_s cache_t;

/* Return the hash of KEY. */
typedef uintptr_t (*cache_key_hash_cb_t)(void *key, void *user_data);
/* Return true when KEY1 and KEY2 are equal. */
typedef bool (*cache_key_is_equal_cb_t)(void *key1, void *key2, void *user_data);
/* Make the key that the cache keeps (KEY_OUT) from KEY_IN. */
typedef void (*cache_key_retain_cb_t)(void *key_in, void **key_out, void *user_data);
/* Release a key or a value that the cache does not keep any more. */
typedef void (*cache_release_cb_t)(void *key_or_value, void *user_data);
/* Make a value not purgeable. Return false when the system purged it. */
typedef bool (*cache_value_make_nonpurgeable_cb_t)(void *value, void *user_data);
/* Make a value purgeable. */
typedef void (*cache_value_make_purgeable_cb_t)(void *value, void *user_data);
/* Retain a value. */
typedef void (*cache_value_retain_cb_t)(void *value, void *user_data);

/* The version of cache_attributes_t. */
#define CACHE_ATTRIBUTES_VERSION_1 1
#define CACHE_ATTRIBUTES_VERSION_2 2

/* The functions and the data of a cache. */
typedef struct cache_attributes_s {
	uint32_t version;
	cache_key_hash_cb_t key_hash_cb;
	cache_key_is_equal_cb_t key_is_equal_cb;
	cache_key_retain_cb_t key_retain_cb;
	cache_release_cb_t key_release_cb;
	cache_release_cb_t value_release_cb;
	cache_value_make_nonpurgeable_cb_t value_make_nonpurgeable_cb;
	cache_value_make_purgeable_cb_t value_make_purgeable_cb;
	void *user_data;
	cache_value_retain_cb_t value_retain_cb;
} cache_attributes_t;

/* Make a cache with the name NAME. Return 0 or an errno value. */
int cache_create(const char *name, cache_attributes_t *attrs, cache_t **cache_out)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Put VALUE into the cache for KEY, and retain it. COST is its size. */
int cache_set_and_retain(cache_t *cache, void *key, void *value, size_t cost)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Get the value for KEY, and retain it. Return ENOENT when there is none. */
int cache_get_and_retain(cache_t *cache, void *key, void **value_out)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Release a value that cache_set_and_retain or cache_get_and_retain retained. */
int cache_release_value(cache_t *cache, void *value)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Remove the value for KEY. */
int cache_remove(cache_t *cache, void *key)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Remove all values. */
int cache_remove_all(cache_t *cache)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);
/* Remove all values and free the cache. */
int cache_destroy(cache_t *cache)
	__OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_0);

__END_DECLS

#endif /* _CACHE_H_ */
