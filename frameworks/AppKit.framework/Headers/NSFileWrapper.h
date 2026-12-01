/*
 * NSFileWrapper.h: a file, a directory or a link, kept in memory.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* From 10.7 the class is in Foundation and the icon is in a category. */
#import <AppKit/NSFileWrapperExtensions.h>
#else

@class NSData, NSDictionary, NSImage, NSString;

/* The contents and the attributes of a file system node. */
@interface NSFileWrapper : NSObject <NSCoding> {
@private
	void *_retro_NSFileWrapper_reserved[6];
}
- (id)initDirectoryWithFileWrappers:(NSDictionary *)docs;
- (id)initRegularFileWithContents:(NSData *)data;
- (id)initSymbolicLinkWithDestination:(NSString *)path;
- (id)initWithPath:(NSString *)path;
- (id)initWithSerializedRepresentation:(NSData *)data;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)atomicFlag updateFilenames:(BOOL)updateFilenamesFlag;
- (NSData *)serializedRepresentation;
- (void)setFilename:(NSString *)filename;
- (NSString *)filename;
- (void)setPreferredFilename:(NSString *)filename;
- (NSString *)preferredFilename;
- (void)setFileAttributes:(NSDictionary *)attributes;
- (NSDictionary *)fileAttributes;
- (BOOL)isRegularFile;
- (BOOL)isDirectory;
- (BOOL)isSymbolicLink;
- (void)setIcon:(NSImage *)icon;
- (NSImage *)icon;
- (BOOL)needsToBeUpdatedFromPath:(NSString *)path;
- (BOOL)updateFromPath:(NSString *)path;
- (NSString *)addFileWrapper:(NSFileWrapper *)doc;
- (void)removeFileWrapper:(NSFileWrapper *)doc;
- (NSDictionary *)fileWrappers;
- (NSString *)keyForFileWrapper:(NSFileWrapper *)doc;
- (NSString *)addFileWithPath:(NSString *)path;
- (NSString *)addRegularFileWithContents:(NSData *)data preferredFilename:(NSString *)filename;
- (NSString *)addSymbolicLinkWithDestination:(NSString *)path preferredFilename:(NSString *)filename;
- (NSData *)regularFileContents;
- (NSString *)symbolicLinkDestination;
@end
#endif
