/*
 * CVReturn.h: the result codes of Core Video.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVRETURN_H__
#define __COREVIDEO_CVRETURN_H__

#include <QuartzCore/CVBase.h>

/* The result of a Core Video function. */
typedef int32_t CVReturn;

enum {
	kCVReturnSuccess = 0,
	kCVReturnFirst = -6660,
	kCVReturnError = kCVReturnFirst,
	kCVReturnInvalidArgument = -6661,
	kCVReturnAllocationFailed = -6662,
	kCVReturnInvalidDisplay = -6670,
	kCVReturnDisplayLinkAlreadyRunning = -6671,
	kCVReturnDisplayLinkNotRunning = -6672,
	kCVReturnDisplayLinkCallbacksNotSet = -6673,
	kCVReturnInvalidPixelFormat = -6680,
	kCVReturnInvalidSize = -6681,
	kCVReturnInvalidPixelBufferAttributes = -6682,
	kCVReturnPixelBufferNotOpenGLCompatible = -6683,
	kCVReturnPoolAllocationFailed = -6690,
	kCVReturnInvalidPoolAttributes = -6691,
	kCVReturnLast = -6699
};

#endif
