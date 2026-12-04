/*
 * AudioUnitUtilities.h: the parameter and event listeners of audio units.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AudioUnitUtilities_h__
#define __AudioUnitUtilities_h__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <AudioUnit/AudioUnit.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 && defined(__BLOCKS__)
#include <dispatch/dispatch.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* The parameter ID that matches all the parameters of an audio unit. */
enum {
	kAUParameterListener_AnyParameter = 0xFFFFFFFF
};

/* The types of audio unit event. */
typedef UInt32 AudioUnitEventType;
enum {
	kAudioUnitEvent_ParameterValueChange = 0,
	kAudioUnitEvent_BeginParameterChangeGesture = 1,
	kAudioUnitEvent_EndParameterChangeGesture = 2,
	kAudioUnitEvent_PropertyChange = 3
};

/* A parameter or a property listener. */
typedef struct AUListenerBase *AUParameterListenerRef;
typedef AUParameterListenerRef AUEventListenerRef;

/* An audio unit event: a parameter change or a property change. */
typedef struct AudioUnitEvent {
	AudioUnitEventType mEventType;
	union {
		AudioUnitParameter mParameter;
		AudioUnitProperty mProperty;
	} mArgument;
} AudioUnitEvent;

typedef void (*AUParameterListenerProc)(void *inRefCon, void *inObject, const AudioUnitParameter *inParameter, Float32 inValue);
typedef void (*AUEventListenerProc)(void *inCallbackRefCon, void *inObject, const AudioUnitEvent *inEvent, UInt64 inEventHostTime, Float32 inParameterValue);

extern OSStatus AUListenerCreate(AUParameterListenerProc inProc, void *inRefCon, CFRunLoopRef inRunLoop, CFStringRef inRunLoopMode, Float32 inNotificationInterval, AUParameterListenerRef *outListener) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUListenerDispose(AUParameterListenerRef inListener) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUListenerAddParameter(AUParameterListenerRef inListener, void *inObject, const AudioUnitParameter *inParameter) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUListenerRemoveParameter(AUParameterListenerRef inListener, void *inObject, const AudioUnitParameter *inParameter) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUParameterSet(AUParameterListenerRef inSendingListener, void *inSendingObject, const AudioUnitParameter *inParameter, Float32 inValue, UInt32 inBufferOffsetInFrames) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUParameterListenerNotify(AUParameterListenerRef inSendingListener, void *inSendingObject, const AudioUnitParameter *inParameter) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus AUEventListenerCreate(AUEventListenerProc inProc, void *inCallbackRefCon, CFRunLoopRef inRunLoop, CFStringRef inRunLoopMode, Float32 inNotificationInterval, Float32 inValueChangeGranularity, AUEventListenerRef *outListener) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 && defined(__BLOCKS__)
/* The blocks that a listener calls when a parameter changes or an event occurs. */
typedef void (^AUParameterListenerBlock)(void *inObject, const AudioUnitParameter *inParameter, AudioUnitParameterValue inValue);
typedef void (^AUEventListenerBlock)(void *inObject, const AudioUnitEvent *inEvent, UInt64 inEventHostTime, AudioUnitParameterValue inParameterValue);

/* Make a parameter listener that calls inBlock on inDispatchQueue. */
extern OSStatus AUListenerCreateWithDispatchQueue(AUParameterListenerRef *outListener, Float32 inNotificationInterval, dispatch_queue_t inDispatchQueue, AUParameterListenerBlock inBlock) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Make an event listener that calls inBlock on inDispatchQueue. */
extern OSStatus AUEventListenerCreateWithDispatchQueue(AUEventListenerRef *outListener, Float32 inNotificationInterval, Float32 inValueChangeGranularity, dispatch_queue_t inDispatchQueue, AUEventListenerBlock inBlock) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
extern OSStatus AUEventListenerAddEventType(AUEventListenerRef inListener, void *inObject, const AudioUnitEvent *inEvent) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AUEventListenerRemoveEventType(AUEventListenerRef inListener, void *inObject, const AudioUnitEvent *inEvent) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AUEventListenerNotify(AUEventListenerRef inSendingListener, void *inSendingObject, const AudioUnitEvent *inEvent) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Float32 AUParameterValueFromLinear(Float32 inLinearValue, const AudioUnitParameter *inParameter) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern Float32 AUParameterValueToLinear(Float32 inParameterValue, const AudioUnitParameter *inParameter) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern char *AUParameterFormatValue(Float64 inParameterValue, const AudioUnitParameter *inParameter, char *inTextBuffer, UInt32 inDigits) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
