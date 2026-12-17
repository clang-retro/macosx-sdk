/*
 * UNError.h: the errors of UserNotifications, and its linkage macro.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#ifndef UNError_h
#define UNError_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define UN_EXTERN extern "C"
#else
#define UN_EXTERN extern
#endif

/* The error domain of UserNotifications. */
UN_EXTERN NSString * const UNErrorDomain;

/* The error codes. */
enum {
	UNErrorCodeNotificationsNotAllowed = 1,
	UNErrorCodeAttachmentInvalidURL = 100,
	UNErrorCodeAttachmentUnrecognizedType = 101,
	UNErrorCodeAttachmentInvalidFileSize = 102,
	UNErrorCodeAttachmentNotInDataStore = 103,
	UNErrorCodeAttachmentMoveIntoDataStoreFailed = 104,
	UNErrorCodeAttachmentCorrupt = 105,
	UNErrorCodeNotificationInvalidNoDate = 1400,
	UNErrorCodeNotificationInvalidNoContent = 1401,
	UNErrorCodeContentProvidingObjectNotAllowed = 1500,
	UNErrorCodeContentProvidingInvalid = 1501
};
typedef NSInteger UNErrorCode;

#endif
