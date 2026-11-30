/*
 * DRDevice.h: a CD or DVD burner (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 *
 * The Disc Recording classes have reserved words in place of their
 * instance variables. They give the instance sizes of the classes on
 * Mac OS X 10.4 and 10.5 (measured).
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRCoreDevice.h>

@class DRMSF;

/* A device that can write discs. */
@interface DRDevice : NSObject {
	void *_retro_DRDevice_reserved[1];
}
+ (NSArray *)devices;
+ (DRDevice *)deviceForBSDName:(NSString *)bsdName;
+ (DRDevice *)deviceForIORegistryEntryPath:(NSString *)path;
- (BOOL)isValid;
- (NSDictionary *)info;
- (NSDictionary *)status;
- (BOOL)openTray;
- (BOOL)closeTray;
- (BOOL)ejectMedia;
- (BOOL)acquireExclusiveAccess;
- (void)releaseExclusiveAccess;
- (void)acquireMediaReservation;
- (void)releaseMediaReservation;
- (BOOL)isEqualToDevice:(DRDevice *)otherDevice;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
/* Short ways to read the info and status dictionaries. */
@interface DRDevice (ConvenienceMethods)
- (BOOL)writesCD;
- (BOOL)writesDVD;
- (NSString *)displayName;
- (NSString *)ioRegistryEntryPath;
- (BOOL)mediaIsPresent;
- (BOOL)mediaIsTransitioning;
- (BOOL)mediaIsBusy;
- (NSString *)mediaType;
- (BOOL)mediaIsBlank;
- (BOOL)mediaIsAppendable;
- (BOOL)mediaIsOverwritable;
- (BOOL)mediaIsErasable;
- (BOOL)mediaIsReserved;
- (DRMSF *)mediaSpaceOverwritable;
- (DRMSF *)mediaSpaceUsed;
- (DRMSF *)mediaSpaceFree;
- (BOOL)trayIsOpen;
- (NSString *)bsdName;
@end
#endif

