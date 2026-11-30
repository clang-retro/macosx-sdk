/*
 * QTCaptureOutput.h: the abstract class of the outputs of a capture session (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* A capture output. */
@interface QTCaptureOutput : NSObject {
	void *_retro_QTCaptureOutput_reserved[4];
}
- (NSArray *)connections;
@end

#endif
