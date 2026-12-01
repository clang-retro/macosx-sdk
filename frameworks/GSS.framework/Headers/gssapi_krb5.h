/*
 * gssapi_krb5.h: the Kerberos 5 mechanism of the GSS framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from RFC 2744 and the published GSS documentation.
 */
#ifndef GSSAPI_KRB5_H_
#define GSSAPI_KRB5_H_

#include <GSS/gssapi.h>

GSSAPI_CPP_START

/* An opaque Kerberos credential cache (see Kerberos/krb5.h). */
struct krb5_ccache_data;

/* A key of a lucid context: its encryption type, LENGTH and the bytes at DATA. */
typedef struct gss_krb5_lucid_key {
	OM_uint32 type;
	OM_uint32 length;
	void *data;
} gss_krb5_lucid_key_t;

/* The keys of a context that uses the RFC 1964 protocol. */
typedef struct gss_krb5_rfc1964_keydata {
	OM_uint32 sign_alg;
	OM_uint32 seal_alg;
	gss_krb5_lucid_key_t ctx_key;
} gss_krb5_rfc1964_keydata_t;

/* The keys of a context that uses the RFC 4121 (CFX) protocol. */
typedef struct gss_krb5_cfx_keydata {
	OM_uint32 have_acceptor_subkey;
	gss_krb5_lucid_key_t ctx_key;
	gss_krb5_lucid_key_t acceptor_subkey;
} gss_krb5_cfx_keydata_t;

/* Version 1 of the data that gss_krb5_export_lucid_sec_context gives. */
typedef struct gss_krb5_lucid_context_v1 {
	OM_uint32 version;
	OM_uint32 initiate;
	OM_uint32 endtime;
	OM_uint64 send_seq;
	OM_uint64 recv_seq;
	OM_uint32 protocol;
	gss_krb5_rfc1964_keydata_t rfc1964_kd;
	gss_krb5_cfx_keydata_t cfx_kd;
} gss_krb5_lucid_context_v1_t;

/* The first field of all versions of the lucid context data. */
typedef struct gss_krb5_lucid_context_version {
	OM_uint32 version;
} gss_krb5_lucid_context_version_t;

/* The macros of this mechanism. */
#define GSSKRB5_FUNCTION_DEPRECATED __attribute__((deprecated))
#define GSS_C_PEER_HAS_UPDATED_SPNEGO (&__gss_c_peer_has_updated_spnego_oid_desc)
#define GSS_IAKERB_MECHANISM (&__gss_iakerb_mechanism_oid_desc)
#define GSS_KRB5_CCACHE_NAME_X (&__gss_krb5_ccache_name_x_oid_desc)
#define GSS_KRB5_COMPAT_DES3_MIC_X (&__gss_krb5_compat_des3_mic_x_oid_desc)
#define GSS_KRB5_CONF_C_QOP_DES 0x0100
#define GSS_KRB5_CONF_C_QOP_DES3_KD 0x0200
#define GSS_KRB5_COPY_CCACHE_X (&__gss_krb5_copy_ccache_x_oid_desc)
#define GSS_KRB5_CRED_NO_CI_FLAGS_X (&__gss_krb5_cred_no_ci_flags_x_oid_desc)
#define GSS_KRB5_EXPORT_LUCID_CONTEXT_V1_X (&__gss_krb5_export_lucid_context_v1_x_oid_desc)
#define GSS_KRB5_EXPORT_LUCID_CONTEXT_X (&__gss_krb5_export_lucid_context_x_oid_desc)
#define GSS_KRB5_EXTRACT_AUTHZ_DATA_FROM_SEC_CONTEXT_X (&__gss_krb5_extract_authz_data_from_sec_context_x_oid_desc)
#define GSS_KRB5_GET_ACCEPTOR_SUBKEY_X (&__gss_krb5_get_acceptor_subkey_x_oid_desc)
#define GSS_KRB5_GET_AUTHTIME_X (&__gss_krb5_get_authtime_x_oid_desc)
#define GSS_KRB5_GET_INITIATOR_SUBKEY_X (&__gss_krb5_get_initiator_subkey_x_oid_desc)
#define GSS_KRB5_GET_SERVICE_KEYBLOCK_X (&__gss_krb5_get_service_keyblock_x_oid_desc)
#define GSS_KRB5_GET_SUBKEY_X (&__gss_krb5_get_subkey_x_oid_desc)
#define GSS_KRB5_GET_TIME_OFFSET_X (&__gss_krb5_get_time_offset_x_oid_desc)
#define GSS_KRB5_GET_TKT_FLAGS_X (&__gss_krb5_get_tkt_flags_x_oid_desc)
#define GSS_KRB5_IMPORT_CRED_X (&__gss_krb5_import_cred_x_oid_desc)
#define GSS_KRB5_MECHANISM (&__gss_krb5_mechanism_oid_desc)
#define GSS_KRB5_NT_MACHINE_UID_NAME (&__gss_c_nt_machine_uid_name_oid_desc)
#define GSS_KRB5_NT_PRINCIPAL (&__gss_krb5_nt_principal_oid_desc)
#define GSS_KRB5_NT_PRINCIPAL_NAME (&__gss_krb5_nt_principal_name_oid_desc)
#define GSS_KRB5_NT_PRINCIPAL_NAME_REFERRAL (&__gss_krb5_nt_principal_name_referral_oid_desc)
#define GSS_KRB5_NT_STRING_UID_NAME (&__gss_c_nt_string_uid_name_oid_desc)
#define GSS_KRB5_NT_USER_NAME (&__gss_c_nt_user_name_oid_desc)
#define GSS_KRB5_PLUGIN_REGISTER_X (&__gss_krb5_plugin_register_x_oid_desc)
#define GSS_KRB5_REGISTER_ACCEPTOR_IDENTITY_X (&__gss_krb5_register_acceptor_identity_x_oid_desc)
#define GSS_KRB5_SEND_TO_KDC_X (&__gss_krb5_send_to_kdc_x_oid_desc)
#define GSS_KRB5_SET_ALLOWABLE_ENCTYPES_X (&__gss_krb5_set_allowable_enctypes_x_oid_desc)
#define GSS_KRB5_SET_DEFAULT_REALM_X (&__gss_krb5_set_default_realm_x_oid_desc)
#define GSS_KRB5_SET_DNS_CANONICALIZE_X (&__gss_krb5_set_dns_canonicalize_x_oid_desc)
#define GSS_KRB5_SET_TIME_OFFSET_X (&__gss_krb5_set_time_offset_x_oid_desc)
#define GSS_PKU2U_MECHANISM (&__gss_pku2u_mechanism_oid_desc)
#define gss_krb5_nt_general_name GSS_KRB5_NT_PRINCIPAL_NAME
#define gss_mech_krb5 GSS_KRB5_MECHANISM

