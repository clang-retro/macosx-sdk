/*
 * QTMovieModernizer.h: convert a movie in an old QuickTime format to
 * H.264 or Apple ProRes (10.9).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>

/* The output formats of a modernizer. */
QTKIT_EXTERN NSString * const QTMovieModernizerOutputFormat_H264;
QTKIT_EXTERN NSString * const QTMovieModernizerOutputFormat_AppleProRes422;
QTKIT_EXTERN NSString * const QTMovieModernizerOutputFormat_AppleProRes4444;

/* The state of a modernizer. */
enum {
	QTMovieModernizerStatusUnknown = 0,
	QTMovieModernizerStatusPreparing = 1,
	QTMovieModernizerStatusRunning = 2,
	QTMovieModernizerStatusCancelled = 3,
	QTMovieModernizerStatusFailed = 4,
	QTMovieModernizerStatusCompletedWithSuccess = 5,
	QTMovieModernizerStatusNotRequired = 6
};
typedef NSInteger QTMovieModernizerStatus;

@interface QTMovieModernizer : NSObject {
@private
	id _retro_QTMovieModernizer_reserved;
}
/* Return YES when the movie at MOVIEURL must be converted. */
+ (BOOL)requiresModernization:(NSURL *)movieURL error:(NSError **)error;
/* Make a modernizer that writes the movie at SRC to DEST. */
- (id)initWithSourceURL:(NSURL *)src destinationURL:(NSURL *)dest;
/* Convert the movie, then call HANDLER. */
- (void)modernizeWithCompletionHandler:(void (^)(void))handler;
/* Stop the conversion. */
- (void)cancel;
@property (readonly) NSURL *sourceURL;
@property (readonly) NSURL *destinationURL;
@property (copy) NSString *outputFormat;
@property (readonly) NSError *error;
@property (readonly) QTMovieModernizerStatus status;
@end
