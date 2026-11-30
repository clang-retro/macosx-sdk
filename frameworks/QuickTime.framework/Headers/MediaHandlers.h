/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/MediaHandlers*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __MEDIAHANDLERS__
#define __MEDIAHANDLERS__

#include <CoreServices/CoreServices.h>
#include <ApplicationServices/ApplicationServices.h>
#include <AvailabilityMacros.h>
#include <QuickTime/ImageCompression.h>
#include <QuickTime/Movies.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct GetMovieCompleteParams GetMovieCompleteParams;

enum {
    handlerHasSpatial = 1,
    handlerCanClip = 2,
    handlerCanMatte = 4,
    handlerCanTransferMode = 8,
    handlerNeedsBuffer = 16,
    handlerNoIdle = 32,
    handlerNoScheduler = 64,
    handlerWantsTime = 128,
    handlerCGrafPortOnly = 256,
};

enum {
    mMustDraw = 8,
    mAtEnd = 16,
    mPreflightDraw = 32,
};

enum {
    mDidDraw = 1,
    mNeedsToDraw = 4,
};

struct GetMovieCompleteParams {
    SInt16 version;
    Movie theMovie;
    Track theTrack;
    Media theMedia;
    TimeScale movieScale;
    TimeScale mediaScale;
    TimeValue movieDuration;
    TimeValue trackDuration;
    TimeValue mediaDuration;
    Fixed effectiveRate;
    TimeBase timeBase;
    SInt16 volume;
    Fixed width;
    Fixed height;
    MatrixRecord trackMovieMatrix;
    CGrafPtr moviePort;
    GDHandle movieGD;
    PixMapHandle trackMatte;
};

enum {
    kMediaInitializeSelect = 1281,
    kMediaSetHandlerCapabilitiesSelect = 1282,
    kMediaIdleSelect = 1283,
    kMediaGetMediaInfoSelect = 1284,
    kMediaPutMediaInfoSelect = 1285,
    kMediaSetActiveSelect = 1286,
    kMediaSetRateSelect = 1287,
    kMediaGGetStatusSelect = 1288,
    kMediaTrackEditedSelect = 1289,
    kMediaSetMediaTimeScaleSelect = 1290,
    kMediaSetMovieTimeScaleSelect = 1291,
    kMediaSetGWorldSelect = 1292,
    kMediaSetDimensionsSelect = 1293,
    kMediaSetClipSelect = 1294,
    kMediaSetMatrixSelect = 1295,
    kMediaGetTrackOpaqueSelect = 1296,
    kMediaSetGraphicsModeSelect = 1297,
    kMediaGetGraphicsModeSelect = 1298,
    kMediaGSetVolumeSelect = 1299,
    kMediaSetSoundBalanceSelect = 1300,
    kMediaGetSoundBalanceSelect = 1301,
    kMediaGetNextBoundsChangeSelect = 1302,
    kMediaGetSrcRgnSelect = 1303,
    kMediaPrerollSelect = 1304,
};

extern ComponentResult MediaInitialize(ComponentInstance ci, GetMovieCompleteParams *gmc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetHandlerCapabilities(ComponentInstance ci, SInt32 flags, SInt32 flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaIdle(ComponentInstance ci, TimeValue atMediaTime, SInt32 flagsIn, SInt32 *flagsOut, const TimeRecord *movieTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetMediaInfo(ComponentInstance ci, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaPutMediaInfo(ComponentInstance ci, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetActive(ComponentInstance ci, Boolean enableMedia) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetRate(ComponentInstance ci, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGGetStatus(ComponentInstance ci, ComponentResult *statusErr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaTrackEdited(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetMediaTimeScale(ComponentInstance ci, TimeScale newTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetMovieTimeScale(ComponentInstance ci, TimeScale newTimeScale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetGWorld(ComponentInstance ci, CGrafPtr aPort, GDHandle aGD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetDimensions(ComponentInstance ci, Fixed width, Fixed height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetClip(ComponentInstance ci, RgnHandle theClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSetMatrix(ComponentInstance ci, MatrixRecord *trackMovieMatrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetTrackOpaque(ComponentInstance ci, Boolean *trackIsOpaque) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGSetVolume(ComponentInstance ci, SInt16 volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetNextBoundsChange(ComponentInstance ci, TimeValue *when) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaGetSrcRgn(ComponentInstance ci, RgnHandle rgn, TimeValue atMediaTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaPreroll(ComponentInstance ci, TimeValue time, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaSampleDescriptionChanged(ComponentInstance ci, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MediaHasCharacteristic(ComponentInstance ci, OSType characteristic, Boolean *hasIt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MEDIAHANDLERS__ */
