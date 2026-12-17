/*
 * VNError.h: the errors of Vision.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNDefines.h>

/* The error domain of Vision. */
VN_EXPORT NSString * const VNErrorDomain;

enum {
	VNErrorOK = 0,
	VNErrorRequestCancelled = 1,
	VNErrorInvalidFormat = 2,
	VNErrorOperationFailed = 3,
	VNErrorOutOfBoundsError = 4,
	VNErrorInvalidOption = 5,
	VNErrorIOError = 6,
	VNErrorMissingOption = 7,
	VNErrorNotImplemented = 8,
	VNErrorInternalError = 9,
	VNErrorOutOfMemory = 10,
	VNErrorUnknownError = 11,
	VNErrorInvalidOperation = 12,
	VNErrorInvalidImage = 13,
	VNErrorInvalidArgument = 14,
	VNErrorInvalidModel = 15,
	VNErrorUnsupportedRevision = 16,
	VNErrorDataUnavailable = 17
};
typedef NSInteger VNErrorCode;
