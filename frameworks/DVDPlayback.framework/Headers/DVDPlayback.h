/*
 * DVDPlayback.h: the DVD Playback framework (Mac OS X 10.3 and later):
 * play DVD-Video discs and VIDEO_TS folders in a window or on a display.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published DVD Playback documentation.
 */
#ifndef __DVDPLAYBACK_DVDPLAYBACK_H__
#define __DVDPLAYBACK_DVDPLAYBACK_H__

#include <AvailabilityMacros.h>
#include <Carbon/Carbon.h>
#include <Security/Authorization.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The result codes of the framework. */
typedef OSStatus DVDErrorCode;
enum {
	kDVDErrorUnknown = -70000,
	kDVDErrorInitializingLib = -70001,
	kDVDErrorUninitializedLib = -70002,
	kDVDErrorNotAllowedDuringPlayback = -70003,
	kDVDErrorUnassignedGrafPort = -70004,
	kDVDErrorAlreadyPlaying = -70005,
	kDVDErrorNoFatalErrCallBack = -70006,
	kDVDErrorIsAlreadySleeping = -70007,
	kDVDErrorDontNeedWakeup = -70008,
	kDVDErrorTimeOutOfRange = -70009,
	kDVDErrorUserActionNoOp = -70010,
	kDVDErrorMissingDrive = -70011,
	kDVDErrorNotSupportedConfiguration = -70012,
	kDVDErrorNotSupportedFunction = -70013,
	kDVDErrorNoValidMedia = -70014,
	kDVDErrorWrongParam = -70015,
	kDVDErrorMissingGraphicsDevice = -70016,
	kDVDErrorGraphicsDevice = -70017,
	kDVDErrorPlaybackOpen = -70018,
	kDVDErrorInvalidRegionCode = -70019,
	kDVDErrorRgnMgrInstall = -70020,
	kDVDErrorMismatchedRegionCode = -70021,
	kDVDErrorNoMoreRegionSets = -70022,
	kDVDErrordRegionCodeUninitialized = -70023,
	kDVDErrorAuthentification = -70024,
	kDVDErrorOutOfVideoMemory = -70025,
	kDVDErrorNoAudioOutputDevice = -70026,
	kDVDErrorSystem = -70027,
	kDVDErrorNavigation = -70028
};

/* The state of the playback. */
typedef SInt32 DVDState;
enum {
	kDVDStateUnknown = 0,
	kDVDStatePlaying = 1,
	kDVDStatePlayingStill = 2,
	kDVDStatePaused = 3,
	kDVDStateStopped = 4,
	kDVDStateScanning = 5,
	kDVDStateIdle = 6,
	kDVDStatePlayingSlow = 7
};

/* The menus of a disc. */
typedef UInt32 DVDMenu;
enum {
	kDVDMenuTitle = 0,
	kDVDMenuRoot = 1,
	kDVDMenuSubPicture = 2,
	kDVDMenuAudio = 3,
	kDVDMenuAngle = 4,
	kDVDMenuPTT = 5,
	kDVDMenuNone = 6
};

/* The keys of the remote control. */
typedef UInt32 DVDUserNavigation;
enum {
	kDVDUserNavigationMoveUp = 1,
	kDVDUserNavigationMoveDown = 2,
	kDVDUserNavigationMoveLeft = 3,
	kDVDUserNavigationMoveRight = 4,
	kDVDUserNavigationEnter = 5
};

/* The direction and the speed of a scan. */
typedef SInt8 DVDScanDirection;
enum {
	kDVDScanDirectionForward = 0,
	kDVDScanDirectionBackward = 1
};

typedef SInt16 DVDScanRate;
enum {
	kDVDScanRateOneEigth = -8,
	kDVDScanRateOneFourth = -4,
	kDVDScanRateOneHalf = -2,
	kDVDScanRate1x = 1,
	kDVDScanRate2x = 2,
	kDVDScanRate4x = 4,
	kDVDScanRate8x = 8,
	kDVDScanRate16x = 16,
	kDVDScanRate32x = 32
};

/* The aspect ratio of the video. */
typedef SInt16 DVDAspectRatio;
enum {
	kDVDAspectRatioUninitialized = 0,
	kDVDAspectRatio4x3 = 1,
	kDVDAspectRatio4x3PanAndScan = 2,
	kDVDAspectRatio16x9 = 3,
	kDVDAspectRatioLetterBox = 4
};

