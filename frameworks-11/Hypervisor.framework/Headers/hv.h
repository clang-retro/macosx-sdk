/*
 * hv.h: virtual machines and virtual processors of the Hypervisor
 * framework (OS X 10.10 and later). This header set has the x86_64
 * interface of 10.10 to 10.14. The arm64 interface of macOS 11 is not
 * declared.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Hypervisor documentation.
 */
#ifndef __HYPERVISOR_HV__
#define __HYPERVISOR_HV__

#if defined(__x86_64__)

#include <stdbool.h>
#include <stddef.h>
#include <Hypervisor/hv_error.h>
#include <Hypervisor/hv_types.h>
#include <Hypervisor/hv_arch_x86.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Makes the virtual machine of the calling process. */
extern hv_return_t hv_vm_create(hv_vm_options_t flags);
extern hv_return_t hv_vm_destroy(void);
/* Maps host memory UVA at the guest physical address GPA. */
extern hv_return_t hv_vm_map(hv_uvaddr_t uva, hv_gpaddr_t gpa, size_t size, hv_memory_flags_t flags);
extern hv_return_t hv_vm_unmap(hv_gpaddr_t gpa, size_t size);
extern hv_return_t hv_vm_protect(hv_gpaddr_t gpa, size_t size, hv_memory_flags_t flags);
/* Sets the time stamp counter of all virtual processors. */
extern hv_return_t hv_vm_sync_tsc(uint64_t tsc);

/* Makes a virtual processor for the calling thread. Only that thread
 * can use it. */
extern hv_return_t hv_vcpu_create(hv_vcpuid_t *vcpu, hv_vcpu_options_t flags);
extern hv_return_t hv_vcpu_destroy(hv_vcpuid_t vcpu);
extern hv_return_t hv_vcpu_read_register(hv_vcpuid_t vcpu, hv_x86_reg_t reg, uint64_t *value);
extern hv_return_t hv_vcpu_write_register(hv_vcpuid_t vcpu, hv_x86_reg_t reg, uint64_t value);
extern hv_return_t hv_vcpu_read_fpstate(hv_vcpuid_t vcpu, void *buffer, size_t size);
extern hv_return_t hv_vcpu_write_fpstate(hv_vcpuid_t vcpu, void *buffer, size_t size);
extern hv_return_t hv_vcpu_enable_native_msr(hv_vcpuid_t vcpu, uint32_t msr, bool enable);
extern hv_return_t hv_vcpu_read_msr(hv_vcpuid_t vcpu, uint32_t msr, uint64_t *value);
extern hv_return_t hv_vcpu_write_msr(hv_vcpuid_t vcpu, uint32_t msr, uint64_t value);
extern hv_return_t hv_vcpu_flush(hv_vcpuid_t vcpu);
extern hv_return_t hv_vcpu_invalidate_tlb(hv_vcpuid_t vcpu);
/* Runs the guest until the next VM exit. */
extern hv_return_t hv_vcpu_run(hv_vcpuid_t vcpu);
/* Makes the virtual processors in VCPUS exit at once. */
extern hv_return_t hv_vcpu_interrupt(hv_vcpuid_t *vcpus, unsigned int vcpu_count);
extern hv_return_t hv_vcpu_get_exec_time(hv_vcpuid_t vcpu, uint64_t *time);

#ifdef __cplusplus
}
#endif

#endif /* __x86_64__ */
#endif
