/*
 * DRCoreTrack.h: a track: the data of one track of a burn, which a
 * callback produces, and the keys of the track properties.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation and the
 * SCSI MultiMedia Commands.
 */
#ifndef _H_DRCoreTrack
#define _H_DRCoreTrack

#include <DiscRecording/DRCoreObject.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __DRTrack *DRTrackRef;

/* The messages that a track callback gets. */
typedef UInt32 DRTrackMessage;
enum {
	kDRTrackMessagePreBurn = 0x70726520,           /* 'pre ' */
	kDRTrackMessageProduceData = 0x70726F64,       /* 'prod' */
	kDRTrackMessageVerificationStarting = 0x76737472, /* 'vstr' */
	kDRTrackMessageVerifyData = 0x76726679,        /* 'vrfy' */
	kDRTrackMessageVerificationDone = 0x76646F6E,  /* 'vdon' */
	kDRTrackMessagePostBurn = 0x706F7374,          /* 'post' */
	kDRTrackMessageEstimateLength = 0x65737469,    /* 'esti' */
	kDRTrackMessageProducePreGap = 0x70727072,     /* 'prpr' */
	kDRTrackMessageVerifyPreGap = 0x76727072       /* 'vrpr' */
};

/* The parameter of kDRTrackMessageProduceData and the other data messages. */
typedef struct DRTrackProductionInfo {
	void *buffer;
	UInt32 reqCount;
	UInt32 actCount;
	UInt32 flags;
	UInt32 blockSize;
	UInt64 requestedAddress;
} DRTrackProductionInfo;

/* The flags of DRTrackProductionInfo. */
enum {
	kDRFlagSubchannelDataRequested = (1 << 1)
};

/* The track callback. */
typedef OSStatus (*DRTrackCallbackProc)(DRTrackRef track, DRTrackMessage message, void *ioParam);

/* The block sizes, block types, data forms, track modes and session
   formats of the usual track kinds (SCSI MultiMedia Commands). */
enum {
	kDRBlockSizeAudio = 2352,
	kDRBlockSizeMode1Data = 2048,
	kDRBlockSizeMode2Data = 2332,
	kDRBlockSizeMode2Form1Data = 2048,
	kDRBlockSizeMode2Form2Data = 2324,
	kDRBlockSizeDVDData = 2048
};

enum {
	kDRBlockTypeAudio = 0,
	kDRBlockTypeMode1Data = 8,
	kDRBlockTypeMode2Data = 13,
	kDRBlockTypeMode2Form1Data = 10,
	kDRBlockTypeMode2Form2Data = 12,
	kDRBlockTypeDVDData = 8
};

enum {
	kDRDataFormAudio = 0,
	kDRDataFormMode1Data = 16,
	kDRDataFormMode2Data = 32,
	kDRDataFormMode2Form1Data = 32,
	kDRDataFormMode2Form2Data = 32,
	kDRDataFormDVDData = 16
};

enum {
	kDRTrackModeAudio = 0,
	kDRTrackModeMode1Data = 4,
	kDRTrackModeMode2Data = 4,
	kDRTrackModeMode2Form1Data = 4,
	kDRTrackModeMode2Form2Data = 4,
	kDRTrackModeDVDData = 5
};

enum {
	kDRSessionFormatAudio = 0,
	kDRSessionFormatMode1Data = 0,
	kDRSessionFormatCDI = 0x10,
	kDRSessionFormatCDXA = 0x20,
	kDRSessionFormatDVDData = 0
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern CFTypeID DRTrackGetTypeID(void);
#endif
extern DRTrackRef DRTrackCreate(CFDictionaryRef properties, DRTrackCallbackProc callback);
extern void DRTrackSetProperties(DRTrackRef track, CFDictionaryRef properties);
extern CFDictionaryRef DRTrackGetProperties(DRTrackRef track);
/* Measure how fast the callback produces data. */
extern CFDictionaryRef DRTrackSpeedTest(DRTrackRef track, UInt32 howManyMilliseconds, UInt32 howManyBytes);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern UInt64 DRTrackEstimateLength(DRTrackRef track);
#endif

/* The property keys and values of a track. */
extern const CFStringRef kDRBlockSizeKey;
extern const CFStringRef kDRBlockTypeKey;
extern const CFStringRef kDRBufferZone1DataKey;
extern const CFStringRef kDRDVDCopyrightInfoKey;
extern const CFStringRef kDRDVDTimestampKey;
extern const CFStringRef kDRDataFormKey;
extern const CFStringRef kDRMaxBurnSpeedKey;
extern const CFStringRef kDRPreGapLengthKey;
extern const CFStringRef kDRSessionFormatKey;
extern const CFStringRef kDRTrackLengthKey;
extern const CFStringRef kDRTrackModeKey;
extern const CFStringRef kDRVerificationTypeKey;
extern const CFStringRef kDRVerificationTypeNone;
extern const CFStringRef kDRVerificationTypeProduceAgain;
extern const CFStringRef kDRVerificationTypeReceiveData;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern const CFStringRef kDRAudioFourChannelKey;
extern const CFStringRef kDRAudioPreEmphasisKey;
extern const CFStringRef kDRFreeBlocksKey;
extern const CFStringRef kDRIndexPointsKey;
extern const CFStringRef kDRMediaCatalogNumberKey;
extern const CFStringRef kDRNextWritableAddressKey;
extern const CFStringRef kDRSCMSCopyrightFree;
extern const CFStringRef kDRSCMSCopyrightProtectedCopy;
extern const CFStringRef kDRSCMSCopyrightProtectedOriginal;
extern const CFStringRef kDRSerialCopyManagementStateKey;
extern const CFStringRef kDRSessionNumberKey;
extern const CFStringRef kDRTrackISRCKey;
extern const CFStringRef kDRTrackIsEmptyKey;
extern const CFStringRef kDRTrackNumberKey;
extern const CFStringRef kDRTrackPacketSizeKey;
extern const CFStringRef kDRTrackPacketTypeFixed;
extern const CFStringRef kDRTrackPacketTypeKey;
extern const CFStringRef kDRTrackPacketTypeVariable;
extern const CFStringRef kDRTrackStartAddressKey;
extern const CFStringRef kDRTrackTypeClosed;
extern const CFStringRef kDRTrackTypeIncomplete;
extern const CFStringRef kDRTrackTypeInvisible;
extern const CFStringRef kDRTrackTypeKey;
extern const CFStringRef kDRTrackTypeReserved;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern const CFStringRef kDRIgnorePermissionsDuringEstimateKey;
extern const CFStringRef kDRPreGapIsRequiredKey;
extern const CFStringRef kDRVerificationTypeChecksum;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kDRSubchannelDataFormKey;
extern const CFStringRef kDRSubchannelDataFormNone;
extern const CFStringRef kDRSubchannelDataFormPack;
extern const CFStringRef kDRSubchannelDataFormRaw;
#endif

#ifdef __cplusplus
}
#endif

#endif
