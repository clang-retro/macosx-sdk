/*
 * IMServicePlugInFileTransfer.h: a file of a file transfer session.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <IMServicePlugIn/IMServicePlugInTypes.h>

@class IMServicePlugInFileTransferSession;

/* A file that a file transfer session sends or receives. */
IMSERVICEPLUGIN_EXTERN_CLASS @interface IMServicePlugInFileTransfer : NSObject {
@protected
	IMServicePlugInFileTransferInternal *_internal;
}

/* Make a file transfer for a file. */
+ (id)fileTransferWithPath:(NSString *)path type:(NSString *)type totalBytes:(unsigned long long)totalBytes;

/* Make a file transfer for a file. */
- (id)initWithPath:(NSString *)path type:(NSString *)type totalBytes:(unsigned long long)totalBytes;

/* The session of the file transfer. */
@property(readonly) IMServicePlugInFileTransferSession *session;

/* The unique identifier of the file transfer. */
@property(readonly) NSString *guid;

/* The path of the file. */
@property(readonly) NSString *path;

/* The type of the file. */
@property(readonly) NSString *type;

/* The size of the file. */
@property(readonly) unsigned long long totalBytes;

/* The number of bytes that were sent or received. */
@property(readonly) unsigned long long transferredBytes;

@end

/* A file that a session receives. */
IMSERVICEPLUGIN_EXTERN_CLASS @interface IMServicePlugInIncomingFileTransfer : IMServicePlugInFileTransfer

/* Open the output stream again at the start of the file. */
- (void)resetOutputStream;

/* The stream that writes the file. */
@property(readonly) NSOutputStream *outputStream;

@end

/* A file that a session sends. */
IMSERVICEPLUGIN_EXTERN_CLASS @interface IMServicePlugInOutgoingFileTransfer : IMServicePlugInFileTransfer

/* Open the input stream again at the start of the file. */
- (void)resetInputStream;

/* The stream that reads the file. */
@property(readonly) NSInputStream *inputStream;

@end
