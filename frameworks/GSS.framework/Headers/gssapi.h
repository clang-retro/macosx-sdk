/*
 * gssapi.h: the Generic Security Service API (RFC 2743, RFC 2744)
 * of the GSS framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from RFC 2744 and the published GSS documentation.
 */
#ifndef GSSAPI_GSSAPI_H_
#define GSSAPI_GSSAPI_H_

#include <stdint.h>
#include <sys/types.h>
#include <CoreFoundation/CoreFoundation.h>

/* The empty export macros, and the macros that open and close the C++ linkage block. */
#define GSSAPI_LIB_FUNCTION
#define GSSAPI_LIB_CALL
#define GSSAPI_LIB_VARIABLE
#ifdef __cplusplus
#define GSSAPI_CPP_START extern "C" {
#define GSSAPI_CPP_END }
#else
#define GSSAPI_CPP_START
#define GSSAPI_CPP_END
#endif

/* Mark a function that a program must not use in new code. */
#define GSSAPI_DEPRECATED __attribute__((deprecated))

GSSAPI_CPP_START

#pragma pack(push, 2)

/* The integer types of the API. */
typedef uint32_t gss_uint32;
typedef uint32_t OM_uint32;
typedef uint64_t OM_uint64;

/* An object identifier: LENGTH bytes of DER encoding at ELEMENTS. */
typedef struct gss_OID_desc_struct {
	OM_uint32 length;
	void *elements;
} gss_OID_desc;
typedef struct gss_OID_desc_struct *gss_OID;

/* A set of COUNT object identifiers. */
typedef struct gss_OID_set_desc_struct {
	size_t count;
	gss_OID elements;
} gss_OID_set_desc;
typedef struct gss_OID_set_desc_struct *gss_OID_set;

/* The usage of a credential (GSS_C_BOTH, GSS_C_INITIATE or GSS_C_ACCEPT). */
typedef int gss_cred_usage_t;

/* The opaque handles of names, credentials and security contexts. */
typedef struct gss_cred_id_t_desc_struct *gss_cred_id_t;
typedef struct gss_ctx_id_t_desc_struct *gss_ctx_id_t;
typedef struct gss_name_t_desc_struct *gss_name_t;

/* A buffer: LENGTH bytes at VALUE. */
typedef struct gss_buffer_desc_struct {
	size_t length;
	void *value;
} gss_buffer_desc;
typedef struct gss_buffer_desc_struct *gss_buffer_t;

/* The channel bindings of a security context. */
typedef struct gss_channel_bindings_struct {
	OM_uint32 initiator_addrtype;
	gss_buffer_desc initiator_address;
	OM_uint32 acceptor_addrtype;
	gss_buffer_desc acceptor_address;
	gss_buffer_desc application_data;
};
typedef struct gss_channel_bindings_struct *gss_channel_bindings_t;

/* A set of COUNT buffers. */
typedef struct gss_buffer_set_desc_struct {
	size_t count;
	gss_buffer_desc *elements;
} gss_buffer_set_desc;
typedef struct gss_buffer_set_desc_struct *gss_buffer_set_t;

/* A buffer of a vector of buffers, and its type. */
typedef struct gss_iov_buffer_desc_struct {
	OM_uint32 type;
	gss_buffer_desc buffer;
} gss_iov_buffer_desc;
typedef struct gss_iov_buffer_desc_struct *gss_iov_buffer_t;

/* The quality of protection, the status identifier and the authentication identity. */
typedef OM_uint32 gss_qop_t;
typedef OM_uint32 *gss_status_id_t;
typedef struct gss_auth_identity *gss_auth_identity_t;

#pragma pack(pop)

