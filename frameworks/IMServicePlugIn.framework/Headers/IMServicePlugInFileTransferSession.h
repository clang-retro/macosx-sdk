/*
 * IMServicePlugInFileTransferSession.h: a session that sends or receives files.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <IMServicePlugIn/IMServicePlugInTypes.h>

@class IMServicePlugInIncomingFileTransfer, IMServicePlugInOutgoingFileTransfer;

/* A session that sends or receives files. */
IMSERVICEPLUGIN_EXTERN_CLASS @interface IMServicePlugInFileTransferSession : NSObject

/* The unique identifier of the session. */
@property(readonly) NSString *guid;

/* The name of the folder that holds the files. */
@property(readonly) NSString *containerName;

@end

/* A session that receives files. */
IMSERVICEPLUGIN_EXTERN_CLASS @interface IMServicePlugInIncomingFileTransferSession : IMServicePlugInFileTransferSession

/* Set the name of the folder that holds the files. */
- (void)setContainerName:(NSString *)containerName;

/* Add a file to the session. */
- (void)addIncomingFileTransfer:(IMServicePlugInIncomingFileTransfer *)fileTransfer;

/* Return the files of the session. */
- (NSArray *)incomingFileTransfers;

/* Return the file of the session that has the given path. */
- (IMServicePlugInIncomingFileTransfer *)incomingFileTransferForPath:(NSString *)path;

@end

/* A session that sends files. */
IMSERVICEPLUGIN_EXTERN_CLASS @interface IMServicePlugInOutgoingFileTransferSession : IMServicePlugInFileTransferSession

/* Return the file of the session that has the given path. */
- (IMServicePlugInOutgoingFileTransfer *)outgoingFileTransferForPath:(NSString *)path;

/* The files of the session. */
@property(readonly) NSArray *outgoingFileTransfers;

@end
