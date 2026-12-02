/*
 * opencl.c: use OpenCL with OpenGL sharing (10.6 and later), IOSurface
 * and, on 10.7, the Grand Central Dispatch interface of gcl.h, so that
 * the program links against the stubs of OpenCL, OpenGL and IOSurface.
 */
#include <OpenCL/opencl.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/CGLDevice.h>
#include <IOSurface/IOSurface.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#include <OpenCL/gcl.h>
#endif

/* Find a device, make a context that shares the current CGL share group, and make an IOSurface. */
int main(void)
{
	cl_platform_id platform;
	cl_device_id device;
	cl_context context;
	cl_context_properties props[3];
	CGLContextObj gl = CGLGetCurrentContext();
	cl_int err;
	int w = 16;
	CFNumberRef n = CFNumberCreate(NULL, kCFNumberIntType, &w);
	const void *keys[2] = { kIOSurfaceWidth, kIOSurfaceHeight };
	const void *values[2] = { n, n };
	CFDictionaryRef dict = CFDictionaryCreate(NULL, keys, values, 2, &kCFTypeDictionaryKeyCallBacks,
	                                          &kCFTypeDictionaryValueCallBacks);
	IOSurfaceRef surface = IOSurfaceCreate(dict);

	if (clGetPlatformIDs(1, &platform, NULL) != CL_SUCCESS)
		return 1;
	if (clGetDeviceIDs(platform, CL_DEVICE_TYPE_DEFAULT, 1, &device, NULL) != CL_SUCCESS)
		return 1;
	props[0] = CL_CONTEXT_PROPERTY_USE_CGL_SHAREGROUP_APPLE;
	props[1] = (cl_context_properties)CGLGetShareGroup(gl);
	props[2] = 0;
	context = clCreateContext(gl ? props : NULL, 1, &device, clLogMessagesToStderrAPPLE, NULL, &err);
	if (context != NULL)
		clReleaseContext(context);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		dispatch_queue_t queue = gcl_create_dispatch_queue(CL_DEVICE_TYPE_GPU, NULL);
		void *mem = gcl_malloc(64, NULL, CL_MEM_READ_WRITE);
		cl_timer t = gcl_start_timer();

		gcl_free(mem);
		(void)gcl_stop_timer(t);
		(void)queue;
		IOSurfaceIncrementUseCount(surface);
	}
#endif
	if (surface != NULL && IOSurfaceGetWidth(surface) != 16)
		return 2;
	CFRelease(dict);
	CFRelease(n);
	return 0;
}
