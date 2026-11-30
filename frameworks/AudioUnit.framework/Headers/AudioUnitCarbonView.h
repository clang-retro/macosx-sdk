/*
 * AudioUnitCarbonView.h: the Carbon view component of an audio unit, a
 * Component Manager component that draws the controls of the unit in a
 * Carbon window.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Unit documentation. AudioUnit.h does
 * not include this header, because it needs Carbon. Float32Point is in
 * MacTypes.h.
 */
#ifndef __AudioUnitCarbonView_h__
#define __AudioUnitCarbonView_h__

#include <Carbon/Carbon.h>
#include <AudioUnit/AUComponent.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A Carbon view component instance. */
typedef ComponentInstance AudioUnitCarbonView;

enum {
	kAudioUnitCarbonViewComponentType = 'auvw',
	kAUCarbonViewSubType_Generic = 'gnrc'
};

/* The events that a view sends to its listener. */
enum {
	kAudioUnitCarbonViewEvent_MouseDownInControl = 0,
	kAudioUnitCarbonViewEvent_MouseUpInControl = 1
};
typedef SInt32 AudioUnitCarbonViewEventID;

typedef void (*AudioUnitCarbonViewEventListener)(void *inUserData,
		AudioUnitCarbonView inView, const AudioUnitParameter *inParameter,
		AudioUnitCarbonViewEventID inEvent, const void *inEventParam);

ComponentResult AudioUnitCarbonViewCreate(AudioUnitCarbonView inView,
		AudioUnit inAudioUnit, WindowRef inWindow, ControlRef inParentControl,
		const Float32Point *inLocation, const Float32Point *inSize,
		ControlRef *outControl);
ComponentResult AudioUnitCarbonViewSetEventListener(AudioUnitCarbonView inView,
		AudioUnitCarbonViewEventListener inCallback, void *inUserData);

/* The component selectors. */
enum {
	kAudioUnitCarbonViewRange = 0x0300,
	kAudioUnitCarbonViewCreateSelect = 0x0301,
	kAudioUnitCarbonViewSetEventListenerSelect = 0x0302
};

#ifdef __cplusplus
}
#endif

#endif /* __AudioUnitCarbonView_h__ */
