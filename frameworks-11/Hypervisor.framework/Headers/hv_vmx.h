/*
 * hv_vmx.h: the VMX functions of the Hypervisor framework (x86_64).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Hypervisor documentation.
 */
#ifndef __HYPERVISOR_HV_VMX__
#define __HYPERVISOR_HV_VMX__

#if defined(__x86_64__)

#include <Hypervisor/hv.h>
#include <Hypervisor/hv_arch_vmx.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Reads and writes a field of the VMCS of a virtual processor. */
extern hv_return_t hv_vmx_vcpu_read_vmcs(hv_vcpuid_t vcpu, uint32_t field, uint64_t *value);
extern hv_return_t hv_vmx_vcpu_write_vmcs(hv_vcpuid_t vcpu, uint32_t field, uint64_t value);
/* Returns a VMX capability of the host. */
extern hv_return_t hv_vmx_read_capability(hv_vmx_capability_t field, uint64_t *value);
extern hv_return_t hv_vmx_vcpu_set_apic_address(hv_vcpuid_t vcpu, hv_gpaddr_t gpa);

#ifdef __cplusplus
}
#endif

#endif /* __x86_64__ */
#endif
