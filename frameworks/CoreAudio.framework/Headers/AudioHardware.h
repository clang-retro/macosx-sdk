/*
 * AudioHardware.h: the audio hardware abstraction layer (HAL) of Core
 * Audio.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Audio documentation.
 *
 * The HAL gives access to the audio devices and their streams. A
 * program gets and sets the properties of the system object, the
 * devices and the streams, and runs an IOProc on a device to move
 * audio data. The AudioObject functions are in 10.4 and later. The
 * AudioHardware, AudioDevice and AudioStream property functions work
 * in all releases.
 */
#ifndef __AudioHardware_h__
#define __AudioHardware_h__

#include <AvailabilityMacros.h>
#include <CoreAudio/CoreAudioTypes.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 && (!defined(__has_include) || __has_include(<dispatch/dispatch.h>))
#include <dispatch/dispatch.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* The basic types. */
typedef UInt32 AudioObjectID;
typedef UInt32 AudioClassID;
typedef UInt32 AudioObjectPropertySelector;
typedef UInt32 AudioObjectPropertyScope;
typedef UInt32 AudioObjectPropertyElement;

/* The address of a property. */
typedef struct AudioObjectPropertyAddress {
	AudioObjectPropertySelector mSelector;
	AudioObjectPropertyScope mScope;
	AudioObjectPropertyElement mElement;
} AudioObjectPropertyAddress;

/* The error codes. */
enum {
	kAudioHardwareNoError = 0,
	kAudioHardwareNotRunningError = 'stop',
	kAudioHardwareUnspecifiedError = 'what',
	kAudioHardwareUnknownPropertyError = 'who?',
	kAudioHardwareBadPropertySizeError = '!siz',
	kAudioHardwareIllegalOperationError = 'nope',
	kAudioHardwareBadObjectError = '!obj',
	kAudioHardwareBadDeviceError = '!dev',
	kAudioHardwareBadStreamError = '!str',
	kAudioHardwareUnsupportedOperationError = 'unop',
	kAudioDeviceUnsupportedFormatError = '!dat',
	kAudioDevicePermissionsError = '!hog'
};

/* The objects, scopes, elements and wildcards. */
enum {
	kAudioObjectUnknown = 0,
	kAudioObjectSystemObject = 1,
	kAudioObjectPropertyScopeGlobal = 'glob',
	kAudioObjectPropertyScopeInput = 'inpt',
	kAudioObjectPropertyScopeOutput = 'outp',
	kAudioObjectPropertyScopePlayThrough = 'ptru',
	kAudioObjectPropertyElementMaster = 0,
	kAudioObjectPropertySelectorWildcard = '****',
	kAudioObjectPropertyScopeWildcard = '****',
	kAudioObjectPropertyElementWildcard = 0xFFFFFFFF,
	kAudioObjectClassIDWildcard = '****'
};

/* The classes. */
enum {
	kAudioObjectClassID = 'aobj',
	kAudioSystemObjectClassID = 'asys',
	kAudioDeviceClassID = 'adev',
	kAudioStreamClassID = 'astr'
};

/* The properties of every object. */
enum {
	kAudioObjectPropertyClass = 'clas',
	kAudioObjectPropertyOwner = 'stdv',
	kAudioObjectPropertyCreator = 'oplg',
	kAudioObjectPropertyName = 'lnam',
	kAudioObjectPropertyManufacturer = 'lmak',
	kAudioObjectPropertyElementName = 'lchn',
	kAudioObjectPropertyElementCategoryName = 'lccn',
	kAudioObjectPropertyElementNumberName = 'lcnn',
	kAudioObjectPropertyOwnedObjects = 'ownd',
	kAudioObjectPropertyListenerAdded = 'lisa',
	kAudioObjectPropertyListenerRemoved = 'lisr'
};

/* Called when properties of an object change. */
typedef OSStatus (*AudioObjectPropertyListenerProc)(AudioObjectID inObjectID, UInt32 inNumberAddresses,
	const AudioObjectPropertyAddress inAddresses[], void *inClientData);

