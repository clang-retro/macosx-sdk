/*
 * xpc/xpc.h: the XPC interface of Mac OS X 10.7. XPC sends messages
 * between processes. A message is a dictionary of XPC objects: arrays,
 * dictionaries, numbers, strings, data, dates, UUIDs, file descriptors
 * and shared memory.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published XPC Services documentation.
 */
#ifndef __XPC_H__
#define __XPC_H__

#include <xpc/base.h>
#include <dispatch/dispatch.h>
#include <sys/mman.h>
#include <uuid/uuid.h>
#include <bsm/audit.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <unistd.h>

__BEGIN_DECLS

/* An XPC object. */
typedef void * xpc_object_t;

/* The type of an XPC object (xpc_get_type). */
typedef const struct _xpc_type_s * xpc_type_t;

/* The block that gets the events of a connection or of an event
 * stream. */
typedef void (^xpc_handler_t)(xpc_object_t object);

/* The function that a connection calls before it frees its context. */
typedef void (*xpc_finalizer_t)(void *value);

/* The types of the XPC objects. */
#define XPC_TYPE_CONNECTION (&_xpc_type_connection)
#define XPC_TYPE_ENDPOINT (&_xpc_type_endpoint)
#define XPC_TYPE_NULL (&_xpc_type_null)
#define XPC_TYPE_BOOL (&_xpc_type_bool)
#define XPC_TYPE_INT64 (&_xpc_type_int64)
#define XPC_TYPE_UINT64 (&_xpc_type_uint64)
#define XPC_TYPE_DOUBLE (&_xpc_type_double)
#define XPC_TYPE_DATE (&_xpc_type_date)
#define XPC_TYPE_DATA (&_xpc_type_data)
#define XPC_TYPE_STRING (&_xpc_type_string)
#define XPC_TYPE_UUID (&_xpc_type_uuid)
#define XPC_TYPE_FD (&_xpc_type_fd)
#define XPC_TYPE_SHMEM (&_xpc_type_shmem)
#define XPC_TYPE_ARRAY (&_xpc_type_array)
#define XPC_TYPE_DICTIONARY (&_xpc_type_dictionary)
#define XPC_TYPE_ERROR (&_xpc_type_error)

__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_connection;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_endpoint;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_null;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_bool;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_int64;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_uint64;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_double;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_date;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_data;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_string;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_uuid;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_fd;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_shmem;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_array;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_dictionary;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_type_s _xpc_type_error;

/* The two Boolean objects. */
#define XPC_BOOL_TRUE XPC_GLOBAL_OBJECT(_xpc_bool_true)
#define XPC_BOOL_FALSE XPC_GLOBAL_OBJECT(_xpc_bool_false)
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_bool_s _xpc_bool_true;
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const struct _xpc_bool_s _xpc_bool_false;

/* The array index that adds a value at the end of an array. */
#define XPC_ARRAY_APPEND ((size_t)(-1))

/* The key of the description string of an error dictionary. */
#define XPC_ERROR_KEY_DESCRIPTION _xpc_error_key_description
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const char * const _xpc_error_key_description;

/* The key of the name of an event of an event stream. */
#define XPC_EVENT_KEY_NAME _xpc_event_key_name
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT const char * const _xpc_event_key_name;

/* The block that xpc_array_apply calls for each value. Return false to stop. */
typedef bool (^xpc_array_applier_t)(size_t index, xpc_object_t value);

/* The block that xpc_dictionary_apply calls for each value. Return false to stop. */
typedef bool (^xpc_dictionary_applier_t)(const char *key, xpc_object_t value);

#include <xpc/connection.h>

