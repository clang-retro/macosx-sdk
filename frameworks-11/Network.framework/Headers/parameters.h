/*
 * parameters.h: the parameters of a connection or a listener: the
 * protocol stack and the rules for the path.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_PARAMETERS_H__
#define __NW_PARAMETERS_H__

#include <Network/protocol_options.h>
#include <Network/endpoint.h>
#include <Network/interface.h>

NW_OBJECT_DECL(nw_parameters);
NW_OBJECT_DECL(nw_protocol_stack);

/* A block that sets up the options of one protocol. */
typedef void (^nw_parameters_configure_protocol_block_t)(nw_protocol_options_t options);
/* Use the default setup, or leave the protocol out. */
extern const nw_parameters_configure_protocol_block_t _nw_parameters_configure_protocol_default_configuration;
extern const nw_parameters_configure_protocol_block_t _nw_parameters_configure_protocol_disable;
#define NW_PARAMETERS_DEFAULT_CONFIGURATION (_nw_parameters_configure_protocol_default_configuration)
#define NW_PARAMETERS_DISABLE_PROTOCOL (_nw_parameters_configure_protocol_disable)

/* The expired DNS answers that a connection can use. */
typedef enum {
	nw_parameters_expired_dns_behavior_default = 0,
	nw_parameters_expired_dns_behavior_allow = 1,
	nw_parameters_expired_dns_behavior_prohibit = 2
} nw_parameters_expired_dns_behavior_t;

/* The multipath mode (MPTCP). */
typedef enum {
	nw_multipath_service_disabled = 0,
	nw_multipath_service_handover = 1,
	nw_multipath_service_interactive = 2,
	nw_multipath_service_aggregate = 3
} nw_multipath_service_t;

__NW_BEGIN
/* TCP, with TLS when CONFIGURE_TLS is not NW_PARAMETERS_DISABLE_PROTOCOL. */
NW_RETURNS_RETAINED nw_parameters_t nw_parameters_create_secure_tcp(nw_parameters_configure_protocol_block_t configure_tls,
                                                                    nw_parameters_configure_protocol_block_t configure_tcp);
NW_RETURNS_RETAINED nw_parameters_t nw_parameters_create_secure_udp(nw_parameters_configure_protocol_block_t configure_dtls,
                                                                    nw_parameters_configure_protocol_block_t configure_udp);
NW_RETURNS_RETAINED nw_parameters_t nw_parameters_create(void);
NW_RETURNS_RETAINED nw_parameters_t nw_parameters_copy(nw_parameters_t parameters);
void nw_parameters_require_interface(nw_parameters_t parameters, nw_interface_t interface);
NW_RETURNS_RETAINED nw_interface_t nw_parameters_copy_required_interface(nw_parameters_t parameters);
void nw_parameters_prohibit_interface(nw_parameters_t parameters, nw_interface_t interface);
void nw_parameters_clear_prohibited_interfaces(nw_parameters_t parameters);
void nw_parameters_set_required_interface_type(nw_parameters_t parameters, nw_interface_type_t interface_type);
nw_interface_type_t nw_parameters_get_required_interface_type(nw_parameters_t parameters);
void nw_parameters_prohibit_interface_type(nw_parameters_t parameters, nw_interface_type_t interface_type);
void nw_parameters_clear_prohibited_interface_types(nw_parameters_t parameters);
void nw_parameters_set_prohibit_expensive(nw_parameters_t parameters, bool prohibit_expensive);
bool nw_parameters_get_prohibit_expensive(nw_parameters_t parameters);
void nw_parameters_set_reuse_local_address(nw_parameters_t parameters, bool reuse_local_address);
bool nw_parameters_get_reuse_local_address(nw_parameters_t parameters);
void nw_parameters_set_local_endpoint(nw_parameters_t parameters, nw_endpoint_t local_endpoint);
NW_RETURNS_RETAINED nw_endpoint_t nw_parameters_copy_local_endpoint(nw_parameters_t parameters);
void nw_parameters_set_include_peer_to_peer(nw_parameters_t parameters, bool include_peer_to_peer);
bool nw_parameters_get_include_peer_to_peer(nw_parameters_t parameters);
void nw_parameters_set_fast_open_enabled(nw_parameters_t parameters, bool fast_open_enabled);
bool nw_parameters_get_fast_open_enabled(nw_parameters_t parameters);
void nw_parameters_set_service_class(nw_parameters_t parameters, nw_service_class_t service_class);
nw_service_class_t nw_parameters_get_service_class(nw_parameters_t parameters);
void nw_parameters_set_multipath_service(nw_parameters_t parameters, nw_multipath_service_t multipath_service);
nw_multipath_service_t nw_parameters_get_multipath_service(nw_parameters_t parameters);
void nw_parameters_set_expired_dns_behavior(nw_parameters_t parameters,
                                            nw_parameters_expired_dns_behavior_t expired_dns_behavior);
nw_parameters_expired_dns_behavior_t nw_parameters_get_expired_dns_behavior(nw_parameters_t parameters);
NW_RETURNS_RETAINED nw_protocol_stack_t nw_parameters_copy_default_protocol_stack(nw_parameters_t parameters);
void nw_protocol_stack_prepend_application_protocol(nw_protocol_stack_t stack, nw_protocol_options_t protocol);
void nw_protocol_stack_clear_application_protocols(nw_protocol_stack_t stack);
NW_RETURNS_RETAINED nw_protocol_options_t nw_protocol_stack_copy_transport_protocol(nw_protocol_stack_t stack);
void nw_protocol_stack_set_transport_protocol(nw_protocol_stack_t stack, nw_protocol_options_t protocol);
NW_RETURNS_RETAINED nw_protocol_options_t nw_protocol_stack_copy_internet_protocol(nw_protocol_stack_t stack);
__NW_END

#endif
