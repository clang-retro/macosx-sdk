/*
 * NSFileManager.h: work with the files and the directories of the file
 * system.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#include <CoreFoundation/CFBase.h>
#import <Foundation/NSEnumerator.h>
#import <Foundation/NSDictionary.h>
#import <Foundation/NSPathUtilities.h>

@class NSArray, NSData, NSDate, NSDirectoryEnumerator, NSError, NSNumber, NSString;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The first version of Foundation in which NSFileManager copies resource forks. */
#define NSFoundationVersionWithFileManagerResourceForkSupport 412
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Options for mountedVolumeURLsIncludingResourceValuesForKeys:options:. */
enum {
	NSVolumeEnumerationSkipHiddenVolumes = 1UL << 1,
	NSVolumeEnumerationProduceFileReferenceURLs = 1UL << 2
};
typedef NSUInteger NSVolumeEnumerationOptions;

/* Options for the methods that enumerate the contents of a directory. */
enum {
	NSDirectoryEnumerationSkipsSubdirectoryDescendants = 1UL << 0,
	NSDirectoryEnumerationSkipsPackageDescendants = 1UL << 1,
	NSDirectoryEnumerationSkipsHiddenFiles = 1UL << 2
};
typedef NSUInteger NSDirectoryEnumerationOptions;

/* Options for replaceItemAtURL:withItemAtURL:backupItemName:options:resultingItemURL:error:. */
enum {
	NSFileManagerItemReplacementUsingNewMetadataOnly = 1UL << 0,
	NSFileManagerItemReplacementWithoutDeletingBackupItem = 1UL << 1
};
typedef NSUInteger NSFileManagerItemReplacementOptions;
#endif

