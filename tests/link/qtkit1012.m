/*
 * qtkit1012.m: use QTMovieModernizer, the only class that the QTKit
 * headers of macOS 10.12 and later declare, so that the program links
 * against the stub of QTKit.
 */
#import <QTKit/QTKit.h>

/* Make a modernizer for H.264 and read its state. */
int main(void)
{
	NSURL *src = [NSURL fileURLWithPath:@"/tmp/old.mov"];
	NSURL *dest = [NSURL fileURLWithPath:@"/tmp/new.mov"];
	QTMovieModernizer *m = [[QTMovieModernizer alloc] initWithSourceURL:src destinationURL:dest];

	m.outputFormat = QTMovieModernizerOutputFormat_H264;
	return m.status == QTMovieModernizerStatusUnknown ? 0 : 1;
}
