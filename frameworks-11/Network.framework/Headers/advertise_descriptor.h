/*
 * advertise_descriptor.h: the Bonjour service that a listener
 * advertises.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network framework documentation.
 */
#ifndef __NW_ADVERTISE_DESCRIPTOR_H__
#define __NW_ADVERTISE_DESCRIPTOR_H__

#include <Network/object.h>

NW_OBJECT_DECL(nw_advertise_descriptor);

__NW_BEGIN
NW_RETURNS_RETAINED nw_advertise_descriptor_t nw_advertise_descriptor_create_bonjour_service(const char *name,
                                                                                            const char *type,
                                                                                            const char *domain);
void nw_advertise_descriptor_set_txt_record(nw_advertise_descriptor_t advertise_descriptor,
                                            const void *txt_record, size_t txt_length);
void nw_advertise_descriptor_set_no_auto_rename(nw_advertise_descriptor_t advertise_descriptor, bool no_auto_rename);
bool nw_advertise_descriptor_get_no_auto_rename(nw_advertise_descriptor_t advertise_descriptor);
__NW_END

#endif
