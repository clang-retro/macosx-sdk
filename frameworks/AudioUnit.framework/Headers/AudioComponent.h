/*
 * AudioComponent.h: find, open and register audio components (audio
 * units and codecs) without the Component Manager (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Unit documentation.
 */
#ifndef __AudioComponent_h__
#define __AudioComponent_h__

#include <AvailabilityMacros.h>
#include <CoreServices/CoreServices.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

#ifdef __cplusplus
extern "C" {
#endif

/* The description of a component. A zero field matches any value. */
typedef struct AudioComponentDescription {
	OSType componentType;
	OSType componentSubType;
	OSType componentManufacturer;
	UInt32 componentFlags;
	UInt32 componentFlagsMask;
} AudioComponentDescription;

/* The opaque reference to a component, and to an instance of one. */
typedef struct OpaqueAudioComponent *AudioComponent;
typedef struct ComponentInstanceRecord *AudioComponentInstance;

/* A method of a component plug-in. */
typedef OSStatus (*AudioComponentMethod)(void *self, ...);

/* The interface of a component plug-in: open, close and the lookup of
   the method of a selector. */
typedef struct AudioComponentPlugInInterface {
	OSStatus (*Open)(void *self, AudioComponentInstance mInstance);
	OSStatus (*Close)(void *self);
	AudioComponentMethod (*Lookup)(SInt16 selector);
	void *reserved;
} AudioComponentPlugInInterface;

/* The factory function of a component plug-in. */
typedef AudioComponentPlugInInterface *(*AudioComponentFactoryFunction)(const AudioComponentDescription *inDesc);

/* Return the next component after INCOMPONENT that matches INDESC.
   Give NULL as INCOMPONENT to find the first one. */
extern AudioComponent AudioComponentFindNext(AudioComponent inComponent, const AudioComponentDescription *inDesc) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the number of components that match INDESC. */
extern UInt32 AudioComponentCount(const AudioComponentDescription *inDesc) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Get the name of INCOMPONENT. The caller releases it. */
extern OSStatus AudioComponentCopyName(AudioComponent inComponent, CFStringRef *outName) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Get the description of INCOMPONENT. */
extern OSStatus AudioComponentGetDescription(AudioComponent inComponent, AudioComponentDescription *outDesc) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Get the version of INCOMPONENT. */
extern OSStatus AudioComponentGetVersion(AudioComponent inComponent, UInt32 *outVersion) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Open a new instance of INCOMPONENT. */
extern OSStatus AudioComponentInstanceNew(AudioComponent inComponent, AudioComponentInstance *outInstance) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Close the instance ININSTANCE. */
extern OSStatus AudioComponentInstanceDispose(AudioComponentInstance inInstance) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the component of the instance ININSTANCE. */
extern AudioComponent AudioComponentInstanceGetComponent(AudioComponentInstance inInstance) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return true when ININSTANCE implements the selector INSELECTORID. */
extern Boolean AudioComponentInstanceCanDo(AudioComponentInstance inInstance, SInt16 inSelectorID) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Register a component of the process with INDESC, INNAME, INVERSION
   and the factory function INFACTORY (10.7). */
extern AudioComponent AudioComponentRegister(const AudioComponentDescription *inDesc, CFStringRef inName, UInt32 inVersion, AudioComponentFactoryFunction inFactory) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 */

#endif /* __AudioComponent_h__ */
