/*
 * DRFSObject.h: the superclass of the files and folders of a file
 * system track, and the file system property keys (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRContentObject.h>
#import <DiscRecording/DRContentProperties.h>

@class DRFolder;

/* The file systems that include an object, as a bit mask. */
typedef UInt32 DRFilesystemInclusionMask;
enum {
	DRFilesystemInclusionMaskISO9660 = (1 << 0),
	DRFilesystemInclusionMaskJoliet = (1 << 1),
	DRFilesystemInclusionMaskUDF = (1 << 2),
	DRFilesystemInclusionMaskHFSPlus = (1 << 3)
};

/* A file or a folder. */
@interface DRFSObject : NSObject {
	void *_retro_DRFSObject_reserved[1];
}
- (BOOL)isVirtual;
- (NSString *)sourcePath;
- (DRFolder *)parent;
- (NSString *)baseName;
- (void)setBaseName:(NSString *)baseName;
- (NSString *)specificNameForFilesystem:(NSString *)filesystem;
- (NSDictionary *)specificNames;
- (void)setSpecificName:(NSString *)name forFilesystem:(NSString *)filesystem;
- (void)setSpecificNames:(NSDictionary *)specificNames;
- (NSString *)mangledNameForFilesystem:(NSString *)filesystem;
- (NSDictionary *)mangledNames;
- (id)propertyForKey:(NSString *)key inFilesystem:(NSString *)filesystem mergeWithOtherFilesystems:(BOOL)merge;
- (NSDictionary *)propertiesForFilesystem:(NSString *)filesystem mergeWithOtherFilesystems:(BOOL)merge;
- (void)setProperty:(id)property forKey:(NSString *)key inFilesystem:(NSString *)filesystem;
- (void)setProperties:(NSDictionary *)properties inFilesystem:(NSString *)filesystem;
- (DRFilesystemInclusionMask)explicitFilesystemMask;
- (void)setExplicitFilesystemMask:(DRFilesystemInclusionMask)mask;
- (DRFilesystemInclusionMask)effectiveFilesystemMask;
@end

/* The file system keys and property keys. */
extern NSString *const DRAbstractFile;
extern NSString *const DRAccessDate;
extern NSString *const DRAllFilesystems;
extern NSString *const DRApplicationIdentifier;
extern NSString *const DRAttributeModificationDate;
extern NSString *const DRBackupDate;
extern NSString *const DRBibliographicFile;
extern NSString *const DRBlockSize;
extern NSString *const DRContentModificationDate;
extern NSString *const DRCopyrightFile;
extern NSString *const DRCreationDate;
extern NSString *const DRDataPreparer;
extern NSString *const DRDefaultDate;
extern NSString *const DREffectiveDate;
extern NSString *const DRExpirationDate;
extern NSString *const DRHFSPlus;
extern NSString *const DRHFSPlusCatalogNodeID;
extern NSString *const DRHFSPlusTextEncodingHint;
extern NSString *const DRISO9660;
extern NSString *const DRISO9660LevelOne;
extern NSString *const DRISO9660LevelTwo;
extern NSString *const DRISO9660VersionNumber;
extern NSString *const DRISOLevel;
extern NSString *const DRISOMacExtensions;
extern NSString *const DRISORockRidgeExtensions;
extern NSString *const DRInvisible;
extern NSString *const DRJoliet;
extern NSString *const DRLinkTypeFinderAlias;
extern NSString *const DRLinkTypeHardLink;
extern NSString *const DRLinkTypeSymbolicLink;
extern NSString *const DRMacExtendedFinderFlags;
extern NSString *const DRMacFileCreator;
extern NSString *const DRMacFileType;
extern NSString *const DRMacFinderFlags;
extern NSString *const DRMacIconLocation;
extern NSString *const DRMacScrollPosition;
extern NSString *const DRMacWindowBounds;
extern NSString *const DRMacWindowView;
extern NSString *const DRPosixFileMode;
extern NSString *const DRPosixGID;
extern NSString *const DRPosixUID;
extern NSString *const DRPublisher;
extern NSString *const DRRecordingDate;
extern NSString *const DRSystemIdentifier;
extern NSString *const DRVolumeCheckedDate;
extern NSString *const DRVolumeCreationDate;
extern NSString *const DRVolumeEffectiveDate;
extern NSString *const DRVolumeExpirationDate;
extern NSString *const DRVolumeModificationDate;
extern NSString *const DRVolumeSet;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern NSString *const DRHFSActiveBlessedFolder;
extern NSString *const DRHFSClassicBlessedFolder;
extern NSString *const DRHFSDarwinBlessedFolder;
extern NSString *const DRHFSOpenFolder;
extern NSString *const DRHFSStartupFileSize;
extern NSString *const DRISOElToritoBootCatalogTemplate;
extern NSString *const DRISOElToritoVolumeDescriptor;
extern NSString *const DRSuppressMacSpecificFiles;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern NSString *const DRLocked;
extern NSString *const DRUDF;
extern NSString *const DRUDFApplicationIdentifierSuffix;
extern NSString *const DRUDFExtendedFilePermissions;
extern NSString *const DRUDFInterchangeLevel;
extern NSString *const DRUDFMaxInterchangeLevel;
extern NSString *const DRUDFMaxVolumeSequenceNumber;
extern NSString *const DRUDFPrimaryVolumeDescriptorNumber;
extern NSString *const DRUDFRealTimeFile;
extern NSString *const DRUDFVersion102;
extern NSString *const DRUDFVersion150;
extern NSString *const DRUDFVersion200;
extern NSString *const DRUDFVersion201;
extern NSString *const DRUDFVersion250;
extern NSString *const DRUDFVolumeSequenceNumber;
extern NSString *const DRUDFVolumeSetIdentifier;
extern NSString *const DRUDFVolumeSetImplementationUse;
extern NSString *const DRUDFVolumeSetTimestamp;
extern NSString *const DRUDFWriteVersion;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *const DRISOElToritoBootCatalogBootEntries;
extern NSString *const DRISOElToritoBootCatalogPlatformIdentifier;
extern NSString *const DRISOElToritoBootCatalogSystemIdentifier;
extern NSString *const DRISOElToritoBootEntryBootEmulationMode;
extern NSString *const DRISOElToritoBootEntryBootImage;
extern NSString *const DRISOElToritoBootEntryBootIndicator;
extern NSString *const DRISOElToritoBootEntryBootLoadSegment;
extern NSString *const DRISOElToritoBootEntryBootSectorCount;
extern NSString *const DRISOElToritoBootEntryBootSystemType;
extern NSString *const DRISOElToritoBootEntryPlatformIdentifier;
extern NSString *const DRISOElToritoBootEntrySectionIdentifier;
extern NSString *const DRMacFinderHideExtension;
#endif
