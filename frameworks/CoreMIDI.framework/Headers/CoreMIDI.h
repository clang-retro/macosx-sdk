/*
 * CoreMIDI.h: the umbrella header of CoreMIDI, the MIDI services of
 * Mac OS X.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef __CoreMIDI_h__
#define __CoreMIDI_h__

#include <CoreMIDI/MIDIServices.h>
#include <CoreMIDI/MIDISetup.h>
#include <CoreMIDI/MIDIThruConnection.h>

/* In Mac OS X 10.0, CoreMIDI also has the driver interface. From 10.1 it is in CoreMIDIServer. */
#include <AvailabilityMacros.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
#include <CoreMIDIServer/MIDIDriver.h>
#endif

#endif
