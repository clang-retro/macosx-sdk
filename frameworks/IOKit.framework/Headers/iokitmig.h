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

/*
 * clang-retro macosx-sdk changed this file on 2026-12-04: the old
 * notification routine of Mac OS X 10.0, from the names and types of the
 * IOKit interface of that release.
 */
#include <AvailabilityMacros.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
kern_return_t io_service_add_notification_old(mach_port_t master_port,
	int notification_type, int matching, mach_port_t wake_port,
	natural_t reference, mach_port_t *notification);
#endif

#ifdef __cplusplus
}
#endif