extern void AudioObjectShow(AudioObjectID inObjectID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern Boolean AudioObjectHasProperty(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioObjectIsPropertySettable(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, Boolean *outIsSettable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioObjectGetPropertyDataSize(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, UInt32 inQualifierDataSize, const void *inQualifierData, UInt32 *outDataSize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioObjectGetPropertyData(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, UInt32 inQualifierDataSize, const void *inQualifierData, UInt32 *ioDataSize, void *outData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioObjectSetPropertyData(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, UInt32 inQualifierDataSize, const void *inQualifierData, UInt32 inDataSize, const void *inData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioObjectAddPropertyListener(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, AudioObjectPropertyListenerProc inListener, void *inClientData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioObjectRemovePropertyListener(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, AudioObjectPropertyListenerProc inListener, void *inClientData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The system object (AudioHardware). */
typedef AudioObjectPropertySelector AudioHardwarePropertyID;
typedef OSStatus (*AudioHardwarePropertyListenerProc)(AudioHardwarePropertyID inPropertyID, void *inClientData);

enum {
	kAudioHardwarePropertyProcessIsMaster = 'mast',
	kAudioHardwarePropertyIsInitingOrExiting = 'inot',
	kAudioHardwarePropertyDevices = 'dev#',
	kAudioHardwarePropertyDefaultInputDevice = 'dIn ',
	kAudioHardwarePropertyDefaultOutputDevice = 'dOut',
	kAudioHardwarePropertyDefaultSystemOutputDevice = 'sOut',
	kAudioHardwarePropertyDeviceForUID = 'duid',
	kAudioHardwarePropertyPlugInList = 'plg#',
	kAudioHardwarePropertyPlugInForBundleID = 'pibi',
	kAudioHardwarePropertySleepingIsAllowed = 'slep',
	kAudioHardwarePropertyUnloadingIsAllowed = 'unld',
	kAudioHardwarePropertyHogModeIsAllowed = 'hogr',
	kAudioHardwarePropertyRunLoop = 'rnlp',
	kAudioHardwarePropertyBootChimeVolumeScalar = 'bbvs',
	kAudioHardwarePropertyBootChimeVolumeDecibels = 'bbvd',
	kAudioHardwarePropertyBootChimeVolumeRangeDecibels = 'bbd#',
	kAudioHardwarePropertyBootChimeVolumeScalarToDecibels = 'bv2d',
	kAudioHardwarePropertyBootChimeVolumeDecibelsToScalar = 'bd2v'
};

extern OSStatus AudioHardwareAddRunLoopSource(CFRunLoopSourceRef inRunLoopSource) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AudioHardwareRemoveRunLoopSource(CFRunLoopSourceRef inRunLoopSource) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AudioHardwareUnload(void) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus AudioHardwareGetPropertyInfo(AudioHardwarePropertyID inPropertyID, UInt32 *outSize, Boolean *outWritable);
extern OSStatus AudioHardwareGetProperty(AudioHardwarePropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData);
extern OSStatus AudioHardwareSetProperty(AudioHardwarePropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData);
extern OSStatus AudioHardwareAddPropertyListener(AudioHardwarePropertyID inPropertyID, AudioHardwarePropertyListenerProc inProc, void *inClientData);
extern OSStatus AudioHardwareRemovePropertyListener(AudioHardwarePropertyID inPropertyID, AudioHardwarePropertyListenerProc inProc);

/* Devices (AudioDevice). */
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
/* In Mac OS X 10.0, a device ID is a pointer. */
typedef void *AudioDeviceID;
#else
typedef AudioObjectID AudioDeviceID;
#endif
typedef AudioObjectPropertySelector AudioDevicePropertyID;
typedef AudioObjectID AudioStreamID;

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
/* The device ID that is not a device. In Mac OS X 10.0 it is a null pointer. */
#define kAudioDeviceUnknown ((AudioDeviceID)0)
#endif

enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010
	kAudioDeviceUnknown = kAudioObjectUnknown,
#endif
	kAudioStreamUnknown = kAudioObjectUnknown,
	kAudioPropertyWildcardPropertyID = kAudioObjectPropertySelectorWildcard,
	kAudioPropertyWildcardSection = 0xFF,
	kAudioPropertyWildcardChannel = kAudioObjectPropertyElementWildcard
};

/* The transport types of a device. */
enum {
	kAudioDeviceTransportTypeUnknown = 0,
	kAudioDeviceTransportTypeBuiltIn = 'bltn',
	kAudioDeviceTransportTypeAggregate = 'grup',
	kAudioDeviceTransportTypeVirtual = 'virt',
	kAudioDeviceTransportTypePCI = 'pci ',
	kAudioDeviceTransportTypeUSB = 'usb ',
	kAudioDeviceTransportTypeFireWire = '1394',
	kAudioDeviceTransportTypeBluetooth = 'blue'
};

/* The flags of AudioDeviceGetNearestStartTime and AudioDeviceStartAtTime. */
enum {
	kAudioDeviceStartTimeIsInputFlag = (1L << 0),
	kAudioDeviceStartTimeDontConsiderInputFlag = (1L << 1),
	kAudioDeviceStartTimeDontConsiderOutputFlag = (1L << 2)
};

/* The properties of a device. */
enum {
	kAudioDevicePropertyPlugIn = 'plug',
	kAudioDevicePropertyConfigurationApplication = 'capp',
	kAudioDevicePropertyDeviceUID = 'uid ',
	kAudioDevicePropertyModelUID = 'muid',
	kAudioDevicePropertyTransportType = 'tran',
	kAudioDevicePropertyRelatedDevices = 'akin',
	kAudioDevicePropertyClockDomain = 'clkd',
	kAudioDevicePropertyDeviceIsAlive = 'livn',
	kAudioDevicePropertyDeviceHasChanged = 'diff',
	kAudioDevicePropertyDeviceIsRunning = 'goin',
	kAudioDevicePropertyDeviceIsRunningSomewhere = 'gone',
	kAudioDevicePropertyDeviceCanBeDefaultDevice = 'dflt',
	kAudioDevicePropertyDeviceCanBeDefaultSystemDevice = 'sflt',
	kAudioDeviceProcessorOverload = 'over',
	kAudioDevicePropertyHogMode = 'oink',
	kAudioDevicePropertyLatency = 'ltnc',
	kAudioDevicePropertyBufferFrameSize = 'fsiz',
	kAudioDevicePropertyBufferFrameSizeRange = 'fsz#',
	kAudioDevicePropertyUsesVariableBufferFrameSizes = 'vfsz',
	kAudioDevicePropertyStreams = 'stm#',
	kAudioDevicePropertySafetyOffset = 'saft',
	kAudioDevicePropertyIOCycleUsage = 'ncyc',
	kAudioDevicePropertyStreamConfiguration = 'slay',
	kAudioDevicePropertyIOProcStreamUsage = 'suse',
	kAudioDevicePropertyPreferredChannelsForStereo = 'dch2',
	kAudioDevicePropertyPreferredChannelLayout = 'srnd',
	kAudioDevicePropertyNominalSampleRate = 'nsrt',
	kAudioDevicePropertyAvailableNominalSampleRates = 'nsr#',
	kAudioDevicePropertyActualSampleRate = 'asrt',
	kAudioDevicePropertyDeviceName = 'name',
	kAudioDevicePropertyDeviceNameCFString = kAudioObjectPropertyName,
	kAudioDevicePropertyDeviceManufacturer = 'makr',
	kAudioDevicePropertyDeviceManufacturerCFString = kAudioObjectPropertyManufacturer,
	kAudioDevicePropertyRegisterBufferList = 'rbuf',
	kAudioDevicePropertyBufferSize = 'bsiz',
	kAudioDevicePropertyBufferSizeRange = 'bsz#',
	kAudioDevicePropertyChannelName = 'chnm',
	kAudioDevicePropertyChannelNameCFString = kAudioObjectPropertyElementName,
	kAudioDevicePropertyChannelCategoryName = 'ccnm',
	kAudioDevicePropertyChannelCategoryNameCFString = kAudioObjectPropertyElementCategoryName,
	kAudioDevicePropertyChannelNumberName = 'cnnm',
	kAudioDevicePropertyChannelNumberNameCFString = kAudioObjectPropertyElementNumberName,
	kAudioDevicePropertySupportsMixing = 'mix?',
	kAudioDevicePropertyStreamFormat = 'sfmt',
	kAudioDevicePropertyStreamFormats = 'sfm#',
	kAudioDevicePropertyStreamFormatSupported = 'sfm?',
	kAudioDevicePropertyStreamFormatMatch = 'sfmm',
	kAudioDevicePropertyDataSourceNameForID = 'sscn',
	kAudioDevicePropertyClockSourceNameForID = 'cscn',
	kAudioDevicePropertyPlayThruDestinationNameForID = 'mddn',
	kAudioDevicePropertyChannelNominalLineLevelNameForID = 'cnlv',
	kAudioDevicePropertyJackIsConnected = 'jack',
	kAudioDevicePropertyVolumeScalar = 'volm',
	kAudioDevicePropertyVolumeDecibels = 'vold',
	kAudioDevicePropertyVolumeRangeDecibels = 'vdb#',
	kAudioDevicePropertyVolumeScalarToDecibels = 'v2db',
	kAudioDevicePropertyVolumeDecibelsToScalar = 'db2v',
	kAudioDevicePropertyStereoPan = 'span',
	kAudioDevicePropertyStereoPanChannels = 'spn#',
	kAudioDevicePropertyMute = 'mute',
	kAudioDevicePropertySolo = 'solo',
	kAudioDevicePropertyDataSource = 'ssrc',
	kAudioDevicePropertyDataSources = 'ssc#',
	kAudioDevicePropertyDataSourceNameForIDCFString = 'lscn',
	kAudioDevicePropertyClockSource = 'csrc',
	kAudioDevicePropertyClockSources = 'csc#',
	kAudioDevicePropertyClockSourceNameForIDCFString = 'lcsn',
	kAudioDevicePropertyPlayThru = 'thru',
	kAudioDevicePropertyPlayThruSolo = 'thrs',
	kAudioDevicePropertyPlayThruVolumeScalar = 'mvsc',
	kAudioDevicePropertyPlayThruVolumeDecibels = 'mvdb',
	kAudioDevicePropertyPlayThruVolumeRangeDecibels = 'mvd#',
	kAudioDevicePropertyPlayThruVolumeScalarToDecibels = 'mv2d',
	kAudioDevicePropertyPlayThruVolumeDecibelsToScalar = 'mv2s',
	kAudioDevicePropertyPlayThruStereoPan = 'mspn',
	kAudioDevicePropertyPlayThruStereoPanChannels = 'msp#',
	kAudioDevicePropertyPlayThruDestination = 'mdds',
	kAudioDevicePropertyPlayThruDestinations = 'mdd#',
	kAudioDevicePropertyPlayThruDestinationNameForIDCFString = 'mddc',
	kAudioDevicePropertyChannelNominalLineLevel = 'nlvl',
	kAudioDevicePropertyChannelNominalLineLevels = 'nlv#',
	kAudioDevicePropertyChannelNominalLineLevelNameForIDCFString = 'lcnl',
	kAudioDevicePropertyDriverShouldOwniSub = 'isub',
	kAudioDevicePropertySubVolumeScalar = 'svlm',
	kAudioDevicePropertySubVolumeDecibels = 'svld',
	kAudioDevicePropertySubVolumeRangeDecibels = 'svd#',
	kAudioDevicePropertySubVolumeScalarToDecibels = 'sv2d',
	kAudioDevicePropertySubVolumeDecibelsToScalar = 'sd2v',
	kAudioDevicePropertySubMute = 'smut'
};

/* The streams of a device that an IOProc uses (kAudioDevicePropertyIOProcStreamUsage). */
typedef struct AudioHardwareIOProcStreamUsage {
	void *mIOProc;
	UInt32 mNumberStreams;
	UInt32 mStreamIsOn[1];
} AudioHardwareIOProcStreamUsage;

/* Moves audio data for a device. */
typedef OSStatus (*AudioDeviceIOProc)(AudioDeviceID inDevice, const AudioTimeStamp *inNow,
	const AudioBufferList *inInputData, const AudioTimeStamp *inInputTime,
	AudioBufferList *outOutputData, const AudioTimeStamp *inOutputTime, void *inClientData);

/* Called when a property of a device changes. */
typedef OSStatus (*AudioDevicePropertyListenerProc)(AudioDeviceID inDevice, UInt32 inChannel, Boolean isInput,
	AudioDevicePropertyID inPropertyID, void *inClientData);

/* An IOProc registration (10.5 and later). */
typedef AudioDeviceIOProc AudioDeviceIOProcID;

extern OSStatus AudioDeviceAddIOProc(AudioDeviceID inDevice, AudioDeviceIOProc inProc, void *inClientData);
extern OSStatus AudioDeviceRemoveIOProc(AudioDeviceID inDevice, AudioDeviceIOProc inProc);
extern OSStatus AudioDeviceCreateIOProcID(AudioDeviceID inDevice, AudioDeviceIOProc inProc, void *inClientData, AudioDeviceIOProcID *outIOProcID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioDeviceDestroyIOProcID(AudioDeviceID inDevice, AudioDeviceIOProcID inIOProcID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioDeviceStart(AudioDeviceID inDevice, AudioDeviceIOProc inProc);
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
/* Runs the IOProcs of the device (Mac OS X 10.0 only). */
extern OSStatus AudioDeviceRun(AudioDeviceID inDevice);
#endif
extern OSStatus AudioDeviceStartAtTime(AudioDeviceID inDevice, AudioDeviceIOProc inProc, AudioTimeStamp *ioRequestedStartTime, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AudioDeviceStop(AudioDeviceID inDevice, AudioDeviceIOProc inProc);
extern OSStatus AudioDeviceRead(AudioDeviceID inDevice, const AudioTimeStamp *inStartTime, AudioBufferList *outData);
extern OSStatus AudioDeviceGetCurrentTime(AudioDeviceID inDevice, AudioTimeStamp *outTime);
extern OSStatus AudioDeviceTranslateTime(AudioDeviceID inDevice, const AudioTimeStamp *inTime, AudioTimeStamp *outTime);
extern OSStatus AudioDeviceGetNearestStartTime(AudioDeviceID inDevice, AudioTimeStamp *ioRequestedStartTime, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AudioDeviceGetPropertyInfo(AudioDeviceID inDevice, UInt32 inChannel, Boolean isInput, AudioDevicePropertyID inPropertyID, UInt32 *outSize, Boolean *outWritable);
extern OSStatus AudioDeviceGetProperty(AudioDeviceID inDevice, UInt32 inChannel, Boolean isInput, AudioDevicePropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData);
extern OSStatus AudioDeviceSetProperty(AudioDeviceID inDevice, const AudioTimeStamp *inWhen, UInt32 inChannel, Boolean isInput, AudioDevicePropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData);
extern OSStatus AudioDeviceAddPropertyListener(AudioDeviceID inDevice, UInt32 inChannel, Boolean isInput, AudioDevicePropertyID inPropertyID, AudioDevicePropertyListenerProc inProc, void *inClientData);
extern OSStatus AudioDeviceRemovePropertyListener(AudioDeviceID inDevice, UInt32 inChannel, Boolean isInput, AudioDevicePropertyID inPropertyID, AudioDevicePropertyListenerProc inProc);

/* Streams (AudioStream). */
enum {
	kAudioStreamPropertyDirection = 'sdir',
	kAudioStreamPropertyTerminalType = 'term',
	kAudioStreamPropertyStartingChannel = 'schn',
	kAudioStreamPropertyLatency = kAudioDevicePropertyLatency,
	kAudioStreamPropertyOwningDevice = kAudioObjectPropertyOwner,
	kAudioStreamPropertyPhysicalFormat = 'pft ',
	kAudioStreamPropertyPhysicalFormats = 'pft#',
	kAudioStreamPropertyPhysicalFormatSupported = 'pft?',
	kAudioStreamPropertyPhysicalFormatMatch = 'pftm'
};

/* Called when a property of a stream changes. */
typedef OSStatus (*AudioStreamPropertyListenerProc)(AudioStreamID inStream, UInt32 inChannel,
	AudioDevicePropertyID inPropertyID, void *inClientData);

extern OSStatus AudioStreamGetPropertyInfo(AudioStreamID inStream, UInt32 inChannel, AudioDevicePropertyID inPropertyID, UInt32 *outSize, Boolean *outWritable) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus AudioStreamGetProperty(AudioStreamID inStream, UInt32 inChannel, AudioDevicePropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus AudioStreamSetProperty(AudioStreamID inStream, const AudioTimeStamp *inWhen, UInt32 inChannel, AudioDevicePropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus AudioStreamAddPropertyListener(AudioStreamID inStream, UInt32 inChannel, AudioDevicePropertyID inPropertyID, AudioStreamPropertyListenerProc inProc, void *inClientData) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus AudioStreamRemovePropertyListener(AudioStreamID inStream, UInt32 inChannel, AudioDevicePropertyID inPropertyID, AudioStreamPropertyListenerProc inProc) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 && defined(__BLOCKS__) && defined(DISPATCH_API_VERSION)
/* The block that receives the changed properties of an object (10.7). */
typedef void (^AudioObjectPropertyListenerBlock)(UInt32 inNumberAddresses, const AudioObjectPropertyAddress inAddresses[]);

/* Add and remove a block that runs on INDISPATCHQUEUE when the property
   INADDRESS of INOBJECTID changes (10.7). */
extern OSStatus AudioObjectAddPropertyListenerBlock(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, dispatch_queue_t inDispatchQueue, AudioObjectPropertyListenerBlock inListener) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern OSStatus AudioObjectRemovePropertyListenerBlock(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, dispatch_queue_t inDispatchQueue, AudioObjectPropertyListenerBlock inListener) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The block of the IO cycle of a device (10.7). */
typedef void (^AudioDeviceIOBlock)(const AudioTimeStamp *inNow, const AudioBufferList *inInputData, const AudioTimeStamp *inInputTime, AudioBufferList *outOutputData, const AudioTimeStamp *inOutputTime);

/* Make an IO procedure of INDEVICE from the block INIOBLOCK, which runs
   on INDISPATCHQUEUE, or on the IO thread when the queue is NULL (10.7). */
extern OSStatus AudioDeviceCreateIOProcIDWithBlock(AudioDeviceIOProcID *outIOProcID, AudioObjectID inDevice, dispatch_queue_t inDispatchQueue, AudioDeviceIOBlock inIOBlock) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
