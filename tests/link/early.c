/*
 * early.c: call some functions that only the headers of Mac OS X 10.0
 * to 10.3 declare, so that the program links against their stubs
 * (libSystem and IOKit).
 */
#include <AvailabilityMacros.h>
#include <sys/types.h>
#include <sys/param.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/ktrace.h>
#include <mach/mach.h>
#include <mach/mach_traps.h>
#include <rpc/rpc.h>
#include <netinfo/_lu_types.h>
#include <rpcsvc/yp.h>
#include <rpcsvc/yppasswd.h>
#include <sys/disklabel.h>
#include <mach/vm_map.h>
#include <IOKit/adb/IOADBLib.h>
#include <IOKit/graphics/IOAccelSurfaceControl.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020
#include <netiso/iso.h>
#include <netns/ns.h>
#include <mach/bootstrap.h>
#include <mach/rpc.h>
#include <curses.h>
#endif

/* Return 0. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	XDR xdrs;
	_lu_string s = NULL;

	if (argc < 100)
		return 0;
	ktrace(argv[0], 0, 0, 0);
	semaphore_signal_trap(mach_reply_port());
	host_self_trap();
	thread_self_trap();
	mach_msg_overwrite_trap(NULL, 0, 0, 0, 0, 0, 0, NULL, 0);
	xdr__lu_string(&xdrs, &s);
	xdr_keydat(&xdrs, NULL);
	xdr_yppasswd(&xdrs, NULL);
	getdiskbyname(argv[0]);
	IOPMFindADBController(MACH_PORT_NULL);
	IOAccelDestroySurface(NULL);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010
	vm_map_get_upl(mach_task_self(), 0, NULL, NULL, NULL, NULL, NULL, 0);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020
	iso_ntoa(iso_addr(argv[0]));
	ns_ntoa(ns_addr(argv[0]));
	bootstrap_completed(bootstrap_port, mach_task_self());
	mach_subsystem_join(NULL, NULL, NULL, NULL);
	mach_port_allocate_subsystem(mach_task_self(), SUBSYSTEM_NULL, NULL);
	mach_subsystem_create(mach_task_self(), NULL, 0, NULL);
	My_term = 1;
	touchoverlap(stdscr, curscr);
#endif
	return 0;
}
