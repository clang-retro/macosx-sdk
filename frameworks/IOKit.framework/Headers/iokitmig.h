#ifdef __cplusplus
extern "C" {
#endif

/*
 * clang-retro macosx-sdk changed this file on 2026-11-30: it includes
 * IOKit/IOTypes.h, which defines IOKIT and so the io_name_t and other
 * types of device/device_types.h that the MIG header iokitmig_c.h uses.
 */
#include <IOKit/IOTypes.h>

#include <IOKit/iokitmig_c.h>

#ifdef __cplusplus
}
#endif