/* The flags, the credential usages, the status types, the address families and the empty values. */
#define GSS_CALLING_ERROR(x) (x & (GSS_C_CALLING_ERROR_MASK << GSS_C_CALLING_ERROR_OFFSET))
#define GSS_C_ACCEPT 2
#define GSS_C_AF_APPLETALK 16
#define GSS_C_AF_BSC 17
#define GSS_C_AF_CCITT 10
#define GSS_C_AF_CHAOS 5
#define GSS_C_AF_DATAKIT 9
#define GSS_C_AF_DECnet 12
#define GSS_C_AF_DLI 13
#define GSS_C_AF_DSS 18
#define GSS_C_AF_ECMA 8
#define GSS_C_AF_HYLINK 15
#define GSS_C_AF_IMPLINK 3
#define GSS_C_AF_INET 2
#define GSS_C_AF_INET6 24
#define GSS_C_AF_LAT 14
#define GSS_C_AF_LOCAL 1
#define GSS_C_AF_NBS 7
#define GSS_C_AF_NS 6
#define GSS_C_AF_NULLADDR 255
#define GSS_C_AF_OSI 19
#define GSS_C_AF_PUP 4
#define GSS_C_AF_SNA 11
#define GSS_C_AF_UNSPEC 0
#define GSS_C_AF_X25 21
#define GSS_C_ANON_FLAG 64
#define GSS_C_BOTH 0
#define GSS_C_CALLING_ERROR_MASK 0377ul
#define GSS_C_CALLING_ERROR_OFFSET 24
#define GSS_C_CONF_FLAG 16
#define GSS_C_CRED_NO_UI 0x10000
#define GSS_C_DCE_STYLE 4096
#define GSS_C_DELEG_FLAG 1
#define GSS_C_DELEG_POLICY_FLAG 32768
#define GSS_C_EMPTY_BUFFER {0, NULL}
#define GSS_C_EXTENDED_ERROR_FLAG 16384
#define GSS_C_GSS_CODE 1
#define GSS_C_IDENTIFY_FLAG 8192
#define GSS_C_INDEFINITE 0xfffffffful
#define GSS_C_INITIATE 1
#define GSS_C_INQ_SSPI_SESSION_KEY (&__gss_c_inq_sspi_session_key_oid_desc)
#define GSS_C_INQ_WIN2K_PAC_X (&__gss_c_inq_win2k_pac_x_oid_desc)
#define GSS_C_INTEG_FLAG 32
#define GSS_C_MECH_CODE 2
#define GSS_C_MUTUAL_FLAG 2
#define GSS_C_NO_BUFFER ((gss_buffer_t) 0)
#define GSS_C_NO_BUFFER_SET ((gss_buffer_set_t) 0)
#define GSS_C_NO_CHANNEL_BINDINGS ((gss_channel_bindings_t) 0)
#define GSS_C_NO_CONTEXT ((gss_ctx_id_t) 0)
#define GSS_C_NO_CREDENTIAL ((gss_cred_id_t) 0)
#define GSS_C_NO_IOV_BUFFER ((gss_iov_buffer_t)0)
#define GSS_C_NO_NAME ((gss_name_t) 0)
#define GSS_C_NO_OID ((gss_OID) 0)
#define GSS_C_NO_OID_SET ((gss_OID_set) 0)
#define GSS_C_NT_ANONYMOUS (&__gss_c_nt_anonymous_oid_desc)
#define GSS_C_NT_DN (&__gss_c_nt_dn_oid_desc)
#define GSS_C_NT_EXPORT_NAME (&__gss_c_nt_export_name_oid_desc)
#define GSS_C_NT_HOSTBASED_SERVICE (&__gss_c_nt_hostbased_service_oid_desc)
#define GSS_C_NT_HOSTBASED_SERVICE_X (&__gss_c_nt_hostbased_service_x_oid_desc)
#define GSS_C_NT_MACHINE_UID_NAME (&__gss_c_nt_machine_uid_name_oid_desc)
#define GSS_C_NT_STRING_UID_NAME (&__gss_c_nt_string_uid_name_oid_desc)
#define GSS_C_NT_USER_NAME (&__gss_c_nt_user_name_oid_desc)
#define GSS_C_NULL_OID GSS_C_NO_OID
#define GSS_C_NULL_OID_SET GSS_C_NO_OID_SET
#define GSS_C_OPTION_MASK 0xffff
#define GSS_C_PRF_KEY_FULL 0
#define GSS_C_PRF_KEY_PARTIAL 1
#define GSS_C_PROT_READY_FLAG 128
#define GSS_C_QOP_DEFAULT 0
#define GSS_C_REPLAY_FLAG 4
#define GSS_C_ROUTINE_ERROR_MASK 0377ul
#define GSS_C_ROUTINE_ERROR_OFFSET 16
#define GSS_C_SEQUENCE_FLAG 8
#define GSS_C_SUPPLEMENTARY_MASK 0177777ul
#define GSS_C_SUPPLEMENTARY_OFFSET 0
#define GSS_C_TRANS_FLAG 256
#define GSS_ERROR(x) (x & ((GSS_C_CALLING_ERROR_MASK << GSS_C_CALLING_ERROR_OFFSET) | (GSS_C_ROUTINE_ERROR_MASK << GSS_C_ROUTINE_ERROR_OFFSET)))
#define GSS_IOV_BUFFER_FLAGS(_t) ((_t) & GSS_IOV_BUFFER_TYPE_FLAG_MASK)
#define GSS_IOV_BUFFER_TYPE(_t) ((_t) & ~GSS_IOV_BUFFER_TYPE_FLAG_MASK)
#define GSS_IOV_BUFFER_TYPE_DATA 1
#define GSS_IOV_BUFFER_TYPE_EMPTY 0
#define GSS_IOV_BUFFER_TYPE_FLAG_ALLOCATE 0x00010000
#define GSS_IOV_BUFFER_TYPE_FLAG_ALLOCATED 0x00020000
#define GSS_IOV_BUFFER_TYPE_FLAG_MASK 0xffff0000
#define GSS_IOV_BUFFER_TYPE_HEADER 2
#define GSS_IOV_BUFFER_TYPE_MECH_PARAMS 3
#define GSS_IOV_BUFFER_TYPE_PADDING 9
#define GSS_IOV_BUFFER_TYPE_SIGN_ONLY 11
#define GSS_IOV_BUFFER_TYPE_STREAM 10
#define GSS_IOV_BUFFER_TYPE_TRAILER 7
#define GSS_ROUTINE_ERROR(x) (x & (GSS_C_ROUTINE_ERROR_MASK << GSS_C_ROUTINE_ERROR_OFFSET))
#define GSS_SASL_DIGEST_MD5_MECHANISM (&__gss_sasl_digest_md5_mechanism_oid_desc)
#define GSS_SUPPLEMENTARY_INFO(x) (x & (GSS_C_SUPPLEMENTARY_MASK << GSS_C_SUPPLEMENTARY_OFFSET))
#define kGSSCredentialUsage CFSTR("kGSSCredentialUsage")
#define kGSSICCertificate CFSTR("kGSSICCertificate")
#define kGSSICPassword CFSTR("kGSSICPassword")
#define kGSS_C_ACCEPT CFSTR("kGSS_C_ACCEPT")
#define kGSS_C_BOTH CFSTR("kGSS_C_BOTH")
#define kGSS_C_INITIATE CFSTR("kGSS_C_INITIATE")
#define GSS_S_BAD_BINDINGS (4ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_BAD_MECH (1ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_BAD_MIC GSS_S_BAD_SIG
#define GSS_S_BAD_NAME (2ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_BAD_NAMETYPE (3ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_BAD_QOP (14ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_BAD_SIG (6ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_BAD_STATUS (5ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_CALL_BAD_STRUCTURE (3ul << GSS_C_CALLING_ERROR_OFFSET)
#define GSS_S_CALL_INACCESSIBLE_READ (1ul << GSS_C_CALLING_ERROR_OFFSET)
#define GSS_S_CALL_INACCESSIBLE_WRITE (2ul << GSS_C_CALLING_ERROR_OFFSET)
#define GSS_S_COMPLETE 0
#define GSS_S_CONTEXT_EXPIRED (12ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_CONTINUE_NEEDED (1ul << (GSS_C_SUPPLEMENTARY_OFFSET + 0))
#define GSS_S_CREDENTIALS_EXPIRED (11ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_DEFECTIVE_CREDENTIAL (10ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_DEFECTIVE_TOKEN (9ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_DUPLICATE_ELEMENT (17ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_DUPLICATE_TOKEN (1ul << (GSS_C_SUPPLEMENTARY_OFFSET + 1))
#define GSS_S_FAILURE (13ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_GAP_TOKEN (1ul << (GSS_C_SUPPLEMENTARY_OFFSET + 4))
#define GSS_S_NAME_NOT_MN (18ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_NO_CONTEXT (8ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_NO_CRED (7ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_OLD_TOKEN (1ul << (GSS_C_SUPPLEMENTARY_OFFSET + 2))
#define GSS_S_UNAUTHORIZED (15ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_UNAVAILABLE (16ul << GSS_C_ROUTINE_ERROR_OFFSET)
#define GSS_S_UNSEQ_TOKEN (1ul << (GSS_C_SUPPLEMENTARY_OFFSET + 3))

