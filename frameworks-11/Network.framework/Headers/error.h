/*
 * error.h: the errors of the Network framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_ERROR_H__
#define __NW_ERROR_H__

#include <Network/object.h>
#include <CoreFoundation/CoreFoundation.h>

NW_OBJECT_DECL(nw_error);

/* The domain of an error. */
typedef enum {
	nw_error_domain_invalid = 0,
	nw_error_domain_posix = 1,
	nw_error_domain_dns = 2,
	nw_error_domain_tls = 3
} nw_error_domain_t;

__NW_BEGIN
nw_error_domain_t nw_error_get_error_domain(nw_error_t error);
int nw_error_get_error_code(nw_error_t error);
/* Returns the error as a CFError. The caller owns the result. */
CFErrorRef nw_error_copy_cf_error(nw_error_t error);
__NW_END

#endif
