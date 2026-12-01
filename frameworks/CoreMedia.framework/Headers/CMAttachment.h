/*
 * CMAttachment.h: the attachments (key and value pairs) of Core Media
 * objects such as sample buffers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMATTACHMENT_H
#define CMATTACHMENT_H

#include <CoreMedia/CMBase.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* An object that can have attachments. */
typedef CFTypeRef CMAttachmentBearerRef;

/* Tells if an attachment goes to the objects made from its bearer. */
typedef uint32_t CMAttachmentMode;
enum {
	kCMAttachmentMode_ShouldNotPropagate = 0,
	kCMAttachmentMode_ShouldPropagate = 1
};

/* Set an attachment of an object. */
CM_EXPORT void CMSetAttachment(CMAttachmentBearerRef target, CFStringRef key, CFTypeRef value,
                               CMAttachmentMode attachmentMode) CM_AVAILABLE_10_7;

/* Return an attachment of an object, and its mode. */
CM_EXPORT CFTypeRef CMGetAttachment(CMAttachmentBearerRef target, CFStringRef key,
                                    CMAttachmentMode *attachmentModeOut) CM_AVAILABLE_10_7;

/* Remove an attachment of an object. */
CM_EXPORT void CMRemoveAttachment(CMAttachmentBearerRef target, CFStringRef key) CM_AVAILABLE_10_7;

/* Remove all the attachments of an object. */
CM_EXPORT void CMRemoveAllAttachments(CMAttachmentBearerRef target) CM_AVAILABLE_10_7;

/* Return a dictionary of the attachments of an object that have a mode. */
CM_EXPORT CFDictionaryRef CMCopyDictionaryOfAttachments(CFAllocatorRef allocator, CMAttachmentBearerRef target,
                                                        CMAttachmentMode attachmentMode) CM_AVAILABLE_10_7;

/* Set the attachments of an object from a dictionary. */
CM_EXPORT void CMSetAttachments(CMAttachmentBearerRef target, CFDictionaryRef theAttachments,
                                CMAttachmentMode attachmentMode) CM_AVAILABLE_10_7;

/* Copy the attachments that propagate from one object to another. */
CM_EXPORT void CMPropagateAttachments(CMAttachmentBearerRef source,
                                      CMAttachmentBearerRef destination) CM_AVAILABLE_10_7;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMATTACHMENT_H */
