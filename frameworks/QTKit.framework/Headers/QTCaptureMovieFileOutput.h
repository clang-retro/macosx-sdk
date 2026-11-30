/*
 * QTCaptureMovieFileOutput.h: a capture output that records a QuickTime movie file (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTCaptureFileOutput.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The size of the instance variables of the classes here was not
 * measured on a real system: do not make subclasses. */
/* A movie file output. */
@interface QTCaptureMovieFileOutput : QTCaptureFileOutput {
@private
	void *_retro_QTCaptureMovieFileOutput_reserved[1];
}
- (id)init;
@end

#endif