/* The notifications, keys and values of the devices. */
extern NSString *const DRDeviceAppearedNotification;
extern const float DRDeviceBurnSpeedCD1x;
extern const float DRDeviceBurnSpeedDVD1x;
extern const float DRDeviceBurnSpeedMax;
extern NSString *const DRDeviceCanTestWriteCDKey;
extern NSString *const DRDeviceCanTestWriteDVDKey;
extern NSString *const DRDeviceCanUnderrunProtectCDKey;
extern NSString *const DRDeviceCanUnderrunProtectDVDKey;
extern NSString *const DRDeviceCanWriteCDKey;
extern NSString *const DRDeviceCanWriteCDRKey;
extern NSString *const DRDeviceCanWriteCDRWKey;
extern NSString *const DRDeviceCanWriteCDTextKey;
extern NSString *const DRDeviceCanWriteDVDKey;
extern NSString *const DRDeviceCanWriteDVDRAMKey;
extern NSString *const DRDeviceCanWriteDVDRKey;
extern NSString *const DRDeviceCanWriteDVDRWKey;
extern NSString *const DRDeviceCanWriteKey;
extern NSString *const DRDeviceCurrentWriteSpeedKey;
extern NSString *const DRDeviceDisappearedNotification;
extern NSString *const DRDeviceFirmwareRevisionKey;
extern NSString *const DRDeviceIORegistryEntryPathKey;
extern NSString *const DRDeviceIsBusyKey;
extern NSString *const DRDeviceIsTrayOpenKey;
extern NSString *const DRDeviceMaximumWriteSpeedKey;
extern NSString *const DRDeviceMediaBSDNameKey;
extern NSString *const DRDeviceMediaBlocksFreeKey;
extern NSString *const DRDeviceMediaBlocksUsedKey;
extern NSString *const DRDeviceMediaClassCD;
extern NSString *const DRDeviceMediaClassDVD;
extern NSString *const DRDeviceMediaClassKey;
extern NSString *const DRDeviceMediaClassUnknown;
extern NSString *const DRDeviceMediaInfoKey;
extern NSString *const DRDeviceMediaIsAppendableKey;
extern NSString *const DRDeviceMediaIsBlankKey;
extern NSString *const DRDeviceMediaIsErasableKey;
extern NSString *const DRDeviceMediaIsReservedKey;
extern NSString *const DRDeviceMediaSessionCountKey;
extern NSString *const DRDeviceMediaStateInTransition;
extern NSString *const DRDeviceMediaStateKey;
extern NSString *const DRDeviceMediaStateMediaPresent;
extern NSString *const DRDeviceMediaStateNone;
extern NSString *const DRDeviceMediaTrackCountKey;
extern NSString *const DRDeviceMediaTypeCDR;
extern NSString *const DRDeviceMediaTypeCDROM;
extern NSString *const DRDeviceMediaTypeCDRW;
extern NSString *const DRDeviceMediaTypeDVDPlusRW;
extern NSString *const DRDeviceMediaTypeDVDR;
extern NSString *const DRDeviceMediaTypeDVDRAM;
extern NSString *const DRDeviceMediaTypeDVDROM;
extern NSString *const DRDeviceMediaTypeDVDRW;
extern NSString *const DRDeviceMediaTypeKey;
extern NSString *const DRDeviceMediaTypeUnknown;
extern NSString *const DRDevicePhysicalInterconnectATAPI;
extern NSString *const DRDevicePhysicalInterconnectFireWire;
extern NSString *const DRDevicePhysicalInterconnectKey;
extern NSString *const DRDevicePhysicalInterconnectLocationExternal;
extern NSString *const DRDevicePhysicalInterconnectLocationInternal;
extern NSString *const DRDevicePhysicalInterconnectLocationKey;
extern NSString *const DRDevicePhysicalInterconnectLocationUnknown;
extern NSString *const DRDevicePhysicalInterconnectSCSI;
extern NSString *const DRDevicePhysicalInterconnectUSB;
extern NSString *const DRDeviceProductNameKey;
extern NSString *const DRDeviceStatusChangedNotification;
extern NSString *const DRDeviceSupportLevelAppleShipping;
extern NSString *const DRDeviceSupportLevelAppleSupported;
extern NSString *const DRDeviceSupportLevelKey;
extern NSString *const DRDeviceSupportLevelNone;
extern NSString *const DRDeviceSupportLevelVendorSupported;
extern NSString *const DRDeviceVendorNameKey;
extern NSString *const DRDeviceWriteCapabilitiesKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern NSString *const DRDeviceBurnSpeedsKey;
extern NSString *const DRDeviceCanWriteCDRawKey;
extern NSString *const DRDeviceCanWriteCDSAOKey;
extern NSString *const DRDeviceCanWriteCDTAOKey;
extern NSString *const DRDeviceCanWriteDVDDAOKey;
extern NSString *const DRDeviceCanWriteDVDPlusRKey;
extern NSString *const DRDeviceCanWriteDVDPlusRWKey;
extern NSString *const DRDeviceCanWriteISRCKey;
extern NSString *const DRDeviceCanWriteIndexPointsKey;
extern NSString *const DRDeviceCanWriteSCMSKey;
extern NSString *const DRDeviceLoadingMechanismCanEjectKey;
extern NSString *const DRDeviceLoadingMechanismCanInjectKey;
extern NSString *const DRDeviceLoadingMechanismCanOpenKey;
extern NSString *const DRDeviceMediaBlocksOverwritableKey;
extern NSString *const DRDeviceMediaFreeSpaceKey;
extern NSString *const DRDeviceMediaIsOverwritableKey;
extern NSString *const DRDeviceMediaOverwritableSpaceKey;
extern NSString *const DRDeviceMediaTypeDVDPlusR;
extern NSString *const DRDeviceMediaUsedSpaceKey;
extern NSString *const DRDevicePhysicalInterconnectFibreChannel;
extern NSString *const DRDeviceSupportLevelUnsupported;
extern NSString *const DRDeviceTrackInfoKey;
extern NSString *const DRDeviceTrackRefsKey;
extern NSString *const DRDeviceWriteBufferSizeKey;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern NSString *const DRDeviceCanWriteDVDPlusRDoubleLayerKey;
extern NSString *const DRDeviceMediaDoubleLayerL0DataZoneBlocksKey;
extern NSString *const DRDeviceMediaTypeDVDPlusRDoubleLayer;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const float DRDeviceBurnSpeedBD1x;
extern const float DRDeviceBurnSpeedHDDVD1x;
extern NSString *const DRDeviceCanWriteBDKey;
extern NSString *const DRDeviceCanWriteBDREKey;
extern NSString *const DRDeviceCanWriteBDRKey;
extern NSString *const DRDeviceCanWriteBDRPOWKey;
extern NSString *const DRDeviceCanWriteBDRRRMKey;
extern NSString *const DRDeviceCanWriteBDRSRMKey;
extern NSString *const DRDeviceCanWriteDVDPlusRWDoubleLayerKey;
extern NSString *const DRDeviceCanWriteDVDRDualLayerKey;
extern NSString *const DRDeviceCanWriteDVDRWDualLayerKey;
extern NSString *const DRDeviceCanWriteHDDVDKey;
extern NSString *const DRDeviceCanWriteHDDVDRAMKey;
extern NSString *const DRDeviceCanWriteHDDVDRDualLayerKey;
extern NSString *const DRDeviceCanWriteHDDVDRKey;
extern NSString *const DRDeviceCanWriteHDDVDRWDualLayerKey;
extern NSString *const DRDeviceCanWriteHDDVDRWKey;
extern NSString *const DRDeviceMediaClassBD;
extern NSString *const DRDeviceMediaClassHDDVD;
extern NSString *const DRDeviceMediaTypeBDR;
extern NSString *const DRDeviceMediaTypeBDRE;
extern NSString *const DRDeviceMediaTypeBDROM;
extern NSString *const DRDeviceMediaTypeDVDPlusRWDoubleLayer;
extern NSString *const DRDeviceMediaTypeDVDRDualLayer;
extern NSString *const DRDeviceMediaTypeDVDRWDualLayer;
extern NSString *const DRDeviceMediaTypeHDDVDR;
extern NSString *const DRDeviceMediaTypeHDDVDRAM;
extern NSString *const DRDeviceMediaTypeHDDVDRDualLayer;
extern NSString *const DRDeviceMediaTypeHDDVDROM;
extern NSString *const DRDeviceMediaTypeHDDVDRW;
extern NSString *const DRDeviceMediaTypeHDDVDRWDualLayer;
#endif
