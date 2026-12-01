/*
 * IMServicePlugInFileTransferSessionSupport.h: the file transfer support of a service plug-in.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <IMServicePlugIn/IMServicePlugInProtocols.h>

@class IMServicePlugInFileTransferSession, IMServicePlugInIncomingFileTransferSession,
    IMServicePlugInOutgoingFileTransferSession;

/* The methods of a plug-in that sends and receives files. */
@protocol IMServicePlugInFileTransferSessionSupport
/* Start to send files to a handle. */
- (oneway void)startOutgoingFileTransferSession:(IMServicePlugInOutgoingFileTransferSession *)session
                                       toHandle:(NSString *)handle;
/* Accept the files that a handle sends. */
- (oneway void)acceptIncomingFileTransferSession:(IMServicePlugInIncomingFileTransferSession *)session;
/* Stop a session. */
- (oneway void)cancelFileTransferSession:(IMServicePlugInFileTransferSession *)session;
@end

/* The methods that the application gives to a plug-in that sends and receives files. */
@protocol IMServiceApplicationFileTransferSessionSupport <IMServiceApplication>
/* A handle wants to send files. */
- (oneway void)plugInDidReceiveIncomingFileTransferSession:(IMServicePlugInIncomingFileTransferSession *)session
                                                fromHandle:(NSString *)handle;
/* A handle accepted the files of the user. */
- (oneway void)plugInDidAcceptOutgoingFileTransferSession:(IMServicePlugInOutgoingFileTransferSession *)session;
/* A session ended (with an error, or not). */
- (oneway void)plugInDidFinishFileTransferSession:(IMServicePlugInFileTransferSession *)session error:(NSError *)error;
@end