/* Objects. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
xpc_object_t xpc_retain(xpc_object_t object);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
void xpc_release(xpc_object_t object);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT XPC_PURE
xpc_type_t xpc_get_type(xpc_object_t object);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT XPC_MALLOC XPC_RETURNS_RETAINED
xpc_object_t xpc_copy(xpc_object_t object);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT
bool xpc_equal(xpc_object_t object1, xpc_object_t object2);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT
size_t xpc_hash(xpc_object_t object);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL XPC_WARN_RESULT XPC_MALLOC
char *xpc_copy_description(xpc_object_t object);

/* Null, Boolean, integer and floating-point objects. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_null_create(void);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_bool_create(bool value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT
bool xpc_bool_get_value(xpc_object_t xbool);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_int64_create(int64_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT
int64_t xpc_int64_get_value(xpc_object_t xint);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_uint64_create(uint64_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT
uint64_t xpc_uint64_get_value(xpc_object_t xuint);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_double_create(double value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT
double xpc_double_get_value(xpc_object_t xdouble);

/* Date objects: nanoseconds since 1 January 1970. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_date_create(int64_t interval);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_date_create_from_current(void);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT
int64_t xpc_date_get_value(xpc_object_t xdate);

/* Data objects. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_data_create(const void *bytes, size_t length);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL1
xpc_object_t xpc_data_create_with_dispatch_data(dispatch_data_t ddata);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL1
size_t xpc_data_get_length(xpc_object_t xdata);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL1
const void *xpc_data_get_bytes_ptr(xpc_object_t xdata);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL1 XPC_NONNULL2
size_t xpc_data_get_bytes(xpc_object_t xdata, void *buffer, size_t off, size_t length);

/* String objects (UTF-8). */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL1
xpc_object_t xpc_string_create(const char *string);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL1 XPC_PRINTF(1, 2)
xpc_object_t xpc_string_create_with_format(const char *fmt, ...);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL1 XPC_PRINTF(1, 0)
xpc_object_t xpc_string_create_with_format_and_arguments(const char *fmt, va_list ap);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL1
size_t xpc_string_get_length(xpc_object_t xstring);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL1
const char *xpc_string_get_string_ptr(xpc_object_t xstring);

