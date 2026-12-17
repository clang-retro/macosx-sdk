/*
 * protocol_options.h: the protocols of a connection and their options
 * and metadata: IP, TCP, UDP and TLS. The headers of Apple put each
 * protocol in its own file; those names include this file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_PROTOCOL_OPTIONS_H__
#define __NW_PROTOCOL_OPTIONS_H__

#include <Network/object.h>

NW_OBJECT_DECL(nw_protocol_definition);
NW_OBJECT_DECL(nw_protocol_options);
NW_OBJECT_DECL(nw_protocol_metadata);

/* The IP versions. */
typedef enum {
	nw_ip_version_any = 0,
	nw_ip_version_4 = 4,
	nw_ip_version_6 = 6
} nw_ip_version_t;

/* The ECN flags of an IP packet. */
typedef enum {
	nw_ip_ecn_flag_non_ect = 0,
	nw_ip_ecn_flag_ect_0 = 2,
	nw_ip_ecn_flag_ect_1 = 1,
	nw_ip_ecn_flag_ce = 3
} nw_ip_ecn_flag_t;

/* The service classes of traffic. */
typedef enum {
	nw_service_class_best_effort = 0,
	nw_service_class_background = 1,
	nw_service_class_interactive_video = 2,
	nw_service_class_interactive_voice = 3,
	nw_service_class_responsive_data = 4,
	nw_service_class_signaling = 5
} nw_service_class_t;

__NW_BEGIN
bool nw_protocol_definition_is_equal(nw_protocol_definition_t definition1, nw_protocol_definition_t definition2);
NW_RETURNS_RETAINED nw_protocol_definition_t nw_protocol_options_copy_definition(nw_protocol_options_t options);
NW_RETURNS_RETAINED nw_protocol_definition_t nw_protocol_metadata_copy_definition(nw_protocol_metadata_t metadata);

/* IP. */
NW_RETURNS_RETAINED nw_protocol_definition_t nw_protocol_copy_ip_definition(void);
void nw_ip_options_set_version(nw_protocol_options_t options, nw_ip_version_t version);
void nw_ip_options_set_hop_limit(nw_protocol_options_t options, uint8_t hop_limit);
void nw_ip_options_set_use_minimum_mtu(nw_protocol_options_t options, bool use_minimum_mtu);
void nw_ip_options_set_disable_fragmentation(nw_protocol_options_t options, bool disable_fragmentation);
void nw_ip_options_set_calculate_receive_time(nw_protocol_options_t options, bool calculate_receive_time);
bool nw_protocol_metadata_is_ip(nw_protocol_metadata_t metadata);
NW_RETURNS_RETAINED nw_protocol_metadata_t nw_ip_create_metadata(void);
void nw_ip_metadata_set_ecn_flag(nw_protocol_metadata_t metadata, nw_ip_ecn_flag_t ecn_flag);
nw_ip_ecn_flag_t nw_ip_metadata_get_ecn_flag(nw_protocol_metadata_t metadata);
void nw_ip_metadata_set_service_class(nw_protocol_metadata_t metadata, nw_service_class_t service_class);
nw_service_class_t nw_ip_metadata_get_service_class(nw_protocol_metadata_t metadata);
uint64_t nw_ip_metadata_get_receive_time(nw_protocol_metadata_t metadata);

/* TCP. */
NW_RETURNS_RETAINED nw_protocol_definition_t nw_protocol_copy_tcp_definition(void);
NW_RETURNS_RETAINED nw_protocol_options_t nw_tcp_create_options(void);
void nw_tcp_options_set_no_delay(nw_protocol_options_t options, bool no_delay);
void nw_tcp_options_set_no_push(nw_protocol_options_t options, bool no_push);
void nw_tcp_options_set_no_options(nw_protocol_options_t options, bool no_options);
void nw_tcp_options_set_enable_keepalive(nw_protocol_options_t options, bool enable_keepalive);
void nw_tcp_options_set_keepalive_count(nw_protocol_options_t options, uint32_t keepalive_count);
void nw_tcp_options_set_keepalive_idle_time(nw_protocol_options_t options, uint32_t keepalive_idle_time);
void nw_tcp_options_set_keepalive_interval(nw_protocol_options_t options, uint32_t keepalive_interval);
void nw_tcp_options_set_maximum_segment_size(nw_protocol_options_t options, uint32_t maximum_segment_size);
void nw_tcp_options_set_connection_timeout(nw_protocol_options_t options, uint32_t connection_timeout);
void nw_tcp_options_set_persist_timeout(nw_protocol_options_t options, uint32_t persist_timeout);
void nw_tcp_options_set_retransmit_connection_drop_time(nw_protocol_options_t options, uint32_t connection_drop_time);
void nw_tcp_options_set_retransmit_fin_drop(nw_protocol_options_t options, bool retransmit_fin_drop);
void nw_tcp_options_set_disable_ack_stretching(nw_protocol_options_t options, bool disable_ack_stretching);
void nw_tcp_options_set_enable_fast_open(nw_protocol_options_t options, bool enable_fast_open);
void nw_tcp_options_set_disable_ecn(nw_protocol_options_t options, bool disable_ecn);
bool nw_protocol_metadata_is_tcp(nw_protocol_metadata_t metadata);
uint32_t nw_tcp_get_available_receive_buffer(nw_protocol_metadata_t metadata);
uint32_t nw_tcp_get_available_send_buffer(nw_protocol_metadata_t metadata);

/* UDP. */
NW_RETURNS_RETAINED nw_protocol_definition_t nw_protocol_copy_udp_definition(void);
NW_RETURNS_RETAINED nw_protocol_options_t nw_udp_create_options(void);
void nw_udp_options_set_prefer_no_checksum(nw_protocol_options_t options, bool prefer_no_checksum);
bool nw_protocol_metadata_is_udp(nw_protocol_metadata_t metadata);
NW_RETURNS_RETAINED nw_protocol_metadata_t nw_udp_create_metadata(void);

/* TLS. The sec_protocol_options of Security are not declared here. */
NW_RETURNS_RETAINED nw_protocol_definition_t nw_protocol_copy_tls_definition(void);
NW_RETURNS_RETAINED nw_protocol_options_t nw_tls_create_options(void);
bool nw_protocol_metadata_is_tls(nw_protocol_metadata_t metadata);
__NW_END

#endif
