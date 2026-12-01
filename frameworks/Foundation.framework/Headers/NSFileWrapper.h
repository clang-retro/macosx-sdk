/*
 * NSFileWrapper.h: a file, a directory or a symbolic link, kept in
 * memory (in Foundation from 10.7; before 10.7 in the Application Kit).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class NSData, NSDictionary, NSError, NSString, NSURL;

/* Options for the read of a file wrapper. */
enum {
	NSFileWrapperReadingImmediate = 1 << 0,
	NSFileWrapperReadingWithoutMapping = 1 << 1
};
typedef NSUInteger NSFileWrapperReadingOptions;

/* Options for the write of a file wrapper. */
enum {
	NSFileWrapperWritingAtomic = 1 << 0,
	NSFileWrapperWritingWithNameUpdating = 1 << 1
};
typedef NSUInteger NSFileWrapperWritingOptions;

/* The contents and the attributes of a file system node: a regular
 * file, a directory or a symbolic link. */
@interface NSFileWrapper : NSObject <NSCoding> {
@private
	void *_retro_NSFileWrapper_reserved[6];
}
- (id)initWithURL:(NSURL *)url options:(NSFileWrapperReadingOptions)options error:(NSError **)outError;
- (id)initDirectoryWithFileWrappers:(NSDictionary *)childrenByPreferredName;
- (id)initRegularFileWithContents:(NSData *)contents;
- (id)initSymbolicLinkWithDestinationURL:(NSURL *)url;
- (id)initWithSerializedRepresentation:(NSData *)serializeRepresentation;
- (BOOL)isDirectory;
- (BOOL)isRegularFile;
- (BOOL)isSymbolicLink;
- (void)setPreferredFilename:(NSString *)fileName;
- (NSString *)preferredFilename;
- (void)setFilename:(NSString *)fileName;
- (NSString *)filename;
- (void)setFileAttributes:(NSDictionary *)fileAttributes;
- (NSDictionary *)fileAttributes;
- (BOOL)matchesContentsOfURL:(NSURL *)url;
- (BOOL)readFromURL:(NSURL *)url options:(NSFileWrapperReadingOptions)options error:(NSError **)outError;
- (BOOL)writeToURL:(NSURL *)url options:(NSFileWrapperWritingOptions)options originalContentsURL:(NSURL *)originalContentsURL error:(NSError **)outError;
- (NSData *)serializedRepresentation;
- (NSString *)addFileWrapper:(NSFileWrapper *)child;
- (NSString *)addRegularFileWithContents:(NSData *)data preferredFilename:(NSString *)fileName;
- (void)removeFileWrapper:(NSFileWrapper *)child;
- (NSDictionary *)fileWrappers;
- (NSString *)keyForFileWrapper:(NSFileWrapper *)child;
- (NSData *)regularFileContents;
- (NSURL *)symbolicLinkDestinationURL;
@end

/* The methods that use paths in place of URLs. Use the URL methods. */
@interface NSFileWrapper (NSDeprecated)
- (id)initWithPath:(NSString *)path;
- (id)initSymbolicLinkWithDestination:(NSString *)path;
- (BOOL)needsToBeUpdatedFromPath:(NSString *)path;
- (BOOL)updateFromPath:(NSString *)path;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)atomicFlag updateFilenames:(BOOL)updateFilenamesFlag;
- (NSString *)addFileWithPath:(NSString *)path;
- (NSString *)addSymbolicLinkWithDestination:(NSString *)path preferredFilename:(NSString *)filename;
- (NSString *)symbolicLinkDestination;
@end

#endif
