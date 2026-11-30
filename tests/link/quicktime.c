/*
 * quicktime.c: include the QuickTime umbrella header and call functions
 * of the Movie Toolbox, the Image Compression Manager, the movie
 * controller, the sequence grabber and the standard compression
 * component, the media handler calls, the note allocator and the tune
 * player of QuickTime Music, and the stream buffers of QuickTime
 * Streaming, the image codec, data codec and video bottleneck calls, the
 * statistics helpers and preferences of QuickTime Streaming and the
 * sample tables of QuickTime 7, so that the program links against the stubs of the
 * QuickTime framework. The functions of 10.4 (the movie properties and
 * the audio controls of QuickTime 7) are only for a deployment target
 * of 10.4 or later, so that the program links for each release.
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
	QTAtomContainer atoms;
	QTAtom atom;
	SInt32 value = 1;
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
	if (QTNewAtomContainer(&atoms) != noErr)
		return 5;
	if (QTInsertChild(atoms, kParentAtomIsContainer, 'test', 1, 0, sizeof value,
	                  &value, &atom) != noErr)
		return 6;
	if (QTCountChildrenOfType(atoms, kParentAtomIsContainer, 'test') != 1)
		return 7;
	QTDisposeAtomContainer(atoms);
	{
		GraphicsImportComponent importer = NULL;
		Handle ref = NewHandle(0);

		if (GetGraphicsImporterForDataRef(ref, 'hndl', &importer) == noErr)
			CloseComponent(importer);
		DisposeHandle(ref);
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		TimeScale scale = 0;
		ByteCount used = 0;

		if (SetMovieAudioGain(movie, 0.5f, 0) != noErr)
			return 8;
		ICMCompressionSessionOptionsRef options = NULL;

		if (QTGetMovieProperty(movie, kQTPropertyClass_Movie, kQTMoviePropertyID_TimeScale,
		                       sizeof scale, &scale, &used) != noErr || scale != 600)
			return 9;
		if (ICMCompressionSessionOptionsCreate(kCFAllocatorDefault, &options) != noErr)
			return 10;
		ICMCompressionSessionOptionsSetAllowFrameReordering(options, false);
		ICMCompressionSessionOptionsRelease(options);
	}
#endif
	{
		NoteAllocator na = OpenDefaultComponent(kNoteAllocatorComponentType, 0);
		NoteRequest request;
		NoteChannel channel = NULL;
		short balance = 0;

		if (na != NULL) {
			BlockZero(&request, sizeof request);
			NAStuffToneDescription(na, 1, &request.tone);
			if (NANewNoteChannel(na, &request, &channel) == noErr) {
				NAPlayNote(na, channel, 60, 80);
				NADisposeNoteChannel(na, channel);
			}
			CloseComponent(na);
		}
		(void)TuneGetVolume(NULL);
		(void)MediaGetSoundBalance(NULL, &balance);
	}
	{
		QTSStreamBuffer *buffer = NULL;
		char text[64];

		if (QTSNewStreamBuffer(16, 0, &buffer) == noErr)
			QTSFreeMessage(buffer);
		(void)QTSGetErrorString(-5400, sizeof text, text, 0);
	}
	(void)MCIsPlayerEvent(NULL, NULL);
	(void)SGInitialize(NULL);
	/* Take the address only: a QuickTime VR call needs a VR movie. */
	{
		volatile void *vr = (void *)&QTVRGetQTVRInstance;

		(void)vr;
	}
	{
		CodecInfo info;
		UInt32 dstSize = 0;
		SGGrabBottleUPP grab = NewSGGrabBottleUPP(NULL);
		ImageCodecTimeTriggerUPP trigger = NewImageCodecTimeTriggerUPP(NULL);

		(void)ImageCodecGetCodecInfo(NULL, &info);
		(void)ImageCodecFlush(NULL);
		(void)ImageCodecEffectCancel(NULL, NULL);
		(void)DataCodecGetCompressBufferSize(NULL, 16, &dstSize);
		DisposeSGGrabBottleUPP(grab);
		DisposeImageCodecTimeTriggerUPP(trigger);
		(void)QTSStatHelperGetNumStats(NULL);
		(void)QTSPrefsGetActiveConnection('rtsp', NULL);
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		QTMutableSampleTableRef table = NULL;

		if (QTSampleTableCreateMutable(kCFAllocatorDefault, 600, NULL, &table) == noErr) {
			(void)QTSampleTableGetNumberOfSamples(table);
			QTSampleTableRelease(table);
		}
		(void)ImageCodecEndPass(NULL);
		(void)MediaContainsDisplayOffsets(NULL);
		(void)MediaSetGraphicsMode(NULL, srcCopy, NULL);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	(void)MediaGenerateApertureModeDimensions(NULL);
#endif
	DisposeHandle((Handle)desc);
	DisposeMovie(movie);
	ExitMovies();
	return 0;
}
