/*
 * cl_gl_ext.h: the OpenCL extensions of Mac OS X that use OpenGL. The
 * cl_APPLE_gl_sharing extension shares objects between an OpenCL
 * context and the CGL share group of OpenGL contexts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the public OpenCL documentation of Mac OS X and the
 * cl_APPLE_gl_sharing extension specification.
 */
#ifndef __OPENCL_CL_GL_EXT_H
#define __OPENCL_CL_GL_EXT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <OpenCL/cl_gl.h>
#include <AvailabilityMacros.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#include <IOSurface/IOSurface.h>
#endif

/* cl_APPLE_gl_sharing: the context property that gives the CGL share group. */
#define cl_APPLE_gl_sharing 1
#define CL_CONTEXT_PROPERTY_USE_CGL_SHAREGROUP_APPLE        0x10000000

/* The values of PARAM_NAME of clGetGLContextInfoAPPLE. */
#define CL_CGL_DEVICE_FOR_CURRENT_VIRTUAL_SCREEN_APPLE      0x10000002
#define CL_CGL_DEVICES_FOR_SUPPORTED_VIRTUAL_SCREENS_APPLE  0x10000003

/* The error that tells that the CGL context is not valid. */
#define CL_INVALID_GL_CONTEXT_APPLE                         -1000

/*
 * Get information about the OpenCL devices of the CGL context
 * PLATFORM_GL_CTX (a CGLContextObj) in CONTEXT.
 */
extern CL_API_ENTRY cl_int CL_API_CALL
clGetGLContextInfoAPPLE(cl_context context, void *platform_gl_ctx,
                        cl_gl_platform_info param_name, size_t param_value_size,
                        void *param_value, size_t *param_value_size_ret) CL_EXT_SUFFIX__VERSION_1_0;

/* cl_khr_gl_event: an OpenCL event that waits for an OpenGL sync object. */
#define cl_khr_gl_event 1

/* The command type of an event from clCreateEventFromGLsyncKHR. */
#define CL_COMMAND_GL_FENCE_SYNC_OBJECT_KHR                 0x200D

/* Make an event in CONTEXT that completes when the OpenGL sync object SYNC is signaled. */
extern CL_API_ENTRY cl_event CL_API_CALL
clCreateEventFromGLsyncKHR(cl_context context, cl_GLsync sync, cl_int *errcode_ret) CL_EXT_SUFFIX__VERSION_1_1;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Make a 2D image object in CONTEXT from the IOSurface IOSURFACE, with the format IMAGE_FORMAT (10.7 and later). */
extern CL_API_ENTRY cl_mem CL_API_CALL
clCreateImageFromIOSurface2DAPPLE(cl_context /* context */, cl_mem_flags /* flags */,
                                  const cl_image_format * /* image_format */, size_t /* image_width */,
                                  size_t /* image_height */, IOSurfaceRef /* iosurface */,
                                  cl_int * /* errcode_ret */) CL_EXT_SUFFIX__VERSION_1_1;

/* Set the kernel argument ARG_NAME of KERNEL to ARG_VALUE (ARG_SIZE bytes) (10.7 and later). Mac OS X
   declares this function in cl_ext.h; cl_ext.h here is the Khronos file without change. */
extern CL_API_ENTRY cl_int CL_API_CALL
clSetKernelArgByNameAPPLE(cl_kernel /* kernel */, const char * /* arg_name */, size_t /* arg_size */,
                          const void * /* arg_value */) CL_EXT_SUFFIX__VERSION_1_1;
#endif

#ifdef __cplusplus
}
#endif

#endif /* __OPENCL_CL_GL_EXT_H */
