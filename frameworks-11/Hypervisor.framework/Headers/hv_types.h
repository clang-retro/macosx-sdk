/*
 * hv_types.h: the types of the Hypervisor framework (x86_64).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Hypervisor documentation.
 */
#ifndef __HYPERVISOR_HV_TYPES__
#define __HYPERVISOR_HV_TYPES__

#include <stdint.h>

/* The options of hv_vm_create. */
enum {
	HV_VM_DEFAULT = 0ull << 0
};
typedef uint64_t hv_vm_options_t;

/* The options of hv_vcpu_create. */
enum {
	HV_VCPU_DEFAULT = 0ull
};
typedef uint64_t hv_vcpu_options_t;

/* The access rights of guest memory. */
enum {
	HV_MEMORY_READ = 1ull << 0,
	HV_MEMORY_WRITE = 1ull << 1,
	HV_MEMORY_EXEC = 1ull << 2
};
typedef uint64_t hv_memory_flags_t;

typedef unsigned int hv_vcpuid_t;
/* An address in the memory of the host process. */
typedef const void *hv_uvaddr_t;
/* A physical address of the guest. */
typedef uint64_t hv_gpaddr_t;

#endif
