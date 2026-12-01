/*
 * FoundationErrors.h: the error codes of the NSCocoaErrorDomain domain.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

/* The error codes of NSCocoaErrorDomain. Each group has a range, which
 * the Minimum and Maximum values give. */
enum {
	/* Errors of the file system. */
	NSFileNoSuchFileError = 4,
	NSFileLockingError = 255,
	NSFileReadUnknownError = 256,
	NSFileReadNoPermissionError = 257,
	NSFileReadInvalidFileNameError = 258,
	NSFileReadCorruptFileError = 259,
	NSFileReadNoSuchFileError = 260,
	NSFileReadInapplicableStringEncodingError = 261,
	NSFileReadUnsupportedSchemeError = 262,
	NSFileReadTooLargeError = 263,
	NSFileReadUnknownStringEncodingError = 264,
	NSFileWriteUnknownError = 512,
	NSFileWriteNoPermissionError = 513,
	NSFileWriteInvalidFileNameError = 514,
	NSFileWriteInapplicableStringEncodingError = 517,
	NSFileWriteUnsupportedSchemeError = 518,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	NSFileWriteFileExistsError = 516,
#endif
	NSFileWriteOutOfSpaceError = 640,

	/* Errors of key-value validation. */
	NSKeyValueValidationError = 1024,

	/* Errors of formatters. */
	NSFormattingError = 2048,

	/* The user cancelled the operation. */
	NSUserCancelledError = 3072,

	/* The ranges of the groups. */
	NSFileErrorMinimum = 0,
	NSFileErrorMaximum = 1023,
	NSValidationErrorMinimum = 1024,
	NSValidationErrorMaximum = 2047,
	NSFormattingErrorMinimum = 2048,
	NSFormattingErrorMaximum = 2559
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Errors that occur when a bundle loads its executable code. */
enum {
	NSExecutableNotLoadableError = 3584,
	NSExecutableArchitectureMismatchError = 3585,
	NSExecutableRuntimeMismatchError = 3586,
	NSExecutableLoadError = 3587,
	NSExecutableLinkError = 3588,
	NSExecutableErrorMinimum = 3584,
	NSExecutableErrorMaximum = 3839
};
#endif

#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Errors of the 10.6 file system and property list APIs. */
enum {
	NSFileWriteVolumeReadOnlyError = 642,
	NSPropertyListReadCorruptError = 3840,
	NSPropertyListReadUnknownVersionError = 3841,
	NSPropertyListReadStreamError = 3842,
	NSPropertyListWriteStreamError = 3851,
	NSPropertyListErrorMinimum = 3840,
	NSPropertyListErrorMaximum = 4095
};
#endif
