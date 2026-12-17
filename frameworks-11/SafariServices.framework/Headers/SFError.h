/*
 * SFError.h: the error domain and error codes of Safari Services.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Safari Services documentation.
 */
#import <SafariServices/SFFoundation.h>

SF_EXTERN NSString * const SFErrorDomain;

/* The error codes in SFErrorDomain. */
enum {
	SFErrorNoExtensionFound = 1,
	SFErrorNoAttachmentFound = 2,
	SFErrorLoadingInterrupted = 3
};
typedef NSInteger SFErrorCode;
