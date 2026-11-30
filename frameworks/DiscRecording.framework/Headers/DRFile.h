/*
 * DRFile.h: a file of a file system track: a real file, a file with
 * data from memory or from a producer, or a link (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRFSObject.h>
#import <DiscRecording/DRContentFile.h>

/* The forks of a file. */
typedef UInt32 DRFileFork;
enum {
	DRFileForkData = 0,
	DRFileForkResource = 1
};

/* A file. The producer of a virtual file gets the messages of
   DRFileDataProduction. */
@interface DRFile : DRFSObject
+ (DRFile *)fileWithPath:(NSString *)path;
- (id)initWithPath:(NSString *)path;
@end

/* Virtual files. */
@interface DRFile (VirtualFiles)
+ (DRFile *)virtualFileWithName:(NSString *)name data:(NSData *)data;
+ (DRFile *)virtualFileWithName:(NSString *)name dataProducer:(id)producer;
- (id)initWithName:(NSString *)name data:(NSData *)data;
- (id)initWithName:(NSString *)name dataProducer:(id)producer;
@end

/* Links. */
@interface DRFile (VirtualLinks)
+ (DRFile *)hardLinkPointingTo:(DRFSObject *)original inFilesystem:(NSString *)filesystem;
+ (DRFile *)symLinkPointingTo:(DRFSObject *)original inFilesystem:(NSString *)filesystem;
+ (DRFile *)finderAliasPointingTo:(DRFSObject *)original inFilesystem:(NSString *)filesystem;
- (id)initWithLinkType:(NSString *)linkType pointingTo:(DRFSObject *)original inFilesystem:(NSString *)filesystem;
@end

/* The messages that the producer of a virtual file gets. */
@interface NSObject (DRFileDataProduction)
- (uint64_t)calculateSizeOfFile:(DRFile *)file fork:(DRFileFork)fork estimating:(BOOL)estimate;
- (BOOL)prepareFileForBurn:(DRFile *)file;
- (uint32_t)produceFile:(DRFile *)file fork:(DRFileFork)fork intoBuffer:(char *)buffer length:(uint32_t)bufferLength
              atAddress:(uint64_t)address blockSize:(uint32_t)blockSize;
- (BOOL)prepareFileForVerification:(DRFile *)file;
- (void)cleanupFileAfterBurn:(DRFile *)file;
@end
