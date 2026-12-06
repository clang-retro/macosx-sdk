/*
 * gcl.h: the Grand Central Dispatch interface of OpenCL (Mac OS X 10.7
 * and later). A program puts OpenCL kernels on a dispatch queue, and
 * the memory of the kernels comes from gcl_malloc and gcl_create_image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the public OpenCL Programming Guide for Mac.
 */
#ifndef __GCL_H
#define __GCL_H

#include <Availability.h>
#include <dispatch/dispatch.h>
#include <OpenCL/opencl.h>
#include <OpenGL/gl.h>
#include <IOSurface/IOSurface.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The flags of gcl_create_dispatch_queue (CL_DEVICE_TYPE_CPU, CL_DEVICE_TYPE_GPU and others). */
typedef cl_bitfield cl_queue_flags;

/* The flags of gcl_malloc (CL_MEM_READ_WRITE, CL_MEM_USE_HOST_PTR and others). */
typedef cl_bitfield cl_malloc_flags;

/* An OpenCL image that gcl_create_image makes. */
typedef cl_mem cl_image;

/* A timer of gcl_start_timer. */
typedef void *cl_timer;

/* The index space of a kernel block: the number of dimensions, and the offset, the global size and the work-group size of each dimension. */
typedef struct _cl_ndrange {
	size_t work_dim;
	size_t global_work_offset[3];
	size_t global_work_size[3];
	size_t local_work_size[3];
} cl_ndrange;

/* Make a dispatch queue for OpenCL kernels on the device of FLAGS, or on DEVICE_ID. */
extern dispatch_queue_t gcl_create_dispatch_queue(cl_queue_flags flags, cl_device_id device_id)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Allocate BYTES bytes of device memory. FLAGS tells how to use HOST_PTR. */
extern void *gcl_malloc(size_t bytes, void *host_ptr, cl_malloc_flags flags)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Release the memory PTR of gcl_malloc. */
extern void gcl_free(void *ptr) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Make an image with the format IMAGE_FORMAT and the size of the arguments. IO_SURFACE can give its memory. */
extern cl_image gcl_create_image(const cl_image_format *image_format, size_t image_width,
                                 size_t image_height, size_t image_depth, IOSurfaceRef io_surface)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Add one to the reference count of IMAGE. */
extern void gcl_retain_image(cl_image image) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Subtract one from the reference count of IMAGE. */
extern void gcl_release_image(cl_image image) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return the OpenCL buffer of the memory PTR of gcl_malloc. */
extern cl_mem gcl_create_buffer_from_ptr(void *ptr) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Copy SIZE bytes from SRC to DST, on the dispatch queue of the caller. */
extern void gcl_memcpy(void *dst, const void *src, size_t size) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Copy a rectangular region (REGION) from SRC to DST. */
extern void gcl_memcpy_rect(void *dst, const void *src, const size_t dst_origin[3],
                            const size_t src_origin[3], const size_t region[3],
                            size_t dst_row_pitch, size_t dst_slice_pitch,
                            size_t src_row_pitch, size_t src_slice_pitch)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Copy the region REGION of SRC_IMAGE to DST_IMAGE. */
extern void gcl_copy_image(cl_image dst_image, cl_image src_image, const size_t dst_origin[3],
                           const size_t src_origin[3], const size_t region[3])
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Copy the memory SRC_PTR to the region REGION of DST_IMAGE. */
extern void gcl_copy_ptr_to_image(cl_mem dst_image, void *src_ptr, const size_t dst_origin[3],
                                  const size_t region[3])
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Copy the region REGION of SRC_IMAGE to the memory DST_PTR. */
extern void gcl_copy_image_to_ptr(void *dst_ptr, cl_image src_image, const size_t src_origin[3],
                                  const size_t region[3])
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Map CB bytes of the memory PTR of gcl_malloc for access by the host. */
extern void *gcl_map_ptr(void *ptr, cl_map_flags map_flags, size_t cb)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Map the region REGION of IMAGE for access by the host. */
extern void *gcl_map_image(cl_image image, cl_map_flags map_flags, const size_t origin[3],
                           const size_t region[3])
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Unmap the memory PTR of gcl_map_ptr or gcl_map_image. */
extern void gcl_unmap(void *ptr) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Call CL_PFN_FINALIZER with USER_DATA when OBJECT (memory or an image) is released. */
extern void gcl_set_finalizer(void *object, void (*cl_pfn_finalizer)(void *object, void *user_data),
                              void *user_data)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Start a timer. */
extern cl_timer gcl_start_timer(void) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Stop the timer T and return the time since gcl_start_timer, in seconds. */
extern double gcl_stop_timer(cl_timer t) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return the OpenCL context of the dispatch queues of OpenCL. */
extern cl_context gcl_get_context(void) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* The type of an image object (a cl_mem_object_type value, for example CL_MEM_OBJECT_IMAGE2D). */
typedef cl_mem_object_type cl_image_type;

/* Get the image formats of IMAGE_TYPE that DEVICE_ID supports: at most NUM_ENTRIES into IMAGE_FORMATS, and their number into NUM_IMAGE_FORMATS. */
extern void gcl_get_supported_image_formats(cl_device_id device_id, cl_image_type image_type,
    unsigned int num_entries, cl_image_format *image_formats, unsigned int *num_image_formats)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return the OpenCL device of the dispatch queue QUEUE. */
extern cl_device_id gcl_get_device_id_with_dispatch_queue(dispatch_queue_t queue)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Get the work-group information PARAM_NAME of the kernel block KERNEL_BLOCK_PTR. */
extern void gcl_get_kernel_block_workgroup_info(void *kernel_block_ptr,
                                                cl_kernel_work_group_info param_name,
                                                size_t param_value_size, void *param_value,
                                                size_t *param_value_size_ret)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return the OpenCL kernel of the kernel block KERNEL_BLOCK_PTR. */
extern cl_kernel gcl_create_kernel_from_block(void *kernel_block_ptr)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Share the OpenGL objects of the CGL share group SHARE_GROUP with the dispatch queues of OpenCL. */
extern void gcl_gl_set_sharegroup(void *share_group) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return device memory for the OpenGL buffer object BUFOBJ. */
extern void *gcl_gl_create_ptr_from_buffer(GLuint bufobj) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return an image for the level MIP_LEVEL of the OpenGL texture TEXTURE. */
extern cl_image gcl_gl_create_image_from_texture(GLenum texture_target, GLint mip_level, GLuint texture)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return an image for the OpenGL renderbuffer RENDER_BUFFER. */
extern cl_image gcl_gl_create_image_from_renderbuffer(GLuint render_buffer)
    __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Log a fatal error with the OpenCL error ERR and the printf format FORMAT, and stop the program. */
extern void gcl_log_cl_fatal(cl_int err, const char *format, ...) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Log a fatal error with the printf format FORMAT, and stop the program. */
extern void gcl_log_fatal(const char *format, ...) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Log an error with the OpenCL error ERR and the printf format FORMAT. */
extern void gcl_log_cl_error(cl_int err, const char *format, ...) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Log an error with the printf format FORMAT. */
extern void gcl_log_error(const char *format, ...) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Log a warning with the printf format FORMAT. */
extern void gcl_log_warning(const char *format, ...) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

#ifdef __cplusplus
}
#endif

#endif /* __GCL_H */
