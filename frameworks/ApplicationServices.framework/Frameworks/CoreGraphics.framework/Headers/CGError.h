/*
 * CGError.h: the result codes of CoreGraphics.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Display Services and Quartz Event Services documentation.
 */
#ifndef CGERROR_H_
#define CGERROR_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

typedef int32_t CGError;

enum {
	kCGErrorSuccess = 0,
	kCGErrorFirst = 1000,
	kCGErrorFailure = kCGErrorFirst,
	kCGErrorIllegalArgument = 1001,
	kCGErrorInvalidConnection = 1002,
	kCGErrorInvalidContext = 1003,
	kCGErrorCannotComplete = 1004,
	kCGErrorNameTooLong = 1005,
	kCGErrorNotImplemented = 1006,
	kCGErrorRangeCheck = 1007,
	kCGErrorTypeCheck = 1008,
	kCGErrorNoCurrentPoint = 1009,
	kCGErrorInvalidOperation = 1010,
	kCGErrorNoneAvailable = 1011,
	kCGErrorApplicationRequiresNewerSystem = 1015,
	kCGErrorApplicationNotPermittedToExecute = 1016,
	kCGErrorApplicationIncorrectExecutableFormatFound = 1023,
	kCGErrorApplicationIsLaunching = 1024,
	kCGErrorApplicationAlreadyRunning = 1025,
	kCGErrorApplicationCanOnlyBeRunInOneSessionAtATime = 1026,
	kCGErrorClassicApplicationsMustBeLaunchedByClassic = 1027,
	kCGErrorForkFailed = 1028,
	kCGErrorRetryRegistration = 1029,
	kCGErrorLast = kCGErrorRetryRegistration
};

CG_EXTERN_C_END

#endif
