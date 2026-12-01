/*
 * NSURL.h: uniform resource locators.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSString.h>
#import <Foundation/NSURLHandle.h>

@class NSNumber, NSData, NSDictionary, NSURLHandle, NSArray, NSError;

FOUNDATION_EXPORT NSString * const NSURLFileScheme;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Options for bookmarkDataWithOptions:includingResourceValuesForKeys:relativeToURL:error:. */
enum {
	NSURLBookmarkCreationPreferFileIDResolution = (1UL << 8),
	NSURLBookmarkCreationMinimalBookmark = (1UL << 9),
	NSURLBookmarkCreationSuitableForBookmarkFile = (1UL << 10)
};
typedef NSUInteger NSURLBookmarkCreationOptions;

/* Options for URLByResolvingBookmarkData:options:relativeToURL:bookmarkDataIsStale:error:. */
enum {
	NSURLBookmarkResolutionWithoutUI = (1UL << 8),
	NSURLBookmarkResolutionWithoutMounting = (1UL << 9)
};
typedef NSUInteger NSURLBookmarkResolutionOptions;

typedef NSUInteger NSURLBookmarkFileCreationOptions;
#endif

/* A URL, which can be relative to a base URL. */
@interface NSURL : NSObject <NSCoding, NSCopying, NSURLHandleClient> {
@private
	NSString *_retro_urlString;
	NSURL *_retro_baseURL;
	void *_retro_clients;
	void *_retro_reserved;
}
- (id)initWithScheme:(NSString *)scheme host:(NSString *)host path:(NSString *)path;
- (id)initFileURLWithPath:(NSString *)path isDirectory:(BOOL)isDir AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initFileURLWithPath:(NSString *)path;
+ (id)fileURLWithPath:(NSString *)path isDirectory:(BOOL)isDir AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (id)fileURLWithPath:(NSString *)path;
- (id)initWithString:(NSString *)URLString;
- (id)initWithString:(NSString *)URLString relativeToURL:(NSURL *)baseURL;
+ (id)URLWithString:(NSString *)URLString;
+ (id)URLWithString:(NSString *)URLString relativeToURL:(NSURL *)baseURL;
- (NSString *)absoluteString;
- (NSString *)relativeString;
- (NSURL *)baseURL;
- (NSURL *)absoluteURL;
- (NSString *)scheme;
- (NSString *)resourceSpecifier;
- (NSString *)host;
- (NSNumber *)port;
- (NSString *)user;
- (NSString *)password;
- (NSString *)path;
- (NSString *)fragment;
- (NSString *)parameterString;
- (NSString *)query;
- (NSString *)relativePath;
- (BOOL)isFileURL;
- (NSURL *)standardizedURL;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (NSData *)bookmarkDataWithContentsOfURL:(NSURL *)url error:(NSError **)error;
+ (NSDictionary *)resourceValuesForKeys:(NSArray *)keys fromBookmarkData:(NSData *)data;
- (BOOL)checkResourceIsReachableAndReturnError:(NSError **)error;
- (NSURL *)filePathURL;
- (NSURL *)fileReferenceURL;
- (BOOL)getResourceValue:(id *)value forKey:(NSString *)key error:(NSError **)error;
- (BOOL)isFileReferenceURL;
- (NSDictionary *)resourceValuesForKeys:(NSArray *)keys error:(NSError **)error;
- (BOOL)setResourceValue:(id)value forKey:(NSString *)key error:(NSError **)error;
- (BOOL)setResourceValues:(NSDictionary *)keyedValues error:(NSError **)error;
+ (id)URLByResolvingBookmarkData:(NSData *)data options:(NSURLBookmarkResolutionOptions)opts relativeToURL:(NSURL *)url bookmarkDataIsStale:(BOOL *)isStale error:(NSError **)error;
+ (BOOL)writeBookmarkData:(NSData *)bookmarkData toURL:(NSURL *)url options:(NSURLBookmarkFileCreationOptions)opts error:(NSError **)error;
- (NSData *)bookmarkDataWithOptions:(NSURLBookmarkCreationOptions)options includingResourceValuesForKeys:(NSArray *)keys relativeToURL:(NSURL *)url error:(NSError **)error;
- (id)initByResolvingBookmarkData:(NSData *)data options:(NSURLBookmarkResolutionOptions)opts relativeToURL:(NSURL *)url bookmarkDataIsStale:(BOOL *)isStale error:(NSError **)error;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The path methods of a file URL. */
@interface NSURL (NSURLPathUtilities)
+ (NSURL *)fileURLWithPathComponents:(NSArray *)pathComponents;
- (NSURL *)URLByAppendingPathComponent:(NSString *)pathComponent;
- (NSURL *)URLByAppendingPathExtension:(NSString *)pathExtension;
- (NSURL *)URLByDeletingLastPathComponent;
- (NSURL *)URLByDeletingPathExtension;
- (NSURL *)URLByResolvingSymlinksInPath;
- (NSURL *)URLByStandardizingPath;
- (NSString *)lastPathComponent;
- (NSArray *)pathComponents;
- (NSString *)pathExtension;
@end
#endif