/* The object identifier variables that the macros above point to. */
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_peer_has_updated_spnego_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_iakerb_mechanism_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_ccache_name_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_compat_des3_mic_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_copy_ccache_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_cred_no_ci_flags_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_export_lucid_context_v1_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_export_lucid_context_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_extract_authz_data_from_sec_context_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_get_acceptor_subkey_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_get_authtime_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_get_initiator_subkey_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_get_service_keyblock_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_get_subkey_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_get_time_offset_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_get_tkt_flags_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_import_cred_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_mechanism_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_nt_principal_name_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_nt_principal_name_referral_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_nt_principal_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_plugin_register_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_register_acceptor_identity_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_send_to_kdc_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_set_allowable_enctypes_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_set_default_realm_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_set_dns_canonicalize_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_krb5_set_time_offset_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_pku2u_mechanism_oid_desc;

/* Set the name of the Kerberos credential cache that the library uses. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_krb5_ccache_name(OM_uint32 *minor_status,
	const char *name,
	const char **out_name);

/* Copy a credential into a Kerberos credential cache. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_krb5_copy_ccache(OM_uint32 *minor_status,
	gss_cred_id_t cred,
	struct krb5_ccache_data *out);

/* Export the keys and the sequence numbers of a Kerberos security context. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_krb5_export_lucid_sec_context(OM_uint32 *minor_status,
	gss_ctx_id_t *context_handle,
	OM_uint32 version,
	void **kctx);

/* Release the data that gss_krb5_export_lucid_sec_context made. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_krb5_free_lucid_sec_context(OM_uint32 *minor_status,
	void *kctx);

/* Set the encryption types that a credential can use. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_krb5_set_allowable_enctypes(OM_uint32 *minor_status,
	gss_cred_id_t cred,
	OM_uint32 num_enctypes,
	int32_t *enctypes);

/* Get the authorization data of a type from a Kerberos security context. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gsskrb5_extract_authz_data_from_sec_context(OM_uint32 *minor_status,
	gss_ctx_id_t context_handle,
	int ad_type,
	gss_buffer_t ad_data);

/* Set the key table that accepts Kerberos security contexts. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gsskrb5_register_acceptor_identity(const char *identity);

/* Set the key table that accepts Kerberos security contexts (the MIT name). */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
krb5_gss_register_acceptor_identity(const char *identity);

GSSAPI_CPP_END

#endif /* GSSAPI_KRB5_H_ */
