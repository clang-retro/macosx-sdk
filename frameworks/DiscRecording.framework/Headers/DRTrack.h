/*
 * DRTrack.h: a track of a burn, with a data producer (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRCoreTrack.h>

@class DRBurn, DRFolder, DRMSF;

/* A track. The producer gets the messages of DRTrackDataProduction. */
@interface DRTrack : NSObject {
	void *_retro_DRTrack_reserved[1];
}
- (id)initWithProducer:(id)producer;
- (NSDictionary *)properties;
- (void)setProperties:(NSDictionary *)properties;
- (float)testProductionSpeedForInterval:(NSTimeInterval)interval;
- (float)testProductionSpeedForLength:(uint32_t)length;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
- (uint64_t)estimateLength;
#endif
@end

/* Short ways to read and change the properties. */
@interface DRTrack (PropertyConvenienceMethods)
- (DRMSF *)length;
- (DRMSF *)preGap;
- (void)setPreGap:(DRMSF *)preGap;
@end

/* Tracks of audio data. */
@interface DRTrack (AudioTrack)
+ (DRTrack *)trackForAudioOfLength:(DRMSF *)length producer:(id)producer;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
+ (DRTrack *)trackForAudioFile:(NSString *)path;
#endif
@end

/* Tracks of a file system. */
@interface DRTrack (FilesystemTrack)
+ (DRTrack *)trackForRootFolder:(DRFolder *)rootFolder;
@end

/* The messages that the producer of a track gets. */
@interface NSObject (DRTrackDataProduction)
- (uint64_t)estimateLengthOfTrack:(DRTrack *)track;
- (BOOL)prepareTrack:(DRTrack *)track forBurn:(DRBurn *)burn toMedia:(NSDictionary *)mediaInfo;
- (void)cleanupTrackAfterBurn:(DRTrack *)track;
- (uint32_t)producePreGapForTrack:(DRTrack *)track intoBuffer:(char *)buffer length:(uint32_t)bufferLength
                        atAddress:(uint64_t)address blockSize:(uint32_t)blockSize ioFlags:(uint32_t *)flags;
- (uint32_t)produceDataForTrack:(DRTrack *)track intoBuffer:(char *)buffer length:(uint32_t)bufferLength
                      atAddress:(uint64_t)address blockSize:(uint32_t)blockSize ioFlags:(uint32_t *)flags;
- (BOOL)prepareTrackForVerification:(DRTrack *)track;
- (BOOL)verifyPreGapForTrack:(DRTrack *)track inBuffer:(const char *)buffer length:(uint32_t)bufferLength
                   atAddress:(uint64_t)address blockSize:(uint32_t)blockSize ioFlags:(uint32_t *)flags;
- (BOOL)verifyDataForTrack:(DRTrack *)track inBuffer:(const char *)buffer length:(uint32_t)bufferLength
                 atAddress:(uint64_t)address blockSize:(uint32_t)blockSize ioFlags:(uint32_t *)flags;
- (BOOL)cleanupTrackAfterVerification:(DRTrack *)track;
@end

/* The property keys and values of a track. */
extern NSString *const DRBlockSizeKey;
extern NSString *const DRBlockTypeKey;
extern NSString *const DRBufferZone1DataKey;
extern NSString *const DRDVDCopyrightInfoKey;
extern NSString *const DRDVDTimestampKey;
extern NSString *const DRDataFormKey;
extern NSString *const DRMaxBurnSpeedKey;
extern NSString *const DRPreGapLengthKey;
extern NSString *const DRSessionFormatKey;
extern NSString *const DRTrackLengthKey;
extern NSString *const DRTrackModeKey;
extern NSString *const DRVerificationTypeKey;
extern NSString *const DRVerificationTypeNone;
extern NSString *const DRVerificationTypeProduceAgain;
extern NSString *const DRVerificationTypeReceiveData;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern NSString *const DRAudioFourChannelKey;
extern NSString *const DRAudioPreEmphasisKey;
extern NSString *const DRFreeBlocksKey;
extern NSString *const DRIndexPointsKey;
extern NSString *const DRMediaCatalogNumberKey;
extern NSString *const DRNextWritableAddressKey;
extern NSString *const DRSCMSCopyrightFree;
extern NSString *const DRSCMSCopyrightProtectedCopy;
extern NSString *const DRSCMSCopyrightProtectedOriginal;
extern NSString *const DRSerialCopyManagementStateKey;
extern NSString *const DRSessionNumberKey;
extern NSString *const DRTrackISRCKey;
extern NSString *const DRTrackIsEmptyKey;
extern NSString *const DRTrackNumberKey;
extern NSString *const DRTrackPacketSizeKey;
extern NSString *const DRTrackPacketTypeFixed;
extern NSString *const DRTrackPacketTypeKey;
extern NSString *const DRTrackPacketTypeVariable;
extern NSString *const DRTrackStartAddressKey;
extern NSString *const DRTrackTypeClosed;
extern NSString *const DRTrackTypeIncomplete;
extern NSString *const DRTrackTypeInvisible;
extern NSString *const DRTrackTypeKey;
extern NSString *const DRTrackTypeReserved;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern NSString *const DRIgnorePermissionsDuringEstimateKey;
extern NSString *const DRPreGapIsRequiredKey;
extern NSString *const DRVerificationTypeChecksum;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *const DRSubchannelDataFormKey;
extern NSString *const DRSubchannelDataFormNone;
extern NSString *const DRSubchannelDataFormPack;
extern NSString *const DRSubchannelDataFormRaw;
#endif