@interface NSString (NSURLUtilities)
- (NSString *)stringByAddingPercentEscapesUsingEncoding:(NSStringEncoding)enc;
- (NSString *)stringByReplacingPercentEscapesUsingEncoding:(NSStringEncoding)enc;
@end

/* The old interface that loads the resource of a URL. Use NSURLConnection. */
@interface NSURL (NSURLLoading)
- (NSData *)resourceDataUsingCache:(BOOL)shouldUseCache;
- (void)loadResourceDataNotifyingClient:(id)client usingCache:(BOOL)shouldUseCache;
- (id)propertyForKey:(NSString *)propertyKey;
- (BOOL)setResourceData:(NSData *)data;
- (BOOL)setProperty:(id)property forKey:(NSString *)propertyKey;
- (NSURLHandle *)URLHandleUsingCache:(BOOL)shouldUseCache;
@end

/* The methods that the client of an NSURL load can implement. */
@interface NSObject (NSURLClient)
- (void)URL:(NSURL *)sender resourceDataDidBecomeAvailable:(NSData *)newBytes;
- (void)URLResourceDidFinishLoading:(NSURL *)sender;
- (void)URLResourceDidCancelLoading:(NSURL *)sender;
- (void)URL:(NSURL *)sender resourceDidFailLoadingWithReason:(NSString *)reason;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* The keys of the resource values of a file system URL. */
FOUNDATION_EXPORT NSString * const NSURLNameKey;
FOUNDATION_EXPORT NSString * const NSURLLocalizedNameKey;
FOUNDATION_EXPORT NSString * const NSURLIsRegularFileKey;
FOUNDATION_EXPORT NSString * const NSURLIsDirectoryKey;
FOUNDATION_EXPORT NSString * const NSURLIsSymbolicLinkKey;
FOUNDATION_EXPORT NSString * const NSURLIsVolumeKey;
FOUNDATION_EXPORT NSString * const NSURLIsPackageKey;
FOUNDATION_EXPORT NSString * const NSURLIsSystemImmutableKey;
FOUNDATION_EXPORT NSString * const NSURLIsUserImmutableKey;
FOUNDATION_EXPORT NSString * const NSURLIsHiddenKey;
FOUNDATION_EXPORT NSString * const NSURLHasHiddenExtensionKey;
FOUNDATION_EXPORT NSString * const NSURLCreationDateKey;
FOUNDATION_EXPORT NSString * const NSURLContentAccessDateKey;
FOUNDATION_EXPORT NSString * const NSURLContentModificationDateKey;
FOUNDATION_EXPORT NSString * const NSURLAttributeModificationDateKey;
FOUNDATION_EXPORT NSString * const NSURLLinkCountKey;
FOUNDATION_EXPORT NSString * const NSURLParentDirectoryURLKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeURLKey;
FOUNDATION_EXPORT NSString * const NSURLTypeIdentifierKey;
FOUNDATION_EXPORT NSString * const NSURLLocalizedTypeDescriptionKey;
FOUNDATION_EXPORT NSString * const NSURLLabelNumberKey;
FOUNDATION_EXPORT NSString * const NSURLLabelColorKey;
FOUNDATION_EXPORT NSString * const NSURLLocalizedLabelKey;
FOUNDATION_EXPORT NSString * const NSURLEffectiveIconKey;
FOUNDATION_EXPORT NSString * const NSURLCustomIconKey;
FOUNDATION_EXPORT NSString * const NSURLFileSizeKey;
FOUNDATION_EXPORT NSString * const NSURLFileAllocatedSizeKey;
FOUNDATION_EXPORT NSString * const NSURLIsAliasFileKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeLocalizedFormatDescriptionKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeTotalCapacityKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeAvailableCapacityKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeResourceCountKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeSupportsPersistentIDsKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeSupportsSymbolicLinksKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeSupportsHardLinksKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeSupportsJournalingKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeIsJournalingKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeSupportsSparseFilesKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeSupportsZeroRunsKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeSupportsCaseSensitiveNamesKey;
FOUNDATION_EXPORT NSString * const NSURLVolumeSupportsCasePreservedNamesKey;
#endif
