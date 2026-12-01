/*
 * NSPathUtilities.h: strings as paths of the file system.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Foundation documentation.
 */
#import <Foundation/NSString.h>

@class NSArray;
#import <Foundation/NSArray.h>

/* Path operations on strings. */
@interface NSString (NSStringPathExtensions)
+ (NSString *)pathWithComponents:(NSArray *)components;
- (NSArray *)pathComponents;
- (BOOL)isAbsolutePath;
- (NSString *)lastPathComponent;
- (NSString *)stringByDeletingLastPathComponent;
- (NSString *)stringByAppendingPathComponent:(NSString *)str;
- (NSString *)pathExtension;
- (NSString *)stringByDeletingPathExtension;
- (NSString *)stringByAppendingPathExtension:(NSString *)str;
- (NSString *)stringByAbbreviatingWithTildeInPath;
- (NSString *)stringByExpandingTildeInPath;
- (NSString *)stringByStandardizingPath;
- (NSString *)stringByResolvingSymlinksInPath;
- (const char *)fileSystemRepresentation;
- (BOOL)getFileSystemRepresentation:(char *)cname maxLength:(unsigned)max;
@end

FOUNDATION_EXPORT NSString *NSUserName(void);
FOUNDATION_EXPORT NSString *NSFullUserName(void);
FOUNDATION_EXPORT NSString *NSHomeDirectory(void);
FOUNDATION_EXPORT NSString *NSHomeDirectoryForUser(NSString *userName);
FOUNDATION_EXPORT NSString *NSTemporaryDirectory(void);
FOUNDATION_EXPORT NSString *NSOpenStepRootDirectory(void);

/* The standard directories of searchPathForDirectoriesInDomains. */
typedef enum {
	NSApplicationDirectory = 1,
	NSDemoApplicationDirectory,
	NSDeveloperApplicationDirectory,
	NSAdminApplicationDirectory,
	NSLibraryDirectory,
	NSDeveloperDirectory,
	NSUserDirectory,
	NSDocumentationDirectory,
	NSDocumentDirectory,
	NSCoreServiceDirectory,
	NSDesktopDirectory = 12,
	NSCachesDirectory = 13,
	NSApplicationSupportDirectory = 14,
	NSDownloadsDirectory = 15,
	NSAllApplicationsDirectory = 100,
	NSAllLibrariesDirectory = 101
} NSSearchPathDirectory;

/* The domains of searchPathForDirectoriesInDomains. */
typedef enum {
	NSUserDomainMask = 1,
	NSLocalDomainMask = 2,
	NSNetworkDomainMask = 4,
	NSSystemDomainMask = 8,
	NSAllDomainsMask = 0x0ffff
} NSSearchPathDomainMask;

/* Return the paths of a standard directory in the domains of the mask. */
FOUNDATION_EXPORT NSArray *NSSearchPathForDirectoriesInDomains(NSSearchPathDirectory directory, NSSearchPathDomainMask domainMask, BOOL expandTilde);

@interface NSArray (NSArrayPathExtensions)
- (NSArray *)pathsMatchingExtensions:(NSArray *)filterTypes;
@end

@interface NSString (NSStringPathExtensions2)
- (NSUInteger)completePathIntoString:(NSString **)outputName caseSensitive:(BOOL)flag matchesIntoArray:(NSArray **)outputArray filterTypes:(NSArray *)filterTypes;
- (NSArray *)stringsByAppendingPaths:(NSArray *)paths;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The directories that came with 10.6. */
enum {
	NSAutosavedInformationDirectory = 11,
	NSInputMethodsDirectory = 16,
	NSMoviesDirectory = 17,
	NSMusicDirectory = 18,
	NSPicturesDirectory = 19,
	NSPrinterDescriptionDirectory = 20,
	NSSharedPublicDirectory = 21,
	NSPreferencePanesDirectory = 22,
	NSItemReplacementDirectory = 99
};
#endif
