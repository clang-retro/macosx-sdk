/*
 * QTCaptureMovieFileOutput.h: a capture output that records a QuickTime movie file (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTCaptureFileOutput.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The reserved words of the classes here give the instance sizes of
 * the classes on Mac OS X 10.5 (measured). */
/* A movie file output. */
@interface QTCaptureMovieFileOutput : QTCaptureFileOutput {
@private
	void *_retro_QTCaptureMovieFileOutput_reserved[2];
}
- (id)init;
@end

#endif
