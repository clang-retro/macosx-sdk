/*
 * netvm.c: use the clean-room headers of Network, vmnet and (on x86_64)
 * Hypervisor of the macOS 11 sysroot. The program starts a TCP connection,
 * watches the network path and asks for a virtual machine.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#include <Network/Network.h>
#include <vmnet/vmnet.h>
#include <dispatch/dispatch.h>
#include <stdio.h>
#if defined(__x86_64__)
#include <Hypervisor/hv.h>
#include <Hypervisor/hv_vmx.h>
#endif

/* Start a TCP connection to HOST:PORT; print each state change. */
static nw_connection_t start_connection(const char *host, const char *port, dispatch_queue_t q)
{
	nw_endpoint_t endpoint = nw_endpoint_create_host(host, port);
	nw_parameters_t params = nw_parameters_create_secure_tcp(NW_PARAMETERS_DISABLE_PROTOCOL,
	    NW_PARAMETERS_DEFAULT_CONFIGURATION);
	nw_connection_t conn = nw_connection_create(endpoint, params);
	nw_connection_set_queue(conn, q);
	nw_connection_set_state_changed_handler(conn, ^(nw_connection_state_t state, nw_error_t error) {
		printf("state %d error %d\n", (int)state, error ? nw_error_get_error_code(error) : 0);
	});
	nw_connection_start(conn);
	return conn;
}

/* Ask for a virtual machine; return the result code. */
static int try_vm(void)
{
#if defined(__x86_64__)
	hv_return_t r = hv_vm_create(HV_VM_DEFAULT);
	if (r == HV_SUCCESS)
		hv_vm_destroy();
	return (int)r;
#else
	return 0;
#endif
}

int main(void)
{
	dispatch_queue_t q = dispatch_queue_create("netvm", NULL);
	nw_path_monitor_t monitor = nw_path_monitor_create();
	nw_path_monitor_set_queue(monitor, q);
	nw_path_monitor_set_update_handler(monitor, ^(nw_path_t path) {
		printf("path %d\n", (int)nw_path_get_status(path));
	});
	nw_path_monitor_start(monitor);
	nw_connection_t conn = start_connection("example.com", "443", q);
	printf("vm %d, vmnet ok %d\n", try_vm(), VMNET_SUCCESS);
	nw_connection_cancel(conn);
	nw_path_monitor_cancel(monitor);
	return 0;
}
