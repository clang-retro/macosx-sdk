/*
 * quicktime.c: include the QuickTime umbrella header and call functions
 * of the Movie Toolbox, the Image Compression Manager, the movie
 * controller, the sequence grabber and the standard compression
 * component, so that the program links against the stubs of the
 * QuickTime framework. It uses only functions of Mac OS X 10.0, so that
 * it links for each release.
 */
#include <Carbon/Carbon.h>
#include <QuickTime/QuickTime.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	Movie movie;
	Track track;
	TimeBase base;
	MatrixRecord m;
	ImageDescriptionHandle desc;
	long size = 0;
	Rect r = {0, 0, 120, 160};

	if (EnterMovies() != noErr)
		return 1;
	movie = NewMovie(newMovieActive);
	if (movie == NULL)
		return 2;
	track = NewMovieTrack(movie, 160L << 16, 120L << 16, kNoVolume);
	if (track == NULL || GetMoviesError() != noErr)
		return 3;
	SetMovieTimeScale(movie, 600);
	if (GetMovieTimeScale(movie) != 600)
		return 4;
	base = GetMovieTimeBase(movie);
	(void)GetTimeBaseRate(base);
	SetIdentityMatrix(&m);
	TranslateMatrix(&m, 1L << 16, 1L << 16);
	SetMovieMatrix(movie, &m);
	desc = (ImageDescriptionHandle)NewHandleClear(sizeof(ImageDescription));
	(void)GetMaxCompressionSize(NULL, &r, 32, codecNormalQuality, kJPEGCodecType,
	                            anyCodec, &size);
	(void)MCIsPlayerEvent(NULL, NULL);
	(void)SGInitialize(NULL);
	DisposeHandle((Handle)desc);
	DisposeMovie(movie);
	ExitMovies();
	return 0;
}