/* The object identifier variables that the macros above point to. */
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_inq_sspi_session_key_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_inq_win2k_pac_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_nt_anonymous_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_nt_dn_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_nt_export_name_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_nt_hostbased_service_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_nt_hostbased_service_x_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_nt_machine_uid_name_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_nt_string_uid_name_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_c_nt_user_name_oid_desc;
extern GSSAPI_LIB_VARIABLE gss_OID_desc __gss_sasl_digest_md5_mechanism_oid_desc;

/* Get an initial credential with the attributes of a dictionary (an Apple addition). */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_aapl_initial_cred(const gss_name_t desired_name,
	const gss_OID desired_mech,
	CFDictionaryRef attributes,
	gss_cred_id_t *output_cred_handle,
	CFErrorRef *error);

/* Accept a security context that a peer starts. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_accept_sec_context(OM_uint32 *minor_status,
	gss_ctx_id_t *context_handle,
	const gss_cred_id_t acceptor_cred_handle,
	const gss_buffer_t input_token,
	const gss_channel_bindings_t chan_bindings,
	gss_name_t *src_name,
	gss_OID *mech_type,
	gss_buffer_t output_token,
	OM_uint32 *ret_flags,
	OM_uint32 *time_rec,
	gss_cred_id_t *delegated_cred_handle);

/* Get a credential handle for a name. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_acquire_cred(OM_uint32 *minor_status,
	const gss_name_t desired_name,
	OM_uint32 time_req,
	const gss_OID_set desired_mechs,
	gss_cred_usage_t cred_usage,
	gss_cred_id_t *output_cred_handle,
	gss_OID_set *actual_mechs,
	OM_uint32 *time_rec);

/* Add a copy of a buffer to a buffer set. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_add_buffer_set_member(OM_uint32 *minor_status,
	const gss_buffer_t member_buffer,
	gss_buffer_set_t *buffer_set);

/* Add a credential element to a credential. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_add_cred(OM_uint32 *minor_status,
	const gss_cred_id_t input_cred_handle,
	const gss_name_t desired_name,
	const gss_OID desired_mech,
	gss_cred_usage_t cred_usage,
	OM_uint32 initiator_time_req,
	OM_uint32 acceptor_time_req,
	gss_cred_id_t *output_cred_handle,
	gss_OID_set *actual_mechs,
	OM_uint32 *initiator_time_rec,
	OM_uint32 *acceptor_time_rec);

/* Add an object identifier to a set. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_add_oid_set_member(OM_uint32 *minor_status,
	const gss_OID member_oid,
	gss_OID_set *oid_set);

/* Make the mechanism name of a name. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_canonicalize_name(OM_uint32 *minor_status,
	const gss_name_t input_name,
	const gss_OID mech_type,
	gss_name_t *output_name);

/* Compare two names. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_compare_name(OM_uint32 *minor_status,
	const gss_name_t name1,
	const gss_name_t name2,
	int *name_equal);

/* Return the time that a security context stays valid. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_context_time(OM_uint32 *minor_status,
	const gss_ctx_id_t context_handle,
	OM_uint32 *time_rec);

/* Make an empty buffer set. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_create_empty_buffer_set(OM_uint32 *minor_status,
	gss_buffer_set_t *buffer_set);

/* Make an empty set of object identifiers. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_create_empty_oid_set(OM_uint32 *minor_status,
	gss_OID_set *oid_set);

/* Delete a security context. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_delete_sec_context(OM_uint32 *minor_status,
	gss_ctx_id_t *context_handle,
	gss_buffer_t output_token);

/* Destroy a credential and release its handle (an Apple addition). */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_destroy_cred(OM_uint32 *minor_status,
	gss_cred_id_t *cred_handle);

