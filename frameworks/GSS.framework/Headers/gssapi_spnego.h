/*
 * gssapi_spnego.h: the SPNEGO mechanism of the GSS framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from RFC 2744 and the published GSS documentation.
 */
#ifndef GSSAPI_SPNEGO_H_
#define GSSAPI_SPNEGO_H_

#include <GSS/gssapi.h>

GSSAPI_CPP_START

/* The macros of this mechanism. */
#define GSS_SPNEGO_MECHANISM (&__gss_spnego_mechanism_oid_desc)
#define gss_mech_spnego GSS_SPNEGO_MECHANISM

/* The object identifier variables that the macros above point to. */
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_spnego_mechanism_oid_desc;


GSSAPI_CPP_END

#endif /* GSSAPI_SPNEGO_H_ */