/* Finds, makes, copies, moves and removes files. */
@interface NSFileManager : NSObject
+ (NSFileManager *)defaultManager;
- (id)delegate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setDelegate:(id)delegate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)setAttributes:(NSDictionary *)attributes ofItemAtPath:(NSString *)path error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)createDirectoryAtPath:(NSString *)path withIntermediateDirectories:(BOOL)createIntermediates attributes:(NSDictionary *)attributes error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)contentsOfDirectoryAtPath:(NSString *)path error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)subpathsOfDirectoryAtPath:(NSString *)path error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDictionary *)attributesOfItemAtPath:(NSString *)path error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDictionary *)attributesOfFileSystemForPath:(NSString *)path error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)createSymbolicLinkAtPath:(NSString *)path withDestinationPath:(NSString *)destPath error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)destinationOfSymbolicLinkAtPath:(NSString *)path error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)copyItemAtPath:(NSString *)srcPath toPath:(NSString *)dstPath error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)moveItemAtPath:(NSString *)srcPath toPath:(NSString *)dstPath error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)linkItemAtPath:(NSString *)srcPath toPath:(NSString *)dstPath error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)removeItemAtPath:(NSString *)path error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDictionary *)fileAttributesAtPath:(NSString *)path traverseLink:(BOOL)yorn;
- (BOOL)changeFileAttributes:(NSDictionary *)attributes atPath:(NSString *)path;
- (NSArray *)directoryContentsAtPath:(NSString *)path;
- (NSDictionary *)fileSystemAttributesAtPath:(NSString *)path;
- (NSString *)pathContentOfSymbolicLinkAtPath:(NSString *)path;
- (BOOL)createSymbolicLinkAtPath:(NSString *)path pathContent:(NSString *)otherpath;
- (BOOL)createDirectoryAtPath:(NSString *)path attributes:(NSDictionary *)attributes;
- (BOOL)linkPath:(NSString *)src toPath:(NSString *)dest handler:(id)handler;
- (BOOL)copyPath:(NSString *)src toPath:(NSString *)dest handler:(id)handler;
- (BOOL)movePath:(NSString *)src toPath:(NSString *)dest handler:(id)handler;
- (BOOL)removeFileAtPath:(NSString *)path handler:(id)handler;
- (NSString *)currentDirectoryPath;
- (BOOL)changeCurrentDirectoryPath:(NSString *)path;
- (BOOL)fileExistsAtPath:(NSString *)path;
- (BOOL)fileExistsAtPath:(NSString *)path isDirectory:(BOOL *)isDirectory;
- (BOOL)isReadableFileAtPath:(NSString *)path;
- (BOOL)isWritableFileAtPath:(NSString *)path;
- (BOOL)isExecutableFileAtPath:(NSString *)path;
- (BOOL)isDeletableFileAtPath:(NSString *)path;
- (BOOL)contentsEqualAtPath:(NSString *)path1 andPath:(NSString *)path2;
- (NSString *)displayNameAtPath:(NSString *)path;
- (NSArray *)componentsToDisplayForPath:(NSString *)path AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSDirectoryEnumerator *)enumeratorAtPath:(NSString *)path;
- (NSArray *)subpathsAtPath:(NSString *)path;
- (NSData *)contentsAtPath:(NSString *)path;
- (BOOL)createFileAtPath:(NSString *)path contents:(NSData *)data attributes:(NSDictionary *)attr;
- (const char *)fileSystemRepresentationWithPath:(NSString *)path;
- (NSString *)stringWithFileSystemRepresentation:(const char *)str length:(NSUInteger)len;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSURL *)URLForDirectory:(NSSearchPathDirectory)directory inDomain:(NSSearchPathDomainMask)inDomain appropriateForURL:(NSURL *)url create:(BOOL)flag error:(NSError **)error;
- (NSArray *)URLsForDirectory:(NSSearchPathDirectory)directory inDomains:(NSSearchPathDomainMask)inDomains;
- (BOOL)copyItemAtURL:(NSURL *)url toURL:(NSURL *)url2 error:(NSError **)error;
- (BOOL)linkItemAtURL:(NSURL *)url toURL:(NSURL *)url2 error:(NSError **)error;
- (BOOL)moveItemAtURL:(NSURL *)url toURL:(NSURL *)url2 error:(NSError **)error;
- (BOOL)removeItemAtURL:(NSURL *)url error:(NSError **)error;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSArray *)contentsOfDirectoryAtURL:(NSURL *)url includingPropertiesForKeys:(NSArray *)keys options:(NSDirectoryEnumerationOptions)opts error:(NSError **)error;
#if NS_BLOCKS_AVAILABLE
- (NSDirectoryEnumerator *)enumeratorAtURL:(NSURL *)url includingPropertiesForKeys:(NSArray *)keys options:(NSDirectoryEnumerationOptions)opts errorHandler:(BOOL (^)(NSURL *, NSError *))predicate;
#endif
- (NSArray *)mountedVolumeURLsIncludingResourceValuesForKeys:(NSArray *)keys options:(NSVolumeEnumerationOptions)opts;
- (BOOL)replaceItemAtURL:(NSURL *)url withItemAtURL:(NSURL *)url2 backupItemName:(NSString *)string options:(NSFileManagerItemReplacementOptions)opts resultingItemURL:(NSURL **)resultingItemURL error:(NSError **)error;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (BOOL)createDirectoryAtURL:(NSURL *)url withIntermediateDirectories:(BOOL)createIntermediates attributes:(NSDictionary *)attributes error:(NSError **)error;
- (BOOL)createSymbolicLinkAtURL:(NSURL *)url withDestinationURL:(NSURL *)destURL error:(NSError **)error;
- (BOOL)setUbiquitous:(BOOL)flag itemAtURL:(NSURL *)url destinationURL:(NSURL *)destinationURL error:(NSError **)error;
- (BOOL)isUbiquitousItemAtURL:(NSURL *)url;
- (BOOL)startDownloadingUbiquitousItemAtURL:(NSURL *)url error:(NSError **)error;
- (BOOL)evictUbiquitousItemAtURL:(NSURL *)url error:(NSError **)error;
- (NSURL *)URLForUbiquityContainerIdentifier:(NSString *)containerIdentifier;
- (NSURL *)URLForPublishingUbiquitousItemAtURL:(NSURL *)url expirationDate:(NSDate **)outDate error:(NSError **)error;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* Move the item at URL to the Trash. */
- (BOOL)trashItemAtURL:(NSURL *)url resultingItemURL:(NSURL **)outResultingURL error:(NSError **)error;
/* An object that identifies the iCloud account of the user, or nil. */
- (id)ubiquityIdentityToken;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* Posted when the iCloud account of the user changes. */
FOUNDATION_EXPORT NSString * const NSUbiquityIdentityDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif

/* The methods that the handler of a copy, move, link or remove can implement. */
@interface NSObject (NSCopyLinkMoveHandler)
- (BOOL)fileManager:(NSFileManager *)fm shouldProceedAfterError:(NSDictionary *)errorInfo;
- (void)fileManager:(NSFileManager *)fm willProcessPath:(NSString *)path;
@end

/* The methods that the delegate of a file manager can implement (10.5). */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@protocol NSFileManagerDelegate <NSObject>
@optional
#else
@interface NSObject (NSFileManagerFileOperationAdditions)
#endif
- (BOOL)fileManager:(NSFileManager *)fileManager shouldCopyItemAtPath:(NSString *)srcPath toPath:(NSString *)dstPath;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldProceedAfterError:(NSError *)error copyingItemAtPath:(NSString *)srcPath toPath:(NSString *)dstPath;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldMoveItemAtPath:(NSString *)srcPath toPath:(NSString *)dstPath;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldProceedAfterError:(NSError *)error movingItemAtPath:(NSString *)srcPath toPath:(NSString *)dstPath;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldLinkItemAtPath:(NSString *)srcPath toPath:(NSString *)dstPath;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldProceedAfterError:(NSError *)error linkingItemAtPath:(NSString *)srcPath toPath:(NSString *)dstPath;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldRemoveItemAtPath:(NSString *)path;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldProceedAfterError:(NSError *)error removingItemAtPath:(NSString *)path;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (BOOL)fileManager:(NSFileManager *)fileManager shouldCopyItemAtURL:(NSURL *)url toURL:(NSURL *)url2;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldLinkItemAtURL:(NSURL *)url toURL:(NSURL *)url2;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldMoveItemAtURL:(NSURL *)url toURL:(NSURL *)url2;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldProceedAfterError:(NSError *)error copyingItemAtURL:(NSURL *)url toURL:(NSURL *)url2;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldProceedAfterError:(NSError *)error linkingItemAtURL:(NSURL *)url toURL:(NSURL *)url2;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldProceedAfterError:(NSError *)error movingItemAtURL:(NSURL *)url toURL:(NSURL *)url2;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldProceedAfterError:(NSError *)error removingItemAtURL:(NSURL *)url;
- (BOOL)fileManager:(NSFileManager *)fileManager shouldRemoveItemAtURL:(NSURL *)url;
#endif
@end

