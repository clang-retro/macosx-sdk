/*
 * NSFileVersion.h: the saved versions of a file (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class NSArray, NSDate, NSDictionary, NSError, NSString, NSURL;

/* Options for addVersionOfItemAtURL:withContentsOfURL:options:error:. */
enum {
	NSFileVersionAddingByMoving = 1 << 0
};
typedef NSUInteger NSFileVersionAddingOptions;

/* Options for replaceItemAtURL:options:error:. */
enum {
	NSFileVersionReplacingByMoving = 1 << 0
};
typedef NSUInteger NSFileVersionReplacingOptions;

/* One version of a file: the current version, a saved version or a
 * version that is in conflict with the current version. */
@interface NSFileVersion : NSObject {
@private
	NSURL *_retro_fileURL;
	id _retro_addition;
	id _retro_deadVersionIdentifier;
	id _retro_nonLocalVersion;
	NSURL *_retro_contentsURL;
	BOOL _retro_isBackup;
	NSString *_retro_localizedName;
	NSString *_retro_localizedComputerName;
	NSDate *_retro_modificationDate;
	BOOL _retro_isResolved;
	BOOL _retro_contentsURLIsAccessed;
	id _retro_reserved;
}
+ (NSFileVersion *)currentVersionOfItemAtURL:(NSURL *)url;
+ (NSArray *)otherVersionsOfItemAtURL:(NSURL *)url;
+ (NSArray *)unresolvedConflictVersionsOfItemAtURL:(NSURL *)url;
+ (NSFileVersion *)versionOfItemAtURL:(NSURL *)url forPersistentIdentifier:(id)persistentIdentifier;
+ (NSFileVersion *)addVersionOfItemAtURL:(NSURL *)url withContentsOfURL:(NSURL *)contentsURL options:(NSFileVersionAddingOptions)options error:(NSError **)outError;
+ (NSURL *)temporaryDirectoryURLForNewVersionOfItemAtURL:(NSURL *)url;
@property (readonly) NSURL *URL;
@property (readonly) NSString *localizedName;
@property (readonly) NSString *localizedNameOfSavingComputer;
@property (readonly) NSDate *modificationDate;
@property (readonly) id<NSCoding> persistentIdentifier;
@property (readonly, getter=isConflict) BOOL conflict;
@property (getter=isResolved) BOOL resolved;
@property (getter=isDiscardable) BOOL discardable;
- (NSURL *)replaceItemAtURL:(NSURL *)url options:(NSFileVersionReplacingOptions)options error:(NSError **)error;
- (BOOL)removeAndReturnError:(NSError **)outError;
+ (BOOL)removeOtherVersionsOfItemAtURL:(NSURL *)url error:(NSError **)outError;
@end

#endif
