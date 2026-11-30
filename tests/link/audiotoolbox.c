/*
 * audiotoolbox.c: include the AudioToolbox headers and make an AUGraph
 * and a music sequence, so that the program links against the stubs of
 * AudioToolbox. It uses the functions of Mac OS X 10.3 and later only in
 * the block that tests MAC_OS_X_VERSION_MIN_REQUIRED.
 */
#include <AudioToolbox/AudioToolbox.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	AUGraph graph;
	MusicSequence sequence;

	if (NewAUGraph(&graph) == noErr) {
		AUGraphOpen(graph);
		AUGraphClose(graph);
		DisposeAUGraph(graph);
	}
	if (NewMusicSequence(&sequence) == noErr) {
		MusicTrack track;
		if (MusicSequenceNewTrack(sequence, &track) == noErr) {
			MIDINoteMessage note = {0, 60, 100, 0, 1.0f};
			MusicTrackNewMIDINoteEvent(track, 0.0, &note);
		}
		DisposeMusicSequence(sequence);
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	{
		UInt32 size = 0;
		AudioFileGetGlobalInfoSize(kAudioFileGlobalInfo_ReadableTypes, 0, NULL, &size);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		ComponentDescription desc = { 'afil', 'AIFF', 'appl', 0, 0 };
		Component comp = FindNextComponent(NULL, &desc);
		AudioFileComponent af = comp ? OpenComponent(comp) : NULL;
		UInt32 isAIFF = 0;
		if (af != NULL) {
			AudioFileComponentExtensionIsThisFormat(af, CFSTR("aiff"), &isAIFF);
			CloseComponent(af);
		}
	}
#endif
	return 0;
}