/* Gives the paths of the files under a directory, one by one. */
@interface NSDirectoryEnumerator : NSEnumerator
- (NSDictionary *)fileAttributes;
- (NSDictionary *)directoryAttributes;
- (void)skipDescendents;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSUInteger)level;
- (void)skipDescendants;
#endif
@end

/* The keys and the values of the attribute dictionary of a file. */
FOUNDATION_EXPORT NSString * const NSFileType;
FOUNDATION_EXPORT NSString * const NSFileTypeDirectory;
FOUNDATION_EXPORT NSString * const NSFileTypeRegular;
FOUNDATION_EXPORT NSString * const NSFileTypeSymbolicLink;
FOUNDATION_EXPORT NSString * const NSFileTypeSocket;
FOUNDATION_EXPORT NSString * const NSFileTypeCharacterSpecial;
FOUNDATION_EXPORT NSString * const NSFileTypeBlockSpecial;
FOUNDATION_EXPORT NSString * const NSFileTypeUnknown;
FOUNDATION_EXPORT NSString * const NSFileSize;
FOUNDATION_EXPORT NSString * const NSFileModificationDate;
FOUNDATION_EXPORT NSString * const NSFileReferenceCount;
FOUNDATION_EXPORT NSString * const NSFileDeviceIdentifier;
FOUNDATION_EXPORT NSString * const NSFileOwnerAccountName;
FOUNDATION_EXPORT NSString * const NSFileGroupOwnerAccountName;
FOUNDATION_EXPORT NSString * const NSFilePosixPermissions;
FOUNDATION_EXPORT NSString * const NSFileSystemNumber;
FOUNDATION_EXPORT NSString * const NSFileSystemFileNumber;
FOUNDATION_EXPORT NSString * const NSFileExtensionHidden;
FOUNDATION_EXPORT NSString * const NSFileHFSCreatorCode;
FOUNDATION_EXPORT NSString * const NSFileHFSTypeCode;
FOUNDATION_EXPORT NSString * const NSFileImmutable;
FOUNDATION_EXPORT NSString * const NSFileAppendOnly;
FOUNDATION_EXPORT NSString * const NSFileCreationDate;
FOUNDATION_EXPORT NSString * const NSFileOwnerAccountID;
FOUNDATION_EXPORT NSString * const NSFileGroupOwnerAccountID;
FOUNDATION_EXPORT NSString * const NSFileBusy AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FOUNDATION_EXPORT NSString * const NSFileSystemSize;
FOUNDATION_EXPORT NSString * const NSFileSystemFreeSize;
FOUNDATION_EXPORT NSString * const NSFileSystemNodes;
FOUNDATION_EXPORT NSString * const NSFileSystemFreeNodes;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The key and the values of the data protection of a file. */
FOUNDATION_EXPORT NSString * const NSFileProtectionKey;
FOUNDATION_EXPORT NSString * const NSFileProtectionNone;
FOUNDATION_EXPORT NSString * const NSFileProtectionComplete;
FOUNDATION_EXPORT NSString * const NSFileProtectionCompleteUnlessOpen;
FOUNDATION_EXPORT NSString * const NSFileProtectionCompleteUntilFirstUserAuthentication;
#endif

/* The methods that read the values of an attribute dictionary. */
@interface NSDictionary (NSFileAttributes)
- (unsigned long long)fileSize;
- (NSDate *)fileModificationDate;
- (NSString *)fileType;
- (NSUInteger)filePosixPermissions;
- (NSString *)fileOwnerAccountName;
- (NSString *)fileGroupOwnerAccountName;
- (NSInteger)fileSystemNumber;
- (NSUInteger)fileSystemFileNumber;
- (BOOL)fileExtensionHidden;
- (OSType)fileHFSCreatorCode;
- (OSType)fileHFSTypeCode;
- (BOOL)fileIsImmutable;
- (BOOL)fileIsAppendOnly;
- (NSDate *)fileCreationDate;
- (NSNumber *)fileOwnerAccountID;
- (NSNumber *)fileGroupOwnerAccountID;
@end

