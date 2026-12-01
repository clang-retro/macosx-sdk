/*
 * gssapi_netlogon.h: the Netlogon mechanism of the GSS framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from RFC 2744 and the published GSS documentation.
 */
#ifndef GSSAPI_NETLOGON_H_
#define GSSAPI_NETLOGON_H_

#include <GSS/gssapi.h>

GSSAPI_CPP_START

/* The macros of this mechanism. */
#define GSS_NETLOGON_MECHANISM (&__gss_netlogon_mechanism_oid_desc)
#define GSS_NETLOGON_NT_NETBIOS_DNS_NAME (&__gss_netlogon_nt_netbios_dns_name_oid_desc)
#define GSS_NETLOGON_SET_SESSION_KEY_X (&__gss_netlogon_set_session_key_x_oid_desc)
#define GSS_NETLOGON_SET_SIGN_ALGORITHM_X (&__gss_netlogon_set_sign_algorithm_x_oid_desc)

/* The object identifier variables that the macros above point to. */
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_netlogon_mechanism_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_netlogon_nt_netbios_dns_name_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_netlogon_set_session_key_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_netlogon_set_sign_algorithm_x_oid_desc;


GSSAPI_CPP_END

#endif /* GSSAPI_NETLOGON_H_ */
