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

/*
 * clang-retro macosx-sdk changed this file on 2026-12-05: the routines
 * that MIG makes from device.defs of Mac OS X 10.5 (xnu-1228.5.20),
 * 10.6 (xnu-1456.1.26) and 10.7 (xnu-1699.22.73), through iokitmig.defs
 * of IOKitUser, and that the iokitmig_c.h of 10.4 does not have. In
 * 10.7, io_connect_method and io_connect_async_method give the inband
 * output before the scalar output.
 */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* Routine io_connect_method */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t io_connect_method
(
	mach_port_t connection,
	uint32_t selector,
	io_scalar_inband64_t scalar_input,
	mach_msg_type_number_t scalar_inputCnt,
	io_struct_inband_t inband_input,
	mach_msg_type_number_t inband_inputCnt,
	mach_vm_address_t ool_input,
	mach_vm_size_t ool_input_size,
	io_struct_inband_t inband_output,
	mach_msg_type_number_t *inband_outputCnt,
	io_scalar_inband64_t scalar_output,
	mach_msg_type_number_t *scalar_outputCnt,
	mach_vm_address_t ool_output,
	mach_vm_size_t *ool_output_size
);

/* Routine io_connect_async_method */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t io_connect_async_method
(
	mach_port_t connection,
	mach_port_t wake_port,
	io_async_ref64_t reference,
	mach_msg_type_number_t referenceCnt,
	uint32_t selector,
	io_scalar_inband64_t scalar_input,
	mach_msg_type_number_t scalar_inputCnt,
	io_struct_inband_t inband_input,
	mach_msg_type_number_t inband_inputCnt,
	mach_vm_address_t ool_input,
	mach_vm_size_t ool_input_size,
	io_struct_inband_t inband_output,
	mach_msg_type_number_t *inband_outputCnt,
	io_scalar_inband64_t scalar_output,
	mach_msg_type_number_t *scalar_outputCnt,
	mach_vm_address_t ool_output,
	mach_vm_size_t *ool_output_size
);
#elif MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* Routine io_connect_method */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t io_connect_method
(
	mach_port_t connection,
	uint32_t selector,
	io_scalar_inband64_t scalar_input,
	mach_msg_type_number_t scalar_inputCnt,
	io_struct_inband_t inband_input,
	mach_msg_type_number_t inband_inputCnt,
	mach_vm_address_t ool_input,
	mach_vm_size_t ool_input_size,
	io_scalar_inband64_t scalar_output,
	mach_msg_type_number_t *scalar_outputCnt,
	io_struct_inband_t inband_output,
	mach_msg_type_number_t *inband_outputCnt,
	mach_vm_address_t ool_output,
	mach_vm_size_t *ool_output_size
);

/* Routine io_connect_async_method */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t io_connect_async_method
(
	mach_port_t connection,
	mach_port_t wake_port,
	io_async_ref64_t reference,
	mach_msg_type_number_t referenceCnt,
	uint32_t selector,
	io_scalar_inband64_t scalar_input,
	mach_msg_type_number_t scalar_inputCnt,
	io_struct_inband_t inband_input,
	mach_msg_type_number_t inband_inputCnt,
	mach_vm_address_t ool_input,
	mach_vm_size_t ool_input_size,
	io_scalar_inband64_t scalar_output,
	mach_msg_type_number_t *scalar_outputCnt,
	io_struct_inband_t inband_output,
	mach_msg_type_number_t *inband_outputCnt,
	mach_vm_address_t ool_output,
	mach_vm_size_t *ool_output_size
);
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* Routine io_connect_map_memory_into_task */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t io_connect_map_memory_into_task
(
	mach_port_t connection,
	uint32_t memory_type,
	task_t into_task,
	mach_vm_address_t *address,
	mach_vm_size_t *size,
	uint32_t flags
);

/* Routine io_connect_unmap_memory_from_task */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t io_connect_unmap_memory_from_task
(
	mach_port_t connection,
	uint32_t memory_type,
	task_t from_task,
	mach_vm_address_t address
);
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* Routine io_registry_entry_get_registry_entry_id */
#ifdef	mig_external
mig_external
#else
extern
#endif	/* mig_external */
kern_return_t io_registry_entry_get_registry_entry_id
(
	mach_port_t registry_entry,
	uint64_t *entry_id
);
#endif

#ifdef __cplusplus
}
#endif

