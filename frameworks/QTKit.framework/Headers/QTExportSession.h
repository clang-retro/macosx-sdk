/*
 * QTExportSession.h: export a movie to a file with a preset, in the
 * background. Mac OS X 10.7 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTExportOptions.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class QTMovie, QTExportSession;

/* The messages that an export session sends to its delegate. */
@protocol QTExportSessionDelegate <NSObject>
@optional
/* The export finished without an error. */
- (void)exportSessionDidSucceed:(QTExportSession *)exportSession;

/* The export stopped because of ERROR. */
- (void)exportSession:(QTExportSession *)exportSession didFailWithError:(NSError *)error;

/* The export was cancelled. */
- (void)exportSessionWasCancelled:(QTExportSession *)exportSession;

/* The export made progress: PROGRESS is from 0.0 to 1.0. */
- (void)exportSession:(QTExportSession *)exportSession didReachProgress:(double)progress;
@end

/* An export of a movie to a file. */
@interface QTExportSession : NSObject
{
@private
	void *_reserved;
}

/* Prepare the export of MOVIE with EXPORTOPTIONS to OUTPUTURL. On failure, return nil and set ERROR. */
- (id)initWithMovie:(QTMovie *)movie exportOptions:(QTExportOptions *)exportOptions outputURL:(NSURL *)outputURL error:(NSError **)error;

/* Start the export in the background. */
- (void)run;

/* Stop the export. */
- (void)cancel;

/* Wait until the export finishes. Return YES on success; on failure set ERROR. */
- (BOOL)waitUntilFinished:(NSError **)error;

/* Return YES when the export was cancelled. */
- (BOOL)isCancelled;

/* Return YES when the export finished. */
- (BOOL)isFinished;

/* Return the progress of the export, from 0.0 to 1.0. */
- (double)progress;

/* Return the delegate of the session. */
- (id<QTExportSessionDelegate>)delegate;

/* Set the delegate of the session. */
- (void)setDelegate:(id<QTExportSessionDelegate>)delegate;
@end

#endif