/* The video standard. */
typedef SInt16 DVDFormat;
enum {
	kDVDFormatUninitialized = 0,
	kDVDFormatNTSC = 1,
	kDVDFormatPAL = 2,
	kDVDFormatNTSC_HDTV = 3,
	kDVDFormatPAL_HDTV = 4
};

/* The format of an audio stream. */
typedef SInt16 DVDAudioFormat;
enum {
	kDVDAudioUnknownFormat = 0,
	kDVDAudioAC3Format = 1,
	kDVDAudioMPEG1Format = 2,
	kDVDAudioMPEG2Format = 3,
	kDVDAudioPCMFormat = 4,
	kDVDAudioDTSFormat = 5,
	kDVDAudioSDDSFormat = 6
};

/* The audio output modes. */
typedef SInt32 DVDAudioMode;
enum {
	kDVDAudioModeUninitialized = 0,
	kDVDAudioModeProLogic = 1 << 0,
	kDVDAudioModeSPDIF = 1 << 1
};

/* The region codes of discs and drives. */
typedef UInt32 DVDRegionCode;
enum {
	kDVDRegionCodeUninitialized = 0xff,
	kDVDRegionCode1 = 0xfe,
	kDVDRegionCode2 = 0xfd,
	kDVDRegionCode3 = 0xfb,
	kDVDRegionCode4 = 0xf7,
	kDVDRegionCode5 = 0xef,
	kDVDRegionCode6 = 0xdf,
	kDVDRegionCode7 = 0xbf,
	kDVDRegionCode8 = 0x7f
};

/* The domain of the DVD virtual machine. */
typedef UInt32 DVDDomainCode;
enum {
	kDVDFPDomain = 0,
	kDVDVMGMDomain = 1,
	kDVDVTSMDomain = 2,
	kDVDTTDomain = 3,
	kDVDSTOPDomain = 4,
	kDVDAMGMDomain = 5,
	kDVDTTGRDomain = 6
};

/* Languages are four-character codes. */
typedef OSType DVDLanguageCode;

/* The kinds of audio streams. */
typedef UInt32 DVDAudioExtensionCode;
enum {
	kDVDAudioExtensionCodeNotSpecified = 0,
	kDVDAudioExtensionCodeNormalCaptions = 1,
	kDVDAudioExtensionCodeNVisualImpaired = 2,
	kDVDAudioExtensionCodeDirectorsComment1 = 3,
	kDVDAudioExtensionCodeDirectorsComment2 = 4
};

/* The kinds of subpicture streams. */
typedef UInt32 DVDSubpictureExtensionCode;
enum {
	kDVDSubpictureExtensionCodeNotSpecified = 0,
	kDVDSubpictureExtensionCodeCaptionNormalSize = 1,
	kDVDSubpictureExtensionCodeCaptionBiggerSize = 2,
	kDVDSubpictureExtensionCodeCaptionChildrenSize = 3,
	kDVDSubpictureExtensionCodeClosedCaptionNormalSize = 5,
	kDVDSubpictureExtensionCodeClosedCaptionBiggerSize = 6,
	kDVDSubpictureExtensionCodeClosedCaptionChildrenSize = 7,
	kDVDSubpictureExtensionCodeForcedCaptions = 9,
	kDVDSubpictureExtensionDirectorsCommentNormalSize = 13,
	kDVDSubpictureExtensionDirectorsCommentBiggerSize = 14,
	kDVDSubpictureExtensionDirectorsCommentChildrenSize = 15
};

/* Time positions in seconds, and the kinds of time. */
typedef UInt32 DVDTimePosition;
typedef SInt16 DVDTimeCode;
enum {
	kDVDTimeCodeUninitialized = 0,
	kDVDTimeCodeElapsedSeconds = 1,
	kDVDTimeCodeRemainingSeconds = 2,
	kDVDTimeCodeTitleDurationSeconds = 3,
	kDVDTimeCodeChapterElapsedSeconds = 4,
	kDVDTimeCodeChapterRemainingSeconds = 5,
	kDVDTimeCodeChapterDurationSeconds = 6
};

/* The unique identifier of a disc. */
typedef UInt8 DVDDiscID[8];

/* The events that a program can get with a callback. */
typedef UInt32 DVDEventCode;
enum {
	kDVDEventTitle = 1,
	kDVDEventPTT = 2,
	kDVDEventValidUOP = 3,
	kDVDEventAngle = 4,
	kDVDEventAudioStream = 5,
	kDVDEventSubpictureStream = 6,
	kDVDEventDisplayMode = 7,
	kDVDEventDomain = 8,
	kDVDEventBitrate = 9,
	kDVDEventStill = 10,
	kDVDEventPlayback = 11,
	kDVDEventVideoStandard = 12,
	kDVDEventStreams = 13,
	kDVDEventScanSpeed = 14,
	kDVDEventMenuCalled = 15,
	kDVDEventParental = 16,
	kDVDEventPGC = 17,
	kDVDEventGPRM = 18,
	kDVDEventRegionMismatch = 19,
	kDVDEventTitleTime = 20,
	kDVDEventSubpictureStreamNumbers = 21,
	kDVDEventAudioStreamNumbers = 22,
	kDVDEventAngleNumbers = 23,
	kDVDEventError = 24,
	kDVDEventCCInfo = 25,
	kDVDEventChapterTime = 26
};

typedef void *DVDEventCallBackRef;
typedef void (*DVDEventCallBackFunctionPtr)(DVDEventCode inEventCode, UInt32 inEventValue1, UInt32 inEventValue2, UInt32 inRefCon);
typedef void (*DVDFatalErrCallBackFunctionPtr)(DVDErrorCode inError, UInt32 inRefCon);

/* Start and stop the framework. */
extern OSStatus DVDInitialize(void);
extern void DVDDispose(void);

