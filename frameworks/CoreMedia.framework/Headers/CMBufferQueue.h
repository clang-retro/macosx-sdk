/*
 * CMBufferQueue.h: a queue of Core Media buffers (such as sample
 * buffers), ordered by time, with triggers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMBUFFERQUEUE_H
#define CMBUFFERQUEUE_H

#include <CoreMedia/CMBase.h>
#include <CoreMedia/CMTime.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The error codes of the buffer queue functions. */
enum {
	kCMBufferQueueError_AllocationFailed = -12760,
	kCMBufferQueueError_RequiredParameterMissing = -12761,
	kCMBufferQueueError_InvalidCMBufferCallbacksStruct = -12762,
	kCMBufferQueueError_EnqueueAfterEndOfData = -12763,
	kCMBufferQueueError_QueueIsFull = -12764,
	kCMBufferQueueError_BadTriggerDuration = -12765,
	kCMBufferQueueError_CannotModifyQueueFromTriggerCallback = -12766,
	kCMBufferQueueError_InvalidTriggerCondition = -12767,
	kCMBufferQueueError_InvalidTriggerToken = -12768,
	kCMBufferQueueError_InvalidBuffer = -12769
};

/* A reference to a buffer queue, and to a buffer in it. */
typedef struct opaqueCMBufferQueue *CMBufferQueueRef;
typedef CFTypeRef CMBufferRef;

/* The callbacks that get the times and the state of a buffer, and compare two buffers. */
typedef CMTime (*CMBufferGetTimeCallback)(CMBufferRef buf, void *refcon);
typedef Boolean (*CMBufferGetBooleanCallback)(CMBufferRef buf, void *refcon);
typedef CFComparisonResult (*CMBufferCompareCallback)(CMBufferRef buf1, CMBufferRef buf2, void *refcon);

/* The callbacks that a buffer queue uses for its buffers. */
typedef struct {
	uint32_t version;
	void *refcon;
	CMBufferGetTimeCallback getDecodeTimeStamp;
	CMBufferGetTimeCallback getPresentationTimeStamp;
	CMBufferGetTimeCallback getDuration;
	CMBufferGetBooleanCallback isDataReady;
	CMBufferCompareCallback compare;
	CFStringRef dataBecameReadyNotification;
} CMBufferCallbacks;

/* Return the callbacks for sample buffers in the order of decoding. */
CM_EXPORT const CMBufferCallbacks *CMBufferQueueGetCallbacksForUnsortedSampleBuffers(void) CM_AVAILABLE_10_7;

/* Return the callbacks for sample buffers sorted by output presentation time. */
CM_EXPORT const CMBufferCallbacks *CMBufferQueueGetCallbacksForSampleBuffersSortedByOutputPTS(void)
    CM_AVAILABLE_10_7;

/* Make a buffer queue. */
CM_EXPORT OSStatus CMBufferQueueCreate(CFAllocatorRef allocator, CMItemCount capacity,
                                       const CMBufferCallbacks *callbacks,
                                       CMBufferQueueRef *queueOut) CM_AVAILABLE_10_7;

/* Return the Core Foundation type ID of buffer queues. */
CM_EXPORT CFTypeID CMBufferQueueGetTypeID(void) CM_AVAILABLE_10_7;

/* Add a buffer to a queue. */
CM_EXPORT OSStatus CMBufferQueueEnqueue(CMBufferQueueRef queue, CMBufferRef buf) CM_AVAILABLE_10_7;

