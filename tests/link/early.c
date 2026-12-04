/*
 * early.c: call some functions that only the headers of Mac OS X 10.0
 * to 10.3 declare, so that the program links against their stubs.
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
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020
#include <netiso/iso.h>
#include <netns/ns.h>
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
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020
	iso_ntoa(iso_addr(argv[0]));
	ns_ntoa(ns_addr(argv[0]));
#endif
	return 0;
}
