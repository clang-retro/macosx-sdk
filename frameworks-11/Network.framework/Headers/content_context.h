/*
 * content_context.h: the context of the data of a send or a receive:
 * its identifier, priority, expiry and protocol metadata.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_CONTENT_CONTEXT_H__
#define __NW_CONTENT_CONTEXT_H__

#include <Network/protocol_options.h>

NW_OBJECT_DECL(nw_content_context);

/* The contexts with a special meaning for nw_connection_send. */
extern nw_content_context_t _nw_content_context_default_message;
extern nw_content_context_t _nw_content_context_final_send;
extern nw_content_context_t _nw_content_context_default_stream;
#define NW_CONNECTION_DEFAULT_MESSAGE_CONTEXT (_nw_content_context_default_message)
#define NW_CONNECTION_FINAL_MESSAGE_CONTEXT (_nw_content_context_final_send)
#define NW_CONNECTION_DEFAULT_STREAM_CONTEXT (_nw_content_context_default_stream)

__NW_BEGIN
NW_RETURNS_RETAINED nw_content_context_t nw_content_context_create(const char *context_identifier);
const char *nw_content_context_get_identifier(nw_content_context_t context);
bool nw_content_context_get_is_final(nw_content_context_t context);
void nw_content_context_set_is_final(nw_content_context_t context, bool is_final);
uint64_t nw_content_context_get_expiration_milliseconds(nw_content_context_t context);
void nw_content_context_set_expiration_milliseconds(nw_content_context_t context, uint64_t expiration_milliseconds);
double nw_content_context_get_relative_priority(nw_content_context_t context);
void nw_content_context_set_relative_priority(nw_content_context_t context, double relative_priority);
void nw_content_context_set_antecedent(nw_content_context_t context, nw_content_context_t antecedent_context);
NW_RETURNS_RETAINED nw_content_context_t nw_content_context_copy_antecedent(nw_content_context_t context);
void nw_content_context_set_metadata_for_protocol(nw_content_context_t context, nw_protocol_metadata_t protocol_metadata);
NW_RETURNS_RETAINED nw_protocol_metadata_t nw_content_context_copy_protocol_metadata(nw_content_context_t context,
                                                                                    nw_protocol_definition_t protocol);
void nw_content_context_foreach_protocol_metadata(nw_content_context_t context,
    void (^foreach_block)(nw_protocol_definition_t definition, nw_protocol_metadata_t metadata));
__NW_END

#endif