/* Remove the first buffer of a queue and return it retained. */
CM_EXPORT CMBufferRef CMBufferQueueDequeueAndRetain(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Remove the first buffer of a queue and return it retained, if its data is ready. */
CM_EXPORT CMBufferRef CMBufferQueueDequeueIfDataReadyAndRetain(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return the first buffer of a queue, but do not remove it. */
CM_EXPORT CMBufferRef CMBufferQueueGetHead(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return true when a queue has no buffers. */
CM_EXPORT Boolean CMBufferQueueIsEmpty(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Mark the end of the data of a queue. */
CM_EXPORT OSStatus CMBufferQueueMarkEndOfData(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return true when the end of the data of a queue is marked. */
CM_EXPORT Boolean CMBufferQueueContainsEndOfData(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return true when the end of the data is marked and the queue is empty. */
CM_EXPORT Boolean CMBufferQueueIsAtEndOfData(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Remove all the buffers of a queue and the end of data mark. */
CM_EXPORT OSStatus CMBufferQueueReset(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Remove all the buffers of a queue; call a function for each buffer first. */
CM_EXPORT OSStatus CMBufferQueueResetWithCallback(CMBufferQueueRef queue,
                                                  void (*callback)(CMBufferRef buffer, void *refcon),
                                                  void *refcon) CM_AVAILABLE_10_7;

/* Return the number of buffers in a queue. */
CM_EXPORT CMItemCount CMBufferQueueGetBufferCount(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return the total duration of the buffers in a queue. */
CM_EXPORT CMTime CMBufferQueueGetDuration(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return the earliest decode time stamp of the buffers in a queue. */
CM_EXPORT CMTime CMBufferQueueGetMinDecodeTimeStamp(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return the decode time stamp of the first buffer of a queue. */
CM_EXPORT CMTime CMBufferQueueGetFirstDecodeTimeStamp(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return the earliest presentation time stamp of the buffers in a queue. */
CM_EXPORT CMTime CMBufferQueueGetMinPresentationTimeStamp(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return the presentation time stamp of the first buffer of a queue. */
CM_EXPORT CMTime CMBufferQueueGetFirstPresentationTimeStamp(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return the latest presentation time stamp of the buffers in a queue. */
CM_EXPORT CMTime CMBufferQueueGetMaxPresentationTimeStamp(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* Return the latest end time (presentation time plus duration) of the buffers in a queue. */
CM_EXPORT CMTime CMBufferQueueGetEndPresentationTimeStamp(CMBufferQueueRef queue) CM_AVAILABLE_10_7;

/* A reference to an installed trigger. */
typedef struct opaqueCMBufferQueueTriggerToken *CMBufferQueueTriggerToken;

/* The function that a trigger calls. */
typedef void (*CMBufferQueueTriggerCallback)(void *triggerRefcon, CMBufferQueueTriggerToken triggerToken);

/* The conditions of the triggers. */
typedef int32_t CMBufferQueueTriggerCondition;
enum {
	kCMBufferQueueTrigger_WhenDurationBecomesLessThan = 1,
	kCMBufferQueueTrigger_WhenDurationBecomesLessThanOrEqualTo = 2,
	kCMBufferQueueTrigger_WhenDurationBecomesGreaterThan = 3,
	kCMBufferQueueTrigger_WhenDurationBecomesGreaterThanOrEqualTo = 4,
	kCMBufferQueueTrigger_WhenMinPresentationTimeStampChanges = 5,
	kCMBufferQueueTrigger_WhenMaxPresentationTimeStampChanges = 6,
	kCMBufferQueueTrigger_WhenDataBecomesReady = 7,
	kCMBufferQueueTrigger_WhenEndOfDataReached = 8,
	kCMBufferQueueTrigger_WhenReset = 9,
	kCMBufferQueueTrigger_WhenBufferCountBecomesLessThan = 10,
	kCMBufferQueueTrigger_WhenBufferCountBecomesGreaterThan = 11
};

/* Install a trigger with a time threshold. */
CM_EXPORT OSStatus CMBufferQueueInstallTrigger(CMBufferQueueRef queue, CMBufferQueueTriggerCallback triggerCallback,
                                               void *triggerRefcon, CMBufferQueueTriggerCondition triggerCondition,
                                               CMTime triggerTime,
                                               CMBufferQueueTriggerToken *triggerTokenOut) CM_AVAILABLE_10_7;

/* Install a trigger with an integer threshold. */
CM_EXPORT OSStatus CMBufferQueueInstallTriggerWithIntegerThreshold(CMBufferQueueRef queue,
                                                                   CMBufferQueueTriggerCallback triggerCallback,
                                                                   void *triggerRefcon,
                                                                   CMBufferQueueTriggerCondition triggerCondition,
                                                                   CMItemCount triggerThreshold,
                                                                   CMBufferQueueTriggerToken *triggerTokenOut)
    CM_AVAILABLE_10_7;

/* Remove a trigger. */
CM_EXPORT OSStatus CMBufferQueueRemoveTrigger(CMBufferQueueRef queue,
                                              CMBufferQueueTriggerToken triggerToken) CM_AVAILABLE_10_7;

/* Return true when the condition of a trigger is true now. */
CM_EXPORT Boolean CMBufferQueueTestTrigger(CMBufferQueueRef queue,
                                           CMBufferQueueTriggerToken triggerToken) CM_AVAILABLE_10_7;

/* Call a function for each buffer of a queue; stop when it returns an error. */
CM_EXPORT OSStatus CMBufferQueueCallForEachBuffer(CMBufferQueueRef queue,
                                                  OSStatus (*callback)(CMBufferRef buffer, void *refcon),
                                                  void *refcon) CM_AVAILABLE_10_7;

/* The function that checks each buffer before a queue accepts it. */
typedef OSStatus (*CMBufferValidationCallback)(CMBufferQueueRef queue, CMBufferRef buf, void *validationRefCon);

/* Set the function that checks each buffer before a queue accepts it. */
CM_EXPORT OSStatus CMBufferQueueSetValidationCallback(CMBufferQueueRef queue,
                                                      CMBufferValidationCallback validationCallback,
                                                      void *validationRefCon) CM_AVAILABLE_10_7;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMBUFFERQUEUE_H */
