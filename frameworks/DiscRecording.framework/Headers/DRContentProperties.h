/*
 * DRContentProperties.h: the keys and values of the file system
 * properties of tracks, files and folders (ISO 9660, Joliet, UDF and
 * HFS+).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRContentProperties
#define _H_DRContentProperties

#include <DiscRecording/DRCoreObject.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const CFStringRef kDRAbstractFile;
extern const CFStringRef kDRAccessDate;
extern const CFStringRef kDRAllFilesystems;
extern const CFStringRef kDRApplicationIdentifier;
extern const CFStringRef kDRAttributeModificationDate;
extern const CFStringRef kDRBackupDate;
extern const CFStringRef kDRBibliographicFile;
extern const CFStringRef kDRBlockSize;
extern const CFStringRef kDRContentModificationDate;
extern const CFStringRef kDRCopyrightFile;
extern const CFStringRef kDRCreationDate;
extern const CFStringRef kDRDataPreparer;
extern const CFStringRef kDRDefaultDate;
extern const CFStringRef kDREffectiveDate;
extern const CFStringRef kDRExpirationDate;
extern const CFStringRef kDRHFSPlus;
extern const CFStringRef kDRHFSPlusCatalogNodeID;
extern const CFStringRef kDRHFSPlusTextEncodingHint;
extern const CFStringRef kDRISO9660;
extern const CFStringRef kDRISO9660LevelOne;
extern const CFStringRef kDRISO9660LevelTwo;
extern const CFStringRef kDRISO9660VersionNumber;
extern const CFStringRef kDRISOLevel;
extern const CFStringRef kDRISOMacExtensions;
extern const CFStringRef kDRISORockRidgeExtensions;
extern const CFStringRef kDRInvisible;
extern const CFStringRef kDRJoliet;
extern const CFStringRef kDRMacExtendedFinderFlags;
extern const CFStringRef kDRMacFileCreator;
extern const CFStringRef kDRMacFileType;
extern const CFStringRef kDRMacFinderFlags;
extern const CFStringRef kDRMacIconLocation;
extern const CFStringRef kDRMacScrollPosition;
extern const CFStringRef kDRMacWindowBounds;
extern const CFStringRef kDRMacWindowView;
extern const CFStringRef kDRPosixFileMode;
extern const CFStringRef kDRPosixGID;
extern const CFStringRef kDRPosixUID;
extern const CFStringRef kDRPublisher;
extern const CFStringRef kDRRecordingDate;
extern const CFStringRef kDRSystemIdentifier;
extern const CFStringRef kDRVolumeCheckedDate;
extern const CFStringRef kDRVolumeCreationDate;
extern const CFStringRef kDRVolumeEffectiveDate;
extern const CFStringRef kDRVolumeExpirationDate;
extern const CFStringRef kDRVolumeModificationDate;
extern const CFStringRef kDRVolumeSet;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern const CFStringRef kDRHFSActiveBlessedFolder;
extern const CFStringRef kDRHFSClassicBlessedFolder;
extern const CFStringRef kDRHFSDarwinBlessedFolder;
extern const CFStringRef kDRHFSOpenFolder;
extern const CFStringRef kDRHFSStartupFileSize;
extern const CFStringRef kDRISOElToritoBootCatalogTemplate;
extern const CFStringRef kDRISOElToritoVolumeDescriptor;
extern const CFStringRef kDRSuppressMacSpecificFiles;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern const CFStringRef kDRLocked;
extern const CFStringRef kDRUDF;
extern const CFStringRef kDRUDFApplicationIdentifierSuffix;
extern const CFStringRef kDRUDFExtendedFilePermissions;
extern const CFStringRef kDRUDFInterchangeLevel;
extern const CFStringRef kDRUDFMaxInterchangeLevel;
extern const CFStringRef kDRUDFMaxVolumeSequenceNumber;
extern const CFStringRef kDRUDFPrimaryVolumeDescriptorNumber;
extern const CFStringRef kDRUDFRealTimeFile;
extern const CFStringRef kDRUDFVersion102;
extern const CFStringRef kDRUDFVersion150;
extern const CFStringRef kDRUDFVersion200;
extern const CFStringRef kDRUDFVersion201;
extern const CFStringRef kDRUDFVersion250;
extern const CFStringRef kDRUDFVolumeSequenceNumber;
extern const CFStringRef kDRUDFVolumeSetIdentifier;
extern const CFStringRef kDRUDFVolumeSetImplementationUse;
extern const CFStringRef kDRUDFVolumeSetTimestamp;
extern const CFStringRef kDRUDFWriteVersion;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kDRISOElToritoBootCatalogBootEntries;
extern const CFStringRef kDRISOElToritoBootCatalogPlatformIdentifier;
extern const CFStringRef kDRISOElToritoBootCatalogSystemIdentifier;
extern const CFStringRef kDRISOElToritoBootEntryBootEmulationMode;
extern const CFStringRef kDRISOElToritoBootEntryBootImage;
extern const CFStringRef kDRISOElToritoBootEntryBootIndicator;
extern const CFStringRef kDRISOElToritoBootEntryBootLoadSegment;
extern const CFStringRef kDRISOElToritoBootEntryBootSectorCount;
extern const CFStringRef kDRISOElToritoBootEntryBootSystemType;
extern const CFStringRef kDRISOElToritoBootEntryPlatformIdentifier;
extern const CFStringRef kDRISOElToritoBootEntrySectionIdentifier;
extern const CFStringRef kDRMacFinderHideExtension;
#endif

#ifdef __cplusplus
}
#endif

#endif
