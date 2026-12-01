/*
 * CMIOHardwareDevice.h: the devices of the Core Media I/O hardware
 * abstraction layer.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media I/O documentation.
 */
#ifndef CMIOHARDWAREDEVICE_H
#define CMIOHARDWAREDEVICE_H

#include <CoreMediaIO/CMIOHardwareStream.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The ID of a device, and the type of the selectors of device properties. */
typedef CMIOObjectID CMIODeviceID;
typedef CMIOObjectPropertySelector CMIODevicePropertyID;

/* The number of streams of a device and the number of channels of each stream. */
struct CMIODeviceStreamConfiguration {
	UInt32 mNumberStreams;
	UInt32 mNumberChannels[1];
};
typedef struct CMIODeviceStreamConfiguration CMIODeviceStreamConfiguration;

/* An AV/C command to a device and the buffer for its response. */
struct CMIODeviceAVCCommand {
	UInt8 *mCommand;
	UInt32 mCommandLength;
	UInt8 *mResponse;
	UInt32 mResponseLength;
	UInt32 mResponseUsed;
};
typedef struct CMIODeviceAVCCommand CMIODeviceAVCCommand;

/* An RS-422 command to a device and the buffer for its response. */
struct CMIODeviceRS422Command {
	UInt8 *mCommand;
	UInt32 mCommandLength;
	UInt8 *mResponse;
	UInt32 mResponseLength;
	UInt32 mResponseUsed;
};
typedef struct CMIODeviceRS422Command CMIODeviceRS422Command;

/* The function that gives the SMPTE time of a device. */
typedef OSStatus (*CMIODeviceGetSMPTETimeProc)(void *refCon, UInt64 *frameCount, Boolean *isDropFrame,
                                               UInt32 *tolerance);

/* The value of kCMIODevicePropertySMPTETimeCallback. */
struct CMIODeviceSMPTETimeCallback {
	CMIODeviceGetSMPTETimeProc mGetSMPTETimeProc;
	void *mRefCon;
};
typedef struct CMIODeviceSMPTETimeCallback CMIODeviceSMPTETimeCallback;

/* The class of devices. */
enum {
	kCMIODeviceClassID = 'adev'
};

/* The ID of no device. */
enum {
	kCMIODeviceUnknown = 0
};

/* The values of kCMIODevicePropertyAVCDeviceType. */
enum {
	kCMIOAVCDeviceType_Unknown = 'unkn',
	kCMIOAVCDeviceType_DV_NTSC = 'dvc ',
	kCMIOAVCDeviceType_DV_PAL = 'dvcp',
	kCMIOAVCDeviceType_DVCPro_NTSC = 'dvpn',
	kCMIOAVCDeviceType_DVCPro_PAL = 'dvpp',
	kCMIOAVCDeviceType_DVCPro50_NTSC = 'dv5n',
	kCMIOAVCDeviceType_DVCPro50_PAL = 'dv5p',
	kCMIOAVCDeviceType_DVCPro100_NTSC = 'dv1n',
	kCMIOAVCDeviceType_DVCPro100_PAL = 'dv1p',
	kCMIOAVCDeviceType_DVCPro100_720p = 'dvhp',
	kCMIOAVCDeviceType_DVCProHD_1080i50 = 'dvh5',
	kCMIOAVCDeviceType_DVCProHD_1080i60 = 'dvh6',
	kCMIOAVCDeviceType_MPEG2 = 'mpg2'
};