/* Media. */
extern OSStatus DVDIsValidMediaRef(FSRef *inRef, Boolean *outIsValid);
extern OSStatus DVDHasMedia(Boolean *outHasMedia);
extern OSStatus DVDOpenMediaFile(FSRef *inFile);
extern OSStatus DVDCloseMediaFile(void);
extern OSStatus DVDOpenMediaVolume(FSRef *inVolume);
extern OSStatus DVDCloseMediaVolume(void);
extern OSStatus DVDGetMediaUniqueID(DVDDiscID outDiscID);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Media given by a URL (10.6 and later). */
extern OSStatus DVDIsValidMediaURL(CFURLRef inRef, Boolean *outIsValid) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern OSStatus DVDOpenMediaFileWithURL(CFURLRef inFile) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern OSStatus DVDOpenMediaVolumeWithURL(CFURLRef inVolume) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
extern OSStatus DVDGetMediaVolumeName(char **outDiscVolumeName);
extern OSStatus DVDGetMediaVolumeCFName(CFStringRef *outDiscVolumeCFName) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The video output: a graphics device or display, and a window. */
extern OSStatus DVDIsSupportedDevice(GDHandle inDevice, Boolean *outSupported);
extern OSStatus DVDSwitchToDevice(GDHandle inDevice, Boolean *outSupported);
extern OSStatus DVDSetVideoDevice(GDHandle inDevice);
extern OSStatus DVDGetVideoDevice(GDHandle *outDevice);
extern OSStatus DVDIsSupportedDisplay(CGDirectDisplayID inDisplay, Boolean *outSupported);
extern OSStatus DVDSwitchToDisplay(CGDirectDisplayID inDisplay, Boolean *outSupported);
extern OSStatus DVDSetVideoDisplay(CGDirectDisplayID inDisplay);
extern OSStatus DVDGetVideoDisplay(CGDirectDisplayID *outDisplay);
extern OSStatus DVDSetVideoPort(CGrafPtr inVidPort);
extern OSStatus DVDGetVideoPort(CGrafPtr *outVidPort);
extern OSStatus DVDSetVideoWindowID(UInt32 inWindowID);
extern OSStatus DVDGetVideoWindowID(UInt32 *outWindowID);
extern OSStatus DVDSetVideoBounds(Rect *inPortRect);
extern OSStatus DVDGetVideoBounds(Rect *outPortRect);
extern OSStatus DVDGetVideoKeyColor(RGBColor *outKeyColor);
extern OSStatus DVDGetNativeVideoSize(UInt16 *outWidth, UInt16 *outHeight);
extern OSStatus DVDGetAspectRatio(DVDAspectRatio *outRatio);
extern OSStatus DVDSetAspectRatio(DVDAspectRatio inRatio);
extern OSStatus DVDGetFormatStandard(DVDFormat *outFormat);
extern OSStatus DVDUpdateVideo(void);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
extern OSStatus DVDSetVideoWindowRef(WindowRef inWindowRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus DVDGetVideoWindowRef(WindowRef *outWindowRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus DVDSetVideoCGBounds(CGRect *inRect) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus DVDGetVideoCGBounds(CGRect *outRect) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Audio. */
extern OSStatus DVDGetAudioStreamFormat(DVDAudioFormat *outFormat, UInt32 *outBitsPerSample, UInt32 *outSamplesPerSecond, UInt32 *outChannels);
extern OSStatus DVDGetAudioStreamFormatByStream(UInt32 inStreamNum, DVDAudioFormat *outFormat, UInt32 *outBitsPerSample, UInt32 *outSamplesPerSecond, UInt32 *outChannels) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus DVDGetAudioOutputModeCapabilities(DVDAudioMode *outModes);
extern OSStatus DVDSetAudioOutputMode(DVDAudioMode inMode);
extern OSStatus DVDGetAudioOutputMode(DVDAudioMode *outMode);
extern OSStatus DVDGetSPDIFDataOutDeviceCount(UInt32 *outCount);
extern OSStatus DVDGetSPDIFDataOutDeviceCFName(UInt32 inIndex, CFStringRef *outName);
extern OSStatus DVDSetSPDIFDataOutDevice(UInt32 inIndex);
extern OSStatus DVDGetSPDIFDataOutDevice(UInt32 *outIndex);
extern OSStatus DVDGetAudioVolumeInfo(UInt16 *outMinVolume, UInt16 *outCurVolume, UInt16 *outMaxVolume);
extern OSStatus DVDSetAudioVolume(UInt16 inVolume);
extern OSStatus DVDGetAudioVolume(UInt16 *outVolume);
extern OSStatus DVDMute(Boolean inMute);
extern OSStatus DVDIsMuted(Boolean *outIsMuted);

/* Play. */
extern OSStatus DVDIsPlaying(Boolean *outIsPlaying);
extern OSStatus DVDIsPaused(Boolean *outIsPaused);
extern OSStatus DVDPlay(void);
extern OSStatus DVDGetState(DVDState *outState);
extern OSStatus DVDPause(void);
extern OSStatus DVDResume(void);
extern OSStatus DVDStop(void);
extern OSStatus DVDScan(DVDScanRate inRate, DVDScanDirection inDirection);
extern OSStatus DVDGetScanRate(DVDScanRate *outRate, DVDScanDirection *outDirection);
extern OSStatus DVDStepFrame(DVDScanDirection inDirection);
extern OSStatus DVDSleep(void);
extern OSStatus DVDWakeUp(void);
extern OSStatus DVDIdle(void);

/* Menus and buttons. */
extern OSStatus DVDIsOnMenu(Boolean *outOnMenu, DVDMenu *outMenu);
extern OSStatus DVDHasMenu(DVDMenu inMenu, Boolean *outHasMenu);
extern OSStatus DVDGoToMenu(DVDMenu inMenu);
extern OSStatus DVDReturnToTitle(void);
extern OSStatus DVDGoBackOneLevel(void);
extern OSStatus DVDDoUserNavigation(DVDUserNavigation inNavigation);
extern OSStatus DVDDoMenuClick(Point inPortPt, SInt32 *outIndex);
extern OSStatus DVDDoMenuMouseOver(Point inPortPt, SInt32 *outIndex);
extern OSStatus DVDDoButtonActivate(SInt32 inIndex) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Gets the number of buttons of the menu, the selected button, the button that is activated automatically, and the first and number of user buttons. */
extern OSStatus DVDGetButtoninfo(UInt32 *numberOfButtons, UInt32 *selectedButton, UInt32 *forcedActivateButton, UInt32 *userButtonOffset, UInt32 *numberOfUserButtons) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Gets the rectangle of the button INDEX and whether the button is activated when it is selected. */
extern OSStatus DVDGetButtonPosition(UInt32 index, CGRect *outRect, UInt32 *autoAction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Gets the value of the general parameter register INDEX. */
extern OSStatus DVDGetGPRMValue(UInt32 index, UInt32 *value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
extern OSStatus DVDDoMenuCGClick(CGPoint *inPoint, SInt32 *outIndex) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus DVDDoMenuCGMouseOver(CGPoint *inPoint, SInt32 *outIndex) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Titles, chapters and angles. */
extern OSStatus DVDGetNumTitles(UInt16 *outNumTitles);
extern OSStatus DVDSetTitle(UInt16 inTitleNum);
extern OSStatus DVDGetTitle(UInt16 *outTitleNum);
extern OSStatus DVDGetNumChapters(UInt16 inTitleNum, UInt16 *outNumChapters);
extern OSStatus DVDSetChapter(UInt16 inChapterNum);
extern OSStatus DVDGetChapter(UInt16 *outChapterNum);
extern OSStatus DVDHasPreviousChapter(Boolean *outHasChapter);
extern OSStatus DVDHasNextChapter(Boolean *outHasChapter);
extern OSStatus DVDNextChapter(void);
extern OSStatus DVDPreviousChapter(void);
extern OSStatus DVDGetNumAngles(UInt16 *outNumAngles);
extern OSStatus DVDSetAngle(UInt16 inAngleNum);
extern OSStatus DVDGetAngle(UInt16 *outAngleNum);

/* Time. */
extern OSStatus DVDGetTime(DVDTimeCode inTimeCodeType, DVDTimePosition *outTime, UInt16 *outFrames);
extern OSStatus DVDSetTime(DVDTimePosition inTime, UInt16 inFrames);

/* Subpictures and audio streams, and their languages. */
extern OSStatus DVDDisplaySubPicture(Boolean inDisplay);
extern OSStatus DVDIsDisplayingSubPicture(Boolean *outDisplayingSubPicture);
extern OSStatus DVDGetNumSubPictureStreams(UInt16 *outNumStreams);
extern OSStatus DVDSetSubPictureStream(UInt16 inStreamNum);
extern OSStatus DVDGetSubPictureStream(UInt16 *outStreamNum);
extern OSStatus DVDGetNumAudioStreams(UInt16 *outNumStreams);
extern OSStatus DVDSetAudioStream(UInt16 inStreamNum);
extern OSStatus DVDGetAudioStream(UInt16 *outStreamNum);
extern OSStatus DVDSetDefaultSubPictureLanguageCode(DVDLanguageCode inCode, DVDSubpictureExtensionCode inExtension);
extern OSStatus DVDGetSubPictureLanguageCode(DVDLanguageCode *outCode, DVDSubpictureExtensionCode *outExtension);
extern OSStatus DVDGetSubPictureLanguageCodeByStream(UInt16 inStreamNum, DVDLanguageCode *outCode, DVDSubpictureExtensionCode *outExtension);
extern OSStatus DVDSetDefaultAudioLanguageCode(DVDLanguageCode inCode, DVDAudioExtensionCode inExtension);
extern OSStatus DVDGetAudioLanguageCode(DVDLanguageCode *outCode, DVDAudioExtensionCode *outExtension);
extern OSStatus DVDGetAudioLanguageCodeByStream(UInt16 inStreamNum, DVDLanguageCode *outCode, DVDAudioExtensionCode *outExtension);
extern OSStatus DVDSetDefaultMenuLanguageCode(DVDLanguageCode inCode);
extern OSStatus DVDGetMenuLanguageCode(DVDLanguageCode *outCode);

/* Bookmarks. */
extern OSStatus DVDGetBookmark(void *outBookMarkData, UInt32 *ioBookMarkDataSize);
extern OSStatus DVDGotoBookmark(void *inBookMarkData, UInt32 inBookMarkDataSize);
extern OSStatus DVDGetLastPlayBookmark(void *outBookMarkData, UInt32 *ioBookMarkDataSize);
extern OSStatus DVDSetLastPlayBookmark(void *inBookMarkData, UInt32 inBookMarkDataSize);
extern OSStatus DVDClearLastPlayBookmark(void);

/* Region codes. */
extern OSStatus DVDGetDiscRegionCode(DVDRegionCode *outCode);
extern OSStatus DVDGetDriveRegionCode(DVDRegionCode *outCode, SInt16 *outNumberChangesLeft);
extern OSStatus DVDSetDriveRegionCode(DVDRegionCode inCode, AuthorizationRef inAuthorization);

/* Web access to the content of a disc. */
extern OSStatus DVDEnableWebAccess(Boolean inEnable);

/* Callbacks. */
extern OSStatus DVDSetFatalErrorCallBack(DVDFatalErrCallBackFunctionPtr inCallBackProc, UInt32 inRefCon);
extern OSStatus DVDRegisterEventCallBack(DVDEventCallBackFunctionPtr inCallBackProc, DVDEventCode *inCode, UInt32 inCodeCount, UInt32 inRefCon, DVDEventCallBackRef *outCallBackID);
extern OSStatus DVDUnregisterEventCallBack(DVDEventCallBackRef inCallBackID);
extern Boolean DVDIsRegisteredEventCallBack(DVDEventCallBackRef inCallBackID);
extern OSStatus DVDSetTimeEventRate(UInt32 inMilliseconds);
extern OSStatus DVDGetTimeEventRate(UInt32 *outMilliseconds);

#ifdef __cplusplus
}
#endif

#endif /* __DVDPLAYBACK_DVDPLAYBACK_H__ */
