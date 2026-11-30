/*
 * AudioToolbox.h: the umbrella header of the AudioToolbox framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AudioToolbox_h__
#define __AudioToolbox_h__

#include <stdio.h>
#include <AvailabilityMacros.h>
#include <CoreServices/CoreServices.h>

#include <AudioToolbox/AudioConverter.h>
#include <AudioToolbox/AudioFile.h>
#include <AudioToolbox/AudioFileComponent.h>
#include <AudioToolbox/AudioFileStream.h>
#include <AudioToolbox/AudioFormat.h>
#include <AudioToolbox/AudioQueue.h>
#include <AudioToolbox/AudioServices.h>
#include <AudioToolbox/AUGraph.h>
#include <AudioToolbox/AudioUnitUtilities.h>
#include <AudioToolbox/AUMIDIController.h>
#include <AudioToolbox/CoreAudioClock.h>
#include <AudioToolbox/DefaultAudioOutput.h>
#include <AudioToolbox/ExtendedAudioFile.h>
#include <AudioToolbox/MusicPlayer.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Print a description of a graph, a sequence or a track to stdout or to a file. */
extern void CAShow(void *inObject) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void CAShowFile(void *inObject, FILE *inFile) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Get the name of a DLS or SoundFont bank. */
extern OSStatus GetNameFromSoundBank(const FSRef *inSoundBankRef, CFStringRef *outName) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus CopyNameFromSoundBank(const FSRef *inSoundBankRef, CFStringRef *outName) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