/* Make the text form of a name. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_display_name(OM_uint32 *minor_status,
	const gss_name_t input_name,
	gss_buffer_t output_name_buffer,
	gss_OID *output_name_type);

/* Make the text of a status code. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_display_status(OM_uint32 *minor_status,
	OM_uint32 status_value,
	int status_type,
	const gss_OID mech_type,
	OM_uint32 *message_context,
	gss_buffer_t status_string);

/* Make a copy of a name. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_duplicate_name(OM_uint32 *minor_status,
	const gss_name_t src_name,
	gss_name_t *dest_name);

/* Make a copy of an object identifier. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_duplicate_oid(OM_uint32 *minor_status,
	gss_OID src_oid,
	gss_OID *dest_oid);

/* Make the flat form of a mechanism name. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_export_name(OM_uint32 *minor_status,
	const gss_name_t input_name,
	gss_buffer_t exported_name);

/* Move a security context to another process. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_export_sec_context(OM_uint32 *minor_status,
	gss_ctx_id_t *context_handle,
	gss_buffer_t interprocess_token);

/* Make the integrity check token of a message. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_get_mic(OM_uint32 *minor_status,
	const gss_ctx_id_t context_handle,
	gss_qop_t qop_req,
	const gss_buffer_t message_buffer,
	gss_buffer_t message_token);

/* Make a name from its text form. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_import_name(OM_uint32 *minor_status,
	const gss_buffer_t input_name_buffer,
	const gss_OID input_name_type,
	gss_name_t *output_name);

/* Get a security context that another process exported. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_import_sec_context(OM_uint32 *minor_status,
	const gss_buffer_t interprocess_token,
	gss_ctx_id_t *context_handle);

/* Return the mechanisms that the system supports. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_indicate_mechs(OM_uint32 *minor_status,
	gss_OID_set *mech_set);

/* Start a security context with a peer. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_init_sec_context(OM_uint32 *minor_status,
	const gss_cred_id_t initiator_cred_handle,
	gss_ctx_id_t *context_handle,
	const gss_name_t target_name,
	const gss_OID mech_type,
	OM_uint32 req_flags,
	OM_uint32 time_req,
	const gss_channel_bindings_t input_chan_bindings,
	const gss_buffer_t input_token,
	gss_OID *actual_mech_type,
	gss_buffer_t output_token,
	OM_uint32 *ret_flags,
	OM_uint32 *time_rec);

/* Return data about a security context. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_inquire_context(OM_uint32 *minor_status,
	const gss_ctx_id_t context_handle,
	gss_name_t *src_name,
	gss_name_t *targ_name,
	OM_uint32 *lifetime_rec,
	gss_OID *mech_type,
	OM_uint32 *ctx_flags,
	int *locally_initiated,
	int *open_context);

/* Return data about a credential. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_inquire_cred(OM_uint32 *minor_status,
	const gss_cred_id_t cred_handle,
	gss_name_t *name,
	OM_uint32 *lifetime,
	gss_cred_usage_t *cred_usage,
	gss_OID_set *mechanisms);

/* Return data about a credential for a mechanism. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_inquire_cred_by_mech(OM_uint32 *minor_status,
	const gss_cred_id_t cred_handle,
	const gss_OID mech_type,
	gss_name_t *name,
	OM_uint32 *initiator_lifetime,
	OM_uint32 *acceptor_lifetime,
	gss_cred_usage_t *cred_usage);

/* Return the data of a credential that an object identifier selects. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_inquire_cred_by_oid(OM_uint32 *minor_status,
	const gss_cred_id_t cred_handle,
	const gss_OID desired_object,
	gss_buffer_set_t *data_set);

/* Return the mechanisms that support a name. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_inquire_mechs_for_name(OM_uint32 *minor_status,
	const gss_name_t input_name,
	gss_OID_set *mech_types);

/* Return the name types of a mechanism. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_inquire_names_for_mech(OM_uint32 *minor_status,
	const gss_OID mechanism,
	gss_OID_set *name_types);

/* Return the data of a security context that an object identifier selects. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_inquire_sec_context_by_oid(OM_uint32 *minor_status,
	const gss_ctx_id_t context_handle,
	const gss_OID desired_object,
	gss_buffer_set_t *data_set);

/* Call a block for each credential of a mechanism (an Apple addition). */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_iter_creds(OM_uint32 *min_stat,
	OM_uint32 flags,
	gss_OID mech,
	void (^useriter)(gss_OID, gss_cred_id_t));

