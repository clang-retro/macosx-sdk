/*
 * CVBuffer.h: the buffers of Core Video and their attachments.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVBUFFER_H__
#define __COREVIDEO_CVBUFFER_H__

#include <CoreFoundation/CoreFoundation.h>
#include <QuartzCore/CVBase.h>
#include <QuartzCore/CVReturn.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The attachments of a buffer. */
CV_EXPORT const CFStringRef kCVBufferPropagatedAttachmentsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVBufferNonPropagatedAttachmentsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVBufferMovieTimeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVBufferTimeValueKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVBufferTimeScaleKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Tells if a copy of a buffer gets an attachment. */
enum {
	kCVAttachmentMode_ShouldNotPropagate = 0,
	kCVAttachmentMode_ShouldPropagate = 1
};
typedef uint32_t CVAttachmentMode;

/* A buffer of Core Video. */
typedef struct __CVBuffer *CVBufferRef;

/* Add a reference to a buffer. */
CV_EXPORT CVBufferRef CVBufferRetain(CVBufferRef buffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove a reference from a buffer. */
CV_EXPORT void CVBufferRelease(CVBufferRef buffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Set an attachment of a buffer. */
CV_EXPORT void CVBufferSetAttachment(CVBufferRef buffer, CFStringRef key, CFTypeRef value,
    CVAttachmentMode attachmentMode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return an attachment of a buffer. */
CV_EXPORT CFTypeRef CVBufferGetAttachment(CVBufferRef buffer, CFStringRef key,
    CVAttachmentMode *attachmentMode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove an attachment of a buffer. */
CV_EXPORT void CVBufferRemoveAttachment(CVBufferRef buffer, CFStringRef key) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove all attachments of a buffer. */
CV_EXPORT void CVBufferRemoveAllAttachments(CVBufferRef buffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the attachments of a buffer that have a mode. */
CV_EXPORT CFDictionaryRef CVBufferGetAttachments(CVBufferRef buffer,
    CVAttachmentMode attachmentMode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Set the attachments of a buffer from a dictionary. */
CV_EXPORT void CVBufferSetAttachments(CVBufferRef buffer, CFDictionaryRef theAttachments,
    CVAttachmentMode attachmentMode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Copy the attachments that propagate from one buffer to another. */
CV_EXPORT void CVBufferPropagateAttachments(CVBufferRef sourceBuffer,
    CVBufferRef destinationBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
