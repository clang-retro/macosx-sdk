/*
 * gcl_priv.h: the functions that the OpenCL compiler of Xcode calls in
 * the code that it makes for the kernel blocks of gcl.h (Mac OS X 10.7
 * and later). Programs do not call these functions directly.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the exports of the OpenCL framework and the public
 * OpenCL Programming Guide for Mac.
 */
#ifndef __GCL_PRIV_H
#define __GCL_PRIV_H

#include <Availability.h>
#include <OpenCL/opencl.h>
#include <OpenCL/gcl.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The arguments of a kernel: their flags, sizes and values. */
typedef struct kargs_struct {
	cl_bitfield *arg_flags;
	size_t *arg_sizes;
	void **arg_values;
} kargs_struct;

/* A kernel block and its kernel. */
typedef struct {
	void *block_ptr;
	cl_kernel kernel;
} block_kernel_pair;

/* The kernels of a program and the blocks that call them. */
typedef struct block_kernel_map {
	cl_program program;
	const size_t num_kernels;
	void (*initBlocks)(void);
	block_kernel_pair *map;
} block_kernel_map;

/* Build the program of the bitcode file FILENAME of the bundle BUNDLE_ID for the kernels of MAP. */
extern int gclBuildProgramBinaryAPPLE(const char *filename, const char *bundle_id, block_kernel_map *map,
    const char *build_opts) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Register the kernel blocks of MAP. */
extern void gclRegisterBlockKernelMap(block_kernel_map *map) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Make and delete the argument list ARGS of the kernel K. */
extern void gclCreateArgsAPPLE(cl_kernel k, kargs_struct *args) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);
extern void gclDeleteArgsAPPLE(cl_kernel k, kargs_struct *args) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Set the argument ARG_INDEX of the kernel K in ARGS: a value, a memory object or a sampler. */
extern int gclSetKernelArgAPPLE(cl_kernel k, cl_uint arg_index, size_t arg_size, const void *arg_value,
    kargs_struct *args) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);
extern int gclSetKernelArgMemAPPLE(cl_kernel k, cl_uint arg_index, const void *arg_value, kargs_struct *args)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);
extern int gclSetKernelArgSamplerAPPLE(cl_kernel k, cl_uint arg_index, const void *arg_value, kargs_struct *args,
    cl_sampler *sampler) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Run the kernel K on the range NDRANGE with the arguments ARGS. */
extern int gclExecKernelAPPLE(cl_kernel k, const cl_ndrange *ndrange, kargs_struct *args)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Release the sampler SAMPLER. */
extern int gclReleaseSampler(cl_sampler sampler) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

#ifdef __cplusplus
}
#endif

#endif /* __GCL_PRIV_H */