/* UUID objects. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL1
xpc_object_t xpc_uuid_create(const uuid_t uuid);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
const uint8_t *xpc_uuid_get_bytes(xpc_object_t xuuid);

/* File descriptor objects. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_fd_create(int fd);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
int xpc_fd_dup(xpc_object_t xfd);

/* Shared memory objects. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL1
xpc_object_t xpc_shmem_create(void *region, size_t length);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
size_t xpc_shmem_map(xpc_object_t xshmem, void **region);

/* Array objects. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_array_create(const xpc_object_t *objects, size_t count);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL3
void xpc_array_set_value(xpc_object_t xarray, size_t index, xpc_object_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2
void xpc_array_append_value(xpc_object_t xarray, xpc_object_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
size_t xpc_array_get_count(xpc_object_t xarray);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
xpc_object_t xpc_array_get_value(xpc_object_t xarray, size_t index);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
bool xpc_array_apply(xpc_object_t xarray, xpc_array_applier_t applier);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1
void xpc_array_set_bool(xpc_object_t xarray, size_t index, bool value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1
void xpc_array_set_int64(xpc_object_t xarray, size_t index, int64_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1
void xpc_array_set_uint64(xpc_object_t xarray, size_t index, uint64_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1
void xpc_array_set_double(xpc_object_t xarray, size_t index, double value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1
void xpc_array_set_date(xpc_object_t xarray, size_t index, int64_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL3
void xpc_array_set_data(xpc_object_t xarray, size_t index, const void *bytes, size_t length);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL3
void xpc_array_set_string(xpc_object_t xarray, size_t index, const char *string);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL3
void xpc_array_set_uuid(xpc_object_t xarray, size_t index, const uuid_t uuid);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1
void xpc_array_set_fd(xpc_object_t xarray, size_t index, int fd);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL3
void xpc_array_set_connection(xpc_object_t xarray, size_t index, xpc_connection_t connection);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
bool xpc_array_get_bool(xpc_object_t xarray, size_t index);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
int64_t xpc_array_get_int64(xpc_object_t xarray, size_t index);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
uint64_t xpc_array_get_uint64(xpc_object_t xarray, size_t index);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
double xpc_array_get_double(xpc_object_t xarray, size_t index);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
int64_t xpc_array_get_date(xpc_object_t xarray, size_t index);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL1
const void *xpc_array_get_data(xpc_object_t xarray, size_t index, size_t *length);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
const char *xpc_array_get_string(xpc_object_t xarray, size_t index);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
const uint8_t *xpc_array_get_uuid(xpc_object_t xarray, size_t index);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
int xpc_array_dup_fd(xpc_object_t xarray, size_t index);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL_ALL
xpc_connection_t xpc_array_create_connection(xpc_object_t xarray, size_t index);

/* Dictionary objects. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT
xpc_object_t xpc_dictionary_create(const char * const *keys, const xpc_object_t *values, size_t count);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL_ALL
xpc_object_t xpc_dictionary_create_reply(xpc_object_t original);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2
void xpc_dictionary_set_value(xpc_object_t xdict, const char *key, xpc_object_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
xpc_object_t xpc_dictionary_get_value(xpc_object_t xdict, const char *key);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
size_t xpc_dictionary_get_count(xpc_object_t xdict);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL_ALL
bool xpc_dictionary_apply(xpc_object_t xdict, xpc_dictionary_applier_t applier);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
xpc_connection_t xpc_dictionary_get_remote_connection(xpc_object_t xdict);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2
void xpc_dictionary_set_bool(xpc_object_t xdict, const char *key, bool value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2
void xpc_dictionary_set_int64(xpc_object_t xdict, const char *key, int64_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2
void xpc_dictionary_set_uint64(xpc_object_t xdict, const char *key, uint64_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2
void xpc_dictionary_set_double(xpc_object_t xdict, const char *key, double value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2
void xpc_dictionary_set_date(xpc_object_t xdict, const char *key, int64_t value);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2 XPC_NONNULL3
void xpc_dictionary_set_data(xpc_object_t xdict, const char *key, const void *bytes, size_t length);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2 XPC_NONNULL3
void xpc_dictionary_set_string(xpc_object_t xdict, const char *key, const char *string);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2 XPC_NONNULL3
void xpc_dictionary_set_uuid(xpc_object_t xdict, const char *key, const uuid_t uuid);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2
void xpc_dictionary_set_fd(xpc_object_t xdict, const char *key, int fd);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL2 XPC_NONNULL3
void xpc_dictionary_set_connection(xpc_object_t xdict, const char *key, xpc_connection_t connection);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
bool xpc_dictionary_get_bool(xpc_object_t xdict, const char *key);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
int64_t xpc_dictionary_get_int64(xpc_object_t xdict, const char *key);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
uint64_t xpc_dictionary_get_uint64(xpc_object_t xdict, const char *key);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
double xpc_dictionary_get_double(xpc_object_t xdict, const char *key);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
int64_t xpc_dictionary_get_date(xpc_object_t xdict, const char *key);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL1
const void *xpc_dictionary_get_data(xpc_object_t xdict, const char *key, size_t *length);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
const char *xpc_dictionary_get_string(xpc_object_t xdict, const char *key);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL1 XPC_NONNULL2
const uint8_t *xpc_dictionary_get_uuid(xpc_object_t xdict, const char *key);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_WARN_RESULT XPC_NONNULL_ALL
int xpc_dictionary_dup_fd(xpc_object_t xdict, const char *key);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_MALLOC XPC_RETURNS_RETAINED XPC_WARN_RESULT XPC_NONNULL_ALL
xpc_connection_t xpc_dictionary_create_connection(xpc_object_t xdict, const char *key);

/* Services. xpc_main starts the service, and does not return. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NORETURN XPC_NONNULL1
void xpc_main(xpc_connection_handler_t handler);

/* A transaction stops the system from ending the service while it
 * does work. */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT
void xpc_transaction_begin(void);
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT
void xpc_transaction_end(void);

/* Get the events of the event stream STREAM (from the LaunchEvents
 * key of the launchd property list). */
__OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0) XPC_EXPORT XPC_NONNULL1 XPC_NONNULL3
void xpc_set_event_stream_handler(const char *stream, dispatch_queue_t targetq, xpc_handler_t handler);

__END_DECLS

#endif /* __XPC_H__ */