/* The values of kCMIODevicePropertyAVCDeviceSignalMode. */
enum {
	kCMIODeviceAVCSignalModeSD525_60 = 0x00,
	kCMIODeviceAVCSignalModeSDL525_60 = 0x04,
	kCMIODeviceAVCSignalModeHD1125_60 = 0x08,
	kCMIODeviceAVCSignalModeSD625_50 = 0x80,
	kCMIODeviceAVCSignalModeSDL625_50 = 0x84,
	kCMIODeviceAVCSignalModeHD1250_50 = 0x88,
	kCMIODeviceAVCSignalModeMPEG25Mbps_60 = 0x10,
	kCMIODeviceAVCSignalModeHDV1_60 = 0x10,
	kCMIODeviceAVCSignalModeMPEG12Mbps_60 = 0x14,
	kCMIODeviceAVCSignalModeMPEG6Mbps_60 = 0x18,
	kCMIODeviceAVCSignalModeMPEG25Mbps_50 = 0x90,
	kCMIODeviceAVCSignalModeHDV1_50 = 0x90,
	kCMIODeviceAVCSignalModeMPEG12Mbps_50 = 0x94,
	kCMIODeviceAVCSignalModeMPEG6Mbps_50 = 0x98,
	kCMIODeviceAVCSignalModeDVHS = 0x01,
	kCMIODeviceAVCSignalModeVHSNTSC = 0x05,
	kCMIODeviceAVCSignalModeVHSMPAL = 0x25,
	kCMIODeviceAVCSignalModeVHSPAL = 0xA5,
	kCMIODeviceAVCSignalModeVHSNPAL = 0xB5,
	kCMIODeviceAVCSignalModeVHSSECAM = 0xC5,
	kCMIODeviceAVCSignalModeVHSMESECAM = 0xD5,
	kCMIODeviceAVCSignalModeSVHS525_60 = 0x0D,
	kCMIODeviceAVCSignalModeSVHS625_50 = 0xED,
	kCMIODeviceAVCSignalMode8mmNTSC = 0x06,
	kCMIODeviceAVCSignalMode8mmPAL = 0x86,
	kCMIODeviceAVCSignalModeHi8NTSC = 0x0E,
	kCMIODeviceAVCSignalModeHi8PAL = 0x8E,
	kCMIODeviceAVCSignalModeMicroMV12Mbps_60 = 0x24,
	kCMIODeviceAVCSignalModeMicroMV6Mbps_60 = 0x28,
	kCMIODeviceAVCSignalModeMicroMV12Mbps_50 = 0xA4,
	kCMIODeviceAVCSignalModeMicroMV6Mbps_50 = 0xA8,
	kCMIODeviceAVCSignalModeAudio = 0x20,
	kCMIODeviceAVCSignalModeHDV2_60 = 0x1A,
	kCMIODeviceAVCSignalModeHDV2_50 = 0x9A,
	kCMIODeviceAVCSignalModeDVCPro25_625_50 = 0xF8,
	kCMIODeviceAVCSignalModeDVCPro25_525_60 = 0x78,
	kCMIODeviceAVCSignalModeDVCPro50_625_50 = 0xF4,
	kCMIODeviceAVCSignalModeDVCPro50_525_60 = 0x74,
	kCMIODeviceAVCSignalModeDVCPro100_50 = 0xF0,
	kCMIODeviceAVCSignalModeDVCPro100_60 = 0x70
};

/* The scopes of device properties. */
enum {
	kCMIODevicePropertyScopeInput = 'inpt',
	kCMIODevicePropertyScopeOutput = 'outp',
	kCMIODevicePropertyScopePlayThrough = 'ptru'
};

/* The properties of devices. */
enum {
	kCMIODevicePropertyPlugIn = 'plug',
	kCMIODevicePropertyDeviceUID = 'uid ',
	kCMIODevicePropertyModelUID = 'muid',
	kCMIODevicePropertyTransportType = 'tran',
	kCMIODevicePropertyDeviceIsAlive = 'livn',
	kCMIODevicePropertyDeviceHasChanged = 'diff',
	kCMIODevicePropertyDeviceIsRunning = 'goin',
	kCMIODevicePropertyDeviceIsRunningSomewhere = 'gone',
	kCMIODevicePropertyDeviceCanBeDefaultDevice = 'dflt',
	kCMIODevicePropertyHogMode = 'oink',
	kCMIODevicePropertyLatency = 'ltnc',
	kCMIODevicePropertyStreams = 'stm#',
	kCMIODevicePropertyStreamConfiguration = 'slay',
	kCMIODevicePropertyDeviceMaster = 'pmnh',
	kCMIODevicePropertyExcludeNonDALAccess = 'ixna',
	kCMIODevicePropertyClientSyncDiscontinuity = 'pmcs',
	kCMIODevicePropertySMPTETimeCallback = 'pmsc',
	kCMIODevicePropertyCanProcessAVCCommand = 'pmac',
	kCMIODevicePropertyAVCDeviceType = 'pmat',
	kCMIODevicePropertyAVCDeviceSignalMode = 'pmsm',
	kCMIODevicePropertyCanProcessRS422Command = 'r422',
	kCMIODevicePropertyLinkedCoreAudioDeviceUID = 'plud',
	kCMIODevicePropertyVideoDigitizerComponents = 'vdig',
	kCMIODevicePropertySuspendedByUser = 'sbyu',
	kCMIODevicePropertyLinkedAndSyncedCoreAudioDeviceUID = 'plsd'
};

/* Start a stream of a device. */
extern OSStatus CMIODeviceStartStream(CMIODeviceID deviceID, CMIOStreamID streamID)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Stop a stream of a device. */
extern OSStatus CMIODeviceStopStream(CMIODeviceID deviceID, CMIOStreamID streamID)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Send an AV/C command to a device. */
extern OSStatus CMIODeviceProcessAVCCommand(CMIODeviceID deviceID, CMIODeviceAVCCommand *ioAVCCommand)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Send an RS-422 command to a device. */
extern OSStatus CMIODeviceProcessRS422Command(CMIODeviceID deviceID, CMIODeviceRS422Command *ioRS422Command)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMIOHARDWAREDEVICE_H */
