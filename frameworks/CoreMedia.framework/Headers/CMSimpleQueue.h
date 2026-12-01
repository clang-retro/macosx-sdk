/*
 * CMSimpleQueue.h: a lockless first-in first-out queue of pointers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMSIMPLEQUEUE_H
#define CMSIMPLEQUEUE_H

#include <CoreMedia/CMBase.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The error codes of the simple queue functions. */
enum {
	kCMSimpleQueueError_AllocationFailed = -12770,
	kCMSimpleQueueError_RequiredParameterMissing = -12771,
	kCMSimpleQueueError_ParameterOutOfRange = -12772,
	kCMSimpleQueueError_QueueIsFull = -12773
};

/* A reference to a simple queue. */
typedef struct opaqueCMSimpleQueue *CMSimpleQueueRef;

/* Return the Core Foundation type ID of simple queues. */
CM_EXPORT CFTypeID CMSimpleQueueGetTypeID(void) CM_AVAILABLE_10_7;

/* Make a simple queue that holds at most CAPACITY elements. */
CM_EXPORT OSStatus CMSimpleQueueCreate(CFAllocatorRef allocator, int32_t capacity,
                                       CMSimpleQueueRef *queueOut) CM_AVAILABLE_10_7;

/* Add an element to the end of a queue. */
CM_EXPORT OSStatus CMSimpleQueueEnqueue(CMSimpleQueueRef queue, const void *element) CM_AVAILABLE_10_7;

/* Remove the first element of a queue and return it (NULL when the queue is empty). */
CM_EXPORT const void *CMSimpleQueueDequeue(CMSimpleQueueRef queue) CM_AVAILABLE_10_7;

/* Return the first element of a queue, but do not remove it. */
CM_EXPORT const void *CMSimpleQueueGetHead(CMSimpleQueueRef queue) CM_AVAILABLE_10_7;

/* Remove all the elements of a queue. */
CM_EXPORT OSStatus CMSimpleQueueReset(CMSimpleQueueRef queue) CM_AVAILABLE_10_7;

/* Return the maximum number of elements of a queue. */
CM_EXPORT int32_t CMSimpleQueueGetCapacity(CMSimpleQueueRef queue) CM_AVAILABLE_10_7;

/* Return the number of elements in a queue. */
CM_EXPORT int32_t CMSimpleQueueGetCount(CMSimpleQueueRef queue) CM_AVAILABLE_10_7;

/* Return how full a queue is, from 0.0 (empty) to 1.0 (full). */
#define CMSimpleQueueGetFullness(queue)                                                                         \
	(CMSimpleQueueGetCapacity(queue) ? ((Float32)CMSimpleQueueGetCount(queue) / CMSimpleQueueGetCapacity(queue)) \
	                                 : 0.0F)

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMSIMPLEQUEUE_H */