/* Call a function for each credential of a mechanism (an Apple addition). */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_iter_creds_f(OM_uint32 *min_stat,
	OM_uint32 flags,
	gss_OID mech,
	void *userctx,
	void (*useriter)(void *, gss_OID, gss_cred_id_t));

/* Return non-zero when two object identifiers are equal. */
GSSAPI_LIB_FUNCTION int GSSAPI_LIB_CALL
gss_oid_equal(const gss_OID a,
	const gss_OID b);

/* Make the text form of an object identifier. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_oid_to_str(OM_uint32 *minor_status,
	gss_OID oid,
	gss_buffer_t oid_str);

/* Give a context token to a security context. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_process_context_token(OM_uint32 *minor_status,
	const gss_ctx_id_t context_handle,
	const gss_buffer_t token_buffer);

/* Make pseudo-random data from the key of a security context. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_pseudo_random(OM_uint32 *minor_status,
	gss_ctx_id_t context,
	int prf_key,
	const gss_buffer_t prf_in,
	ssize_t desired_output_len,
	gss_buffer_t prf_out);

/* Release the storage of a buffer. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_release_buffer(OM_uint32 *minor_status,
	gss_buffer_t buffer);

/* Release a buffer set. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_release_buffer_set(OM_uint32 *minor_status,
	gss_buffer_set_t *buffer_set);

/* Release a credential handle. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_release_cred(OM_uint32 *minor_status,
	gss_cred_id_t *cred_handle);

/* Release a name. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_release_name(OM_uint32 *minor_status,
	gss_name_t *input_name);

/* Release an object identifier. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_release_oid(OM_uint32 *minor_status,
	gss_OID *oid);

/* Release a set of object identifiers. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_release_oid_set(OM_uint32 *minor_status,
	gss_OID_set *set);

/* Do not use: the old name of gss_wrap. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_seal(OM_uint32 *minor_status,
	gss_ctx_id_t context_handle,
	int conf_req_flag,
	int qop_req,
	gss_buffer_t input_message_buffer,
	int *conf_state,
	gss_buffer_t output_message_buffer) GSSAPI_DEPRECATED;

/* Set an option of a credential. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_set_cred_option(OM_uint32 *minor_status,
	gss_cred_id_t *cred_handle,
	const gss_OID object,
	const gss_buffer_t value);

/* Set an option of a security context. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_set_sec_context_option(OM_uint32 *minor_status,
	gss_ctx_id_t *context_handle,
	const gss_OID object,
	const gss_buffer_t value);

/* Do not use: the old name of gss_get_mic. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_sign(OM_uint32 *minor_status,
	gss_ctx_id_t context_handle,
	int qop_req,
	gss_buffer_t message_buffer,
	gss_buffer_t message_token) GSSAPI_DEPRECATED;

/* Store a credential in the default credential store. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_store_cred(OM_uint32 *minor_status,
	gss_cred_id_t input_cred_handle,
	gss_cred_usage_t cred_usage,
	const gss_OID desired_mech,
	OM_uint32 overwrite_cred,
	OM_uint32 default_cred,
	gss_OID_set *elements_stored,
	gss_cred_usage_t *cred_usage_stored);

/* Tell if a set holds an object identifier. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_test_oid_set_member(OM_uint32 *minor_status,
	const gss_OID member,
	const gss_OID_set set,
	int *present);

/* Do not use: the old name of gss_unwrap. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_unseal(OM_uint32 *minor_status,
	gss_ctx_id_t context_handle,
	gss_buffer_t input_message_buffer,
	gss_buffer_t output_message_buffer,
	int *conf_state,
	int *qop_state) GSSAPI_DEPRECATED;

/* Check and decrypt a message that gss_wrap made. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_unwrap(OM_uint32 *minor_status,
	const gss_ctx_id_t context_handle,
	const gss_buffer_t input_message_buffer,
	gss_buffer_t output_message_buffer,
	int *conf_state,
	gss_qop_t *qop_state);

/* Do not use: the old name of gss_verify_mic. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_verify(OM_uint32 *minor_status,
	gss_ctx_id_t context_handle,
	gss_buffer_t message_buffer,
	gss_buffer_t token_buffer,
	int *qop_state) GSSAPI_DEPRECATED;

/* Check the integrity check token of a message. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_verify_mic(OM_uint32 *minor_status,
	const gss_ctx_id_t context_handle,
	const gss_buffer_t message_buffer,
	const gss_buffer_t token_buffer,
	gss_qop_t *qop_state);

/* Add an integrity check to a message and encrypt it. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_wrap(OM_uint32 *minor_status,
	const gss_ctx_id_t context_handle,
	int conf_req_flag,
	gss_qop_t qop_req,
	const gss_buffer_t input_message_buffer,
	int *conf_state,
	gss_buffer_t output_message_buffer);

/* Return the largest message that gss_wrap can wrap into a token of a size. */
GSSAPI_LIB_FUNCTION OM_uint32 GSSAPI_LIB_CALL
gss_wrap_size_limit(OM_uint32 *minor_status,
	const gss_ctx_id_t context_handle,
	int conf_req_flag,
	gss_qop_t qop_req,
	OM_uint32 req_output_size,
	OM_uint32 *max_input_size);

GSSAPI_CPP_END

#endif /* GSSAPI_GSSAPI_H_ */
