/*
 * vmnet.h: virtual network interfaces for virtual machines
 * (OS X 10.10 and later). This file has the interface of 10.10 to 10.14.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vmnet documentation.
 */
#ifndef __VMNET_H__
#define __VMNET_H__

#include <stdint.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <dispatch/dispatch.h>
#include <xpc/xpc.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The result codes of the vmnet functions. */
typedef enum {
	VMNET_SUCCESS = 1000,
	VMNET_FAILURE = 1001,
	VMNET_MEM_FAILURE = 1002,
	VMNET_INVALID_ARGUMENT = 1003,
	VMNET_SETUP_INCOMPLETE = 1004,
	VMNET_INVALID_ACCESS = 1005,
	VMNET_PACKET_TOO_BIG = 1006,
	VMNET_BUFFER_EXHAUSTED = 1007,
	VMNET_TOO_MANY_PACKETS = 1008
} vmnet_return_t;

/* The modes of an interface. */
typedef enum {
	VMNET_HOST_MODE = 1000,
	VMNET_SHARED_MODE = 1001
} operating_modes_t;

/* The events of an interface. */
typedef enum {
	VMNET_INTERFACE_PACKETS_AVAILABLE = 1 << 0
} interface_event_t;

typedef struct vmnet_interface *interface_ref;

/* One packet for vmnet_read or vmnet_write. */
struct vmpktdesc {
	size_t vm_pkt_size;
	struct iovec *vm_pkt_iov;
	uint32_t vm_pkt_iovcnt;
	uint32_t vm_flags;
};

/* The keys of the interface description and of the interface parameters. */
extern const char *vmnet_operation_mode_key;
extern const char *vmnet_interface_id_key;
extern const char *vmnet_mac_address_key;
extern const char *vmnet_mtu_key;
extern const char *vmnet_max_packet_size_key;
extern const char *vmnet_estimated_packets_available_key;

/* Starts an interface. The handler gets the result and the parameters. */
extern interface_ref vmnet_start_interface(xpc_object_t interface_desc, dispatch_queue_t queue,
    void (^handler)(vmnet_return_t status, xpc_object_t interface_param));
extern vmnet_return_t vmnet_interface_set_event_callback(interface_ref interface,
    interface_event_t event_mask, dispatch_queue_t queue,
    void (^callback)(interface_event_t event_id, xpc_object_t event));
/* Reads up to *PKTCNT packets; *PKTCNT is the count read. */
extern vmnet_return_t vmnet_read(interface_ref interface, struct vmpktdesc *packets, int *pktcnt);
extern vmnet_return_t vmnet_write(interface_ref interface, struct vmpktdesc *packets, int *pktcnt);
extern vmnet_return_t vmnet_stop_interface(interface_ref interface, dispatch_queue_t queue,
    void (^handler)(vmnet_return_t status));

#ifdef __cplusplus
}
#endif

#endif
